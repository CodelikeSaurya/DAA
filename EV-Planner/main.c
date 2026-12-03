#include "engine.h"
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <signal.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
static int number(const char *s){
 char *end; errno=0; long n=strtol(s,&end,10);
 while(isspace((unsigned char)*end))end++;
 return end==s||*end||errno||n<0||n>INT_MAX?-1:(int)n;
}
static int ask(const char *prompt){
 char line[128];printf("%s",prompt);fflush(stdout);
 if(!fgets(line,sizeof line,stdin))exit(0);
 return number(line);
}
static void serve(void){
 int sock=socket(AF_INET,SOCK_STREAM,0),yes=1;
 setsockopt(sock,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof yes);
 struct sockaddr_in addr={0};addr.sin_family=AF_INET;addr.sin_port=htons(8765);inet_pton(AF_INET,"127.0.0.1",&addr.sin_addr);
 if(bind(sock,(struct sockaddr*)&addr,sizeof addr)||listen(sock,8)){perror("Local server");exit(1);}
 puts("Open http://127.0.0.1:8765 in your browser. Ctrl+C stops the server.");fflush(stdout);signal(SIGPIPE,SIG_IGN);signal(SIGCHLD,SIG_IGN);
 for(;;){
  int fd=accept(sock,NULL,NULL);if(fd<0)continue;
  /* A browser may open an idle connection before its actual request. */
  pid_t child=fork();
  if(child!=0){close(fd);continue;}
  close(sock);
  alarm(30);
  FILE *in=fdopen(dup(fd),"r"),*out=fdopen(fd,"w");
  if(!in||!out)exit(1);
  char line[2048],url[256]="",method[16]="";
  if(fgets(line,sizeof line,in))sscanf(line,"%15s %255s",method,url);
  int length=0;
  while(fgets(line,sizeof line,in)&&line[0]!='\r'&&line[0]!='\n'){
   if(!strncasecmp(line,"Content-Length:",15))length=number(line+15);
  }
  FILE *page=NULL;
  if(strcmp(method,"GET")==0&&strcmp(url,"/")==0)page=fopen("index.html","rb");
  int script=!strcmp(method,"GET")&&!strcmp(url,"/journey.js");
  if(!strcmp(method,"GET")&&!strcmp(url,"/national-stations.js"))script=1;
  if(script)page=fopen(url+1,"rb");
  int post=!strcmp(method,"POST")&&!strcmp(url,"/api/charging")&&length>0&&length<60000;
  int api=post||(!strcmp(method,"GET")&&!strncmp(url,"/api/",5));
  fprintf(out,"HTTP/1.0 %s\r\nContent-Type: %s\r\nConnection: close\r\n\r\n",page||api?"200 OK":"404 Not Found",script?"application/javascript":page?"text/html; charset=utf-8":api?"application/json":"text/plain");
  if(page){char buffer[16384];size_t bytes;while((bytes=fread(buffer,1,sizeof buffer,page))>0)fwrite(buffer,1,bytes,out);fclose(page);}
  else if(post){charging_stops(out,in);}
  else if(api){
   char *parts[8];int n=0;char *p=strtok(url,"/");
   while(p&&n<8){parts[n++]=p;p=strtok(NULL,"/");}
   if(n==2&&!strcmp(parts[1],"network"))network(out);
   else if((n==6||n==7)&&!strcmp(parts[1],"trip"))route(out,number(parts[2]),number(parts[3]),number(parts[4]),number(parts[5]),n==7?number(parts[6]):FASTEST);
   else if(n==3&&!strcmp(parts[1],"sites"))placement(out,number(parts[2]));
   else fputs("{\"error\":\"Unknown request\"}",out);
  }else fputs("Page unavailable. Start make gui from the project folder.",out);
  fclose(out);fclose(in);_exit(0);
 }
}
int main(int argc,char **argv){
 if(argc==2&&!strcmp(argv[1],"gui")){serve();return 0;}
 if((argc==6||argc==7)&&!strcmp(argv[1],"trip")){route(stdout,number(argv[2]),number(argv[3]),number(argv[4]),number(argv[5]),argc==7?number(argv[6]):FASTEST);puts("");return 0;}
 if(argc==3&&!strcmp(argv[1],"sites")){placement(stdout,number(argv[2]));puts("");return 0;}
 for(;;){
  puts("\nEV PLANNER\n1. Plan trip\n2. Select station sites\n0. Exit");
  int choice=ask("> ");if(!choice)break;
  if(choice==1){
   for(int i=0;i<CITIES;i++)printf("%d. %s%s\n",i,city[i].name,city[i].charger?" [charger]":"");
   int a=ask("From city number: "),b=ask("To city number: ");
   int range=ask("Full battery range in km (1-400): "),pct=ask("Starting battery (0-100%): ");
   int mode=ask("Mode (0 fastest, 1 shortest, 2 lowest energy): ");
   route(stdout,a,b,range,pct,mode);
  }else if(choice==2)placement(stdout,ask("Budget in lakh (0-30): "));
  else puts("Choose 0, 1 or 2.");
  puts("");
 }
 return 0;
}
