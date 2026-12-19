/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringToInt ov030_02248ab4_usa_StringToInt
#define SOC_InetAtoN target_0207ac6c
#define SOCL_Resolve target_0207a228
#define IntToString_data_0224f09c target_0224f09c
/* NAMES END */
typedef unsigned char u8;struct Powers{unsigned value[9];};extern "C"{int SOC_InetAtoN(char*,unsigned*);unsigned SOCL_Resolve(char*);extern Powers IntToString_data_0224f09c;}
extern "C" int StringToInt(signed char *s,int n){if(n>10)return -1;int started,value,i;started=0;value=0;i=0;
 for(;i<n;i++){int c=s[i];if(started&&(c==' '||!c))break;if(!started&&c==' ')continue;
 if(c<'0'||c>'9')return -1;int old=value;value=c+value*10-'0';started=1;if(old>value)return -1;}return value;}
