#ifndef ENGINE_H
#define ENGINE_H
#include <stdio.h>
enum { CITIES=116, SITES=4, MAX_RANGE=400 };
typedef struct { const char *name; int x,y,charger; double lat,lon; } City;
typedef struct { int a,b,km; } Road;
extern const City city[CITIES];
extern const Road roads[];
extern const int road_count;
void network(FILE *out);
enum RouteMode { FASTEST, SHORTEST, ECO };
void route(FILE *out,int start,int end,int range,int percent,int mode);
void trip(FILE *out,int start,int end,int range,int percent);
void charging_stops(FILE *out,FILE *in);
void placement(FILE *out,int budget);
#endif
