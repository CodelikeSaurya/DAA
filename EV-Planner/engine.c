#include "engine.h"
#include <limits.h>
/* Schematic coordinates and illustrative road distances. */
const City city[]={
 {"Delhi",197,116,1,28.610,77.210},
 {"Meerut",205,111,1,28.980,77.710},
 {"Muzaffarnagar",205,104,1,29.470,77.710},
 {"Roorkee",208,99,1,29.850,77.890},
 {"Haridwar",212,98,0,29.950,78.160},
 {"Dehradun",210,93,1,30.320,78.030},
 {"Panipat",193,105,0,29.390,76.960},
 {"Saharanpur",202,98,0,29.970,77.550},
 {"Mumbai",128,239,1,19.080,72.880},
 {"Pune",143,247,1,18.520,73.860},
 {"Nashik",142,228,1,20.000,73.790},
 {"Nagpur",227,213,1,21.150,79.090},
 {"Ahmedabad",123,188,1,23.020,72.570},
 {"Surat",127,212,1,21.170,72.830},
 {"Vadodara",132,197,1,22.310,73.180},
 {"Rajkot",94,198,1,22.300,70.800},
 {"Gandhinagar",124,186,1,23.220,72.640},
 {"Jaipur",174,138,1,26.910,75.790},
 {"Jodhpur",130,146,1,26.240,73.020},
 {"Udaipur",140,168,1,24.590,73.680},
 {"Ajmer",156,144,1,26.450,74.640},
 {"Kota",175,160,1,25.180,75.830},
 {"Bengaluru",203,319,1,12.970,77.590},
 {"Chennai",246,317,1,13.080,80.270},
 {"Hyderabad",217,261,1,17.390,78.490},
 {"Kolkata",375,194,1,22.570,88.360},
 {"Lucknow",257,138,1,26.850,80.950},
 {"Kanpur",247,144,1,26.450,80.330},
 {"Agra",210,134,1,27.180,78.010},
 {"Varanasi",289,158,1,25.320,82.970},
 {"Prayagraj",271,157,1,25.440,81.850},
 {"Noida",200,116,1,28.540,77.390},
 {"Ghaziabad",201,115,1,28.670,77.450},
 {"Gurugram",194,118,1,28.460,77.030},
 {"Faridabad",198,118,1,28.410,77.310},
 {"Chandigarh",190,88,1,30.730,76.780},
 {"Ludhiana",175,86,1,30.900,75.860},
 {"Amritsar",159,76,1,31.630,74.870},
 {"Jalandhar",171,80,1,31.330,75.580},
 {"Jammu",159,62,1,32.730,74.860},
 {"Srinagar",158,44,1,34.080,74.800},
 {"Shimla",196,83,1,31.100,77.170},
 {"Bhopal",200,185,1,23.260,77.410},
 {"Indore",175,192,1,22.720,75.860},
 {"Gwalior",212,147,1,26.220,78.180},
 {"Jhansi",219,157,1,25.450,78.570},
 {"Sagar",221,178,1,23.840,78.740},
 {"Jabalpur",241,186,1,23.180,79.990},
 {"Raipur",268,211,1,21.250,81.630},
 {"Bilaspur",276,200,1,22.080,82.150},
 {"Ranchi",326,184,1,23.340,85.310},
 {"Jamshedpur",341,191,1,22.800,86.200},
 {"Patna",324,155,1,25.590,85.140},
 {"Gaya",322,165,1,24.800,85.000},
 {"Dhanbad",344,178,1,23.800,86.430},
 {"Asansol",353,180,1,23.680,86.980},
 {"Bhubaneswar",335,224,1,20.300,85.820},
 {"Cuttack",336,222,1,20.460,85.880},
 {"Balasore",352,208,1,21.490,86.930},
 {"Brahmapur",318,236,1,19.310,84.790},
 {"Visakhapatnam",293,258,1,17.690,83.220},
 {"Rajahmundry",270,267,1,17.000,81.800},
 {"Vijayawada",252,273,1,16.510,80.650},
 {"Guntur",249,275,1,16.310,80.440},
 {"Nellore",241,300,1,14.440,79.990},
 {"Tirupati",232,310,1,13.630,79.420},
 {"Warangal",235,254,1,17.970,79.590},
 {"Adilabad",218,232,1,19.660,78.530},
 {"Kurnool",210,282,1,15.830,78.040},
 {"Anantapur",203,297,1,14.680,77.600},
 {"Mysuru",188,328,1,12.300,76.640},
 {"Mangaluru",159,320,1,12.910,74.860},
 {"Hubballi",163,288,1,15.360,75.120},
 {"Belagavi",154,281,1,15.850,74.500},
 {"Panaji",143,286,1,15.500,73.830},
 {"Kolhapur",149,270,1,16.700,74.240},
 {"Solapur",176,258,1,17.660,75.910},
 {"Kalaburagi",191,262,1,17.330,76.830},
 {"Davanagere",176,300,1,14.460,75.920},
 {"Coimbatore",193,344,1,11.020,76.960},
 {"Salem",212,336,1,11.660,78.150},
 {"Madurai",211,358,1,9.930,78.120},
 {"Tiruchirappalli",221,347,1,10.790,78.700},
 {"Kochi",182,358,1,9.930,76.270},
 {"Kozhikode",174,341,1,11.260,75.780},
 {"Thiruvananthapuram",193,377,1,8.520,76.940},
 {"Siliguri",376,140,1,26.730,88.400},
 {"Malda",372,162,1,25.010,88.140},
 {"Baharampur",374,174,1,24.100,88.250},
 {"Guwahati",429,148,1,26.140,91.740},
 {"Bongaigaon",410,143,1,26.480,90.560},
 {"Shillong",432,155,1,25.580,91.890},
 {"Tezpur",446,141,1,26.650,92.790},
 {"Itanagar",459,135,1,27.080,93.610},
 {"Dimapur",461,151,1,25.910,93.730},
 {"Kohima",467,154,1,25.670,94.110},
 {"Imphal",465,165,1,24.820,93.940},
 {"Silchar",446,165,1,24.830,92.800},
 {"Aizawl",445,179,1,23.730,92.720},
 {"Agartala",422,178,1,23.830,91.290},
 {"Gangtok",379,132,1,27.330,88.610},
 {"Durgapur",358,182,1,23.520,87.310},
 {"Chhatrapati Sambhajinagar",167,229,1,19.880,75.340},
 {"Jalgaon",170,214,1,21.010,75.560},
 {"Akola",194,218,1,20.710,77.000},
 {"Amravati",206,215,1,20.930,77.750},
 {"Dharashiv",178,251,1,18.180,76.040},
 {"Moradabad",222,113,1,28.840,78.770},
 {"Bareilly",232,119,1,28.370,79.430},
 {"Gorakhpur",295,140,1,26.760,83.370},
 {"Purnia",361,152,1,25.780,87.480},
 {"Muzaffarpur",328,148,1,26.120,85.390},
 {"Bikaner",134,123,1,28.020,73.310},
 {"Bhavnagar",116,205,1,21.760,72.150},
 {"Jamnagar",82,195,1,22.470,70.060},
 {"Kollam",187,372,1,8.890,76.590}};
