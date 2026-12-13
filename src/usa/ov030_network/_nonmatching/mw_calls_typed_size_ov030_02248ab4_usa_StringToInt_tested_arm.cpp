/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringToInt ov030_02248ab4_usa_StringToInt
/* NAMES END */
typedef unsigned char u8;struct Powers{unsigned value[9];};extern "C"{int target_0207ac6c(char*,unsigned*);unsigned target_0207a228(char*);extern Powers target_0224f09c;}
extern "C" int StringToInt(signed char *s,int n){if(n>10)return -1;int started,value,i;started=0;value=0;i=0;
 for(;i<n;i++){int c=s[i];if(started&&(c==' '||!c))break;if(!started&&c==' ')continue;
 if(c<'0'||c>'9')return -1;int old=value;value=c+value*10-'0';started=1;if(old>value)return -1;}return value;}
