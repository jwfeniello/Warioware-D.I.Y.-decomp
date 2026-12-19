/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IntToString ov030_02248b4c_usa_IntToString
#define IntToString_data_0224f09c target_0224f09c
#define SOC_InetAtoN target_0207ac6c
#define SOCL_Resolve target_0207a228
/* NAMES END */
typedef unsigned char u8;struct Powers{unsigned value[9];};extern "C"{int SOC_InetAtoN(char*,unsigned*);unsigned SOCL_Resolve(char*);extern Powers IntToString_data_0224f09c;}
extern "C" int IntToString(char *out,unsigned value){const Powers &p=IntToString_data_0224f09c;int started,digits,i;started=0;digits=0;i=0;for(;i<9;i++){unsigned divisor=p.value[i];
 if(value>=divisor){unsigned q=value/divisor;if(out)out[digits]=q+'0';started=1;value-=q*divisor;digits++;}
 else if(started){if(out)out[digits]='0';digits++;}}if(out)out[digits]=value+'0';return digits+1;}