const Road roads[]={
 {0,1,75},
 {1,2,58},
 {2,3,54},
 {3,4,32},
 {4,5,55},
 {3,5,70},
 {0,6,95},
 {6,7,126},
 {7,5,92},
 {2,7,65},
 {7,3,51},
 {0,31,24},
 {31,32,19},
 {32,1,53},
 {0,34,30},
 {34,28,191},
 {28,44,135},
 {44,45,117},
 {45,46,224},
 {46,42,187},
 {42,43,212},
 {0,33,30},
 {33,17,264},
 {17,20,156},
 {20,19,285},
 {19,12,259},
 {12,14,126},
 {14,13,164},
 {13,8,290},
 {8,9,150},
 {9,75,257},
 {75,73,123},
 {73,72,107},
 {72,78,165},
 {78,22,306},
 {20,18,204},
 {18,112,250},
 {17,21,240},
 {21,42,333},
 {12,16,29},
 {12,15,248},
 {15,114,98},
 {12,113,183},
 {113,15,189},
 {6,35,187},
 {35,41,69},
 {35,36,112},
 {36,38,68},
 {38,37,94},
 {38,39,212},
 {39,40,187},
 {28,27,305},
 {27,26,95},
 {26,109,300},
 {109,111,266},
 {111,110,265},
 {110,86,175},
 {86,100,87},
 {27,30,236},
 {30,29,141},
 {29,52,274},
 {52,111,80},
 {1,107,130},
 {107,108,104},
 {108,26,282},
 {52,53,111},
 {53,50,206},
 {50,51,136},
 {51,25,278},
 {53,54,228},
 {54,55,72},
 {55,101,47},
 {101,25,188},
 {25,88,213},
 {88,87,127},
 {87,86,241},
 {86,90,270},
 {90,89,154},
 {89,91,80},
 {91,97,155},
 {97,99,236},
 {97,98,153},
 {89,92,148},
 {92,93,118},
 {92,94,156},
 {94,95,58},
 {95,96,120},
 {25,58,237},
 {58,57,197},
 {57,56,24},
 {56,59,192},
 {59,60,305},
 {60,61,211},
 {61,62,167},
 {62,63,39},
 {63,64,266},
 {64,23,192},
 {42,46,187},
 {46,47,184},
 {47,11,304},
 {11,48,329},
 {48,49,133},
 {11,67,219},
 {67,24,315},
 {24,66,166},
 {66,62,247},
 {24,68,225},
 {68,69,170},
 {69,22,237},
 {22,23,363},
 {64,65,136},
 {65,23,138},
 {8,10,175},
 {10,103,269},
 {103,104,191},
 {104,105,102},
 {105,11,176},
 {10,102,203},
 {102,106,253},
 {106,76,74},
 {76,77,130},
 {77,24,220},
 {9,76,296},
 {73,74,102},
 {72,71,342},
 {71,84,261},
 {84,83,196},
 {83,115,151},
 {115,85,70},
 {22,70,159},
 {70,79,183},
 {79,83,178},
 {22,80,197},
 {80,82,142},
 {82,81,143},
 {81,85,254},
 {79,80,185}};
