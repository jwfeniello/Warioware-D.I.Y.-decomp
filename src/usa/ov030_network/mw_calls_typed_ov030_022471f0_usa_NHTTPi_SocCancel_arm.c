/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOC_Shutdown target_0207a804
/* NAMES END */


extern void SOC_Shutdown(int,int);

void ov030_022471f0_usa_NHTTPi_SocCancel(void *unused,int s){if(s>=0)SOC_Shutdown(s,2);}
