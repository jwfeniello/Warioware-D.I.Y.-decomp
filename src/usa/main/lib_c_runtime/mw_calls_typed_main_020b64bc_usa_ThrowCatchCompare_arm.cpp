/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ThrowCatchCompare main_020b64bc_usa_ThrowCatchCompare
/* NAMES END */
typedef unsigned char u8;
extern "C" int ThrowCatchCompare(const u8 *type,const u8 *spec,int *offset){
 const u8 *p=spec;
 *offset=0;if(!spec)return 1;
 if(*p=='P'){
 ++p;if(*p=='V')++p;if(*p=='K')++p;
 if(*p=='v' && (*type=='P' || *type=='*'))return 1;p=spec;
 }
 if(*type=='!' || *type=='*'){
 if(*type++!=*p++)return 0;
 for(;;){
 for(;;){if(*type!=*p++)break;if(*type++=='!'){
 int value=0;while(*type!='!'){value=value*10+*type++-'0';}*offset=value;return 1;}}
 while(*type++!='!'){}while(*type++!='!'){}
 if(!*type)return 0;p=spec+1;
 }}
 while((*type=='P'||*type=='R') && *type==*p){
 ++type;++p;
 if(*p=='K'){if(*type=='K')++type;++p;}if(*type=='K')return 0;
 if(*p=='V'){if(*type=='V')++type;++p;}if(*(const volatile u8*)type=='V')return 0;
 }
 while(*type==*p){if(!*type)return 1;++type;++p;}return 0;
}