const int road_count=sizeof roads/sizeof *roads;
void network(FILE *out){
 fprintf(out,"{\"cities\":[");
 for(int i=0;i<CITIES;i++)fprintf(out,"%s[\"%s\",%d,%d,%d,%.3f,%.3f]",i?",":"",city[i].name,city[i].x,city[i].y,city[i].charger,city[i].lat,city[i].lon);
 fprintf(out,"],\"roads\":[");
 for(int i=0;i<road_count;i++)fprintf(out,"%s[%d,%d,%d]",i?",":"",roads[i].a,roads[i].b,roads[i].km);
 fprintf(out,"]}");
}
/* Each state combines a city with remaining range in whole kilometres. */
enum { STATES=CITIES*(MAX_RANGE+1) };
typedef struct { int km,minutes,wh,stops; } Cost;
static Cost costs[STATES];
static int parent[STATES],path[STATES],heap[STATES+1],position[STATES],size;
static enum RouteMode objective;

static int better(Cost a, Cost b){
 if(objective==SHORTEST && a.km!=b.km)return a.km<b.km;
 if(objective==ECO && a.wh!=b.wh)return a.wh<b.wh;
 if(a.minutes!=b.minutes)return a.minutes<b.minutes;
 return a.km<b.km;
}
static void move_up(int state){
 int slot=position[state];
 if(!slot)slot=++size;
 while(slot>1 && better(costs[state],costs[heap[slot/2]])){
  heap[slot]=heap[slot/2];position[heap[slot]]=slot;slot/=2;
 }
 heap[slot]=state;position[state]=slot;
}
static int pop_min(void){
 int result=heap[1],last=heap[size--],slot=1;
 while(2*slot<=size){
  int child=2*slot;
  if(child<size && better(costs[heap[child+1]],costs[heap[child]]))child++;
  if(!better(costs[heap[child]],costs[last]))break;
  heap[slot]=heap[child];position[heap[slot]]=slot;slot=child;
 }
 heap[slot]=last;position[last]=slot;position[result]=-1;return result;
}
static void relax(int from,int to,int km,int minutes,int plug){
 if(position[to]<0)return;
 Cost next=costs[from];
 next.km+=km;next.minutes+=minutes;next.stops+=plug;
 /* Illustrative energy at the vehicle plus fixed charging-session overhead. */
 next.wh+=180*km+500*plug;
 if(parent[to]==-2 || better(next,costs[to])){
  costs[to]=next;parent[to]=from;move_up(to);
 }
}
void route(FILE *out,int start,int end,int range,int percent,int mode){
 if(start<0||start>=CITIES||end<0||end>=CITIES||range<1||range>MAX_RANGE||percent<0||percent>100||mode<FASTEST||mode>ECO){
  fputs("{\"error\":\"Invalid city, range, battery percentage or route mode.\"}",out);return;
 }
 int width=range+1,n=CITIES*width,goal=-1,first=start*width+range*percent/100;
 objective=mode;size=0;
 for(int i=0;i<n;i++){position[i]=0;parent[i]=-2;}
 costs[first]=(Cost){0};parent[first]=-1;move_up(first);
 while(size){
  int u=pop_min(),town=u/width,left=u%width;
  if(town==end){goal=u;break;}
  if(city[town].charger&&left<range)relax(u,town*width+range,0,10+(range-left+2)/3,1);
  for(int i=0;i<road_count;i++){
   Road r=roads[i];int next=r.a==town?r.b:r.b==town?r.a:-1;
   if(next>=0&&left>=r.km)relax(u,next*width+left-r.km,r.km,r.km,0);
  }
 }
 if(goal<0){fputs("{\"error\":\"No feasible route. Increase the range or starting charge.\"}",out);return;}
 int count=0;
 for(int u=goal;u>=0;u=parent[u])path[count++]=u;
 fprintf(out,"{\"steps\":[");
 for(int j=count-1;j>=0;j--){
  int u=path[j],prev=parent[u],charge=prev>=0&&prev/width==u/width;
  fprintf(out,"%s{\"city\":%d,\"name\":\"%s\",\"remaining\":%d,\"charge\":%d}",j==count-1?"":",",u/width,city[u/width].name,u%width,charge);
 }
 Cost c=costs[goal];
 fprintf(out,"],\"km\":%d,\"minutes\":%d,\"kWh\":%.2f,\"stops\":%d}",c.km,c.minutes,c.wh/1000.0,c.stops);
}
void trip(FILE *out,int start,int end,int range,int percent){
 route(out,start,end,range,percent,FASTEST);
}
void placement(FILE *out,int budget){
 const int town[]={4,6,7,2},cost[]={5,6,4,7},demand[]={70,85,52,88};
 if(budget<0||budget>30){fputs("{\"error\":\"Budget must be 0 to 30 lakh.\"}",out);return;}
 int dp[SITES+1][31]={{0}};
 for(int i=1;i<=SITES;i++)for(int b=0;b<=budget;b++){
  dp[i][b]=dp[i-1][b];
  if(b>=cost[i-1]){
   int take=demand[i-1]+dp[i-1][b-cost[i-1]];
   if(take>dp[i][b])dp[i][b]=take;
  }
 }
 int b=budget;
 fprintf(out,"{\"sites\":[");
 for(int i=SITES;i>0;i--)if(dp[i][b]!=dp[i-1][b]){
  fprintf(out,"%s\"%s\"",b==budget?"":",",city[town[i-1]].name);b-=cost[i-1];
 }
 fprintf(out,"],\"spent\":%d,\"score\":%d}",budget-b,dp[SITES][budget]);
}

