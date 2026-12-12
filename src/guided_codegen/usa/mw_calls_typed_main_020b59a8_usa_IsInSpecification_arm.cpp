/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsInSpecification main_020b59a8_usa_IsInSpecification
#define ThrowCatchCompare target_020b64bc
/* NAMES END */
typedef unsigned char u8;typedef unsigned int u32;
struct Specification {unsigned count;unsigned padding[2];u8 *types;};extern "C" int ThrowCatchCompare(void*,void*,int*);
static inline void readValue(u32 *out,const u8 *p){*out=(u32)p[0]|((u32)p[1]<<8)|((u32)p[2]<<16)|((u32)p[3]<<24);}
struct Type {u32 value;};static inline Type readType(const u8 *p){Type out;out.value=(u32)p[0]|((u32)p[1]<<8)|((u32)p[2]<<16)|((u32)p[3]<<24);return out;}
extern "C" int IsInSpecification(void *type,Specification *spec){
 u8 *p=spec->types;
 for(unsigned i=0;i<spec->count;i++,p+=4){
 u32 value=(u32)p[0]|((u32)p[1]<<8)|((u32)p[2]<<16)|((u32)p[3]<<24);
 volatile u32 decoded=value;int adjustment;
 if(ThrowCatchCompare(type,(void *)value,&adjustment))return 1;
 }return 0;
}
