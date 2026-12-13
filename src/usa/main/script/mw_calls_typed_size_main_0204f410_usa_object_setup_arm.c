/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScriptSceneSelectedObject main_0204f410_usa_object_setup
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Point {s32 x,y;};
extern int target_020c28d0;

void SetScriptSceneSelectedObject(void *p,int index){struct Point one,two;M2C_FIELD(p,s32 *,0xc05c)=index;if(index==-1){one.x=M2C_FIELD(&target_020c28d0,s32 *,0);one.y=M2C_FIELD(&target_020c28d0,s32 *,4)-112;*(struct Point*)((u8*)p+148)=one;}else{two.x=M2C_FIELD(&target_020c28d0,s32 *,120);two.y=M2C_FIELD(&target_020c28d0,s32 *,124)-112;*(struct Point*)((u8*)p+148)=two;}}