/* Select a full-refill itinerary from ordered corridor candidates.
   Projected offsets estimate each access leg; the UI checks actual road legs. */
void charging_stops(FILE *out, FILE *in){
 enum { LIMIT=1200 };
 double km[LIMIT+2]={0},offset[LIMIT+2]={0},best[LIMIT+2],total,full,initial;
 int prev[LIMIT+2],chain[LIMIT+2],n;
 if(fscanf(in,"%lf %lf %lf %d",&total,&full,&initial,&n)!=4 ||
    !(total>=0 && total<=20000 && full>0 && full<=400 && initial>=0 && initial<=full) || n<0 || n>LIMIT)goto invalid;
 for(int i=1;i<=n;i++)if(fscanf(in,"%lf %lf",&km[i],&offset[i])!=2 ||
   !(km[i]>=km[i-1] && km[i]<=total && offset[i]>=0 && offset[i]<=10))goto invalid;
 km[n+1]=total;best[0]=0;
 for(int j=1;j<=n+1;j++){
  best[j]=1e20;prev[j]=-1;
  for(int i=0;i<j;i++){
   double leg=km[j]-km[i]+offset[i]+offset[j];
   /* Prioritize fewer stops, then less estimated access driving. */
   double cost=best[i]+1+offset[j]/100000.;
   if(leg<=(i?full:initial) && cost<best[j]){best[j]=cost;prev[j]=i;}
  }
 }
 if(prev[n+1]<0){fputs("{\"complete\":false,\"stops\":[]}",out);return;}
 int count=0;
 for(int j=prev[n+1];j>0;j=prev[j])chain[count++]=j-1;
 fputs("{\"complete\":true,\"stops\":[",out);
 for(int j=count-1;j>=0;j--)fprintf(out,"%s%d",j==count-1?"":",",chain[j]);
 fputs("]}",out);return;
invalid:
 fputs("{\"error\":\"Invalid station corridor\"}",out);
}
