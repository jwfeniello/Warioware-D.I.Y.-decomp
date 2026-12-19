/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringToHex ov030_022489cc_usa_StringToHex
#define SOC_InetAtoN target_0207ac6c
#define SOCL_Resolve target_0207a228
#define IntToString_data_0224f09c target_0224f09c
/* NAMES END */
typedef unsigned char u8;struct Powers{unsigned value[9];};extern "C"{int SOC_InetAtoN(char*,unsigned*);unsigned SOCL_Resolve(char*);extern Powers IntToString_data_0224f09c;}
extern "C" int StringToHex(signed char *s,int n){if(n>8||(n==8&&s[0]>'7'))return -1;int started,value,i;started=0;value=0;i=0;
 for(;i<n;i++){signed char c=s[i];if(c>='A'&&c<='Z')c+=32;
 if(c>='0'&&c<='9'){value=c+(value<<4)-'0';started=1;}else if(c>='a'&&c<='f'){value=c+(value<<4)-87;started=1;}
 else{if(started&&(c==' '||!c))break;if(started||c!=' ')return -1;}}return value;}
