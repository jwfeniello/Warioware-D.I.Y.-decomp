/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuPanelAndSetPos ov002_021e2e94_usa_object_setup
#define RefreshMenuPanelLayout target_021e5ce4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


struct Point {s32 x,y;};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base)+(offset)))
extern struct Point target_020bfc00;extern int target_021ef7c0;extern void RefreshMenuPanelLayout();

void RefreshMenuPanelAndSetPos(void *actor,void *p){struct Point point;RefreshMenuPanelLayout(actor);*(struct Point*)((u8*)p+180)=target_020bfc00;point.x=M2C_FIELD(&target_021ef7c0,s32 *,832);point.y=M2C_FIELD(&target_021ef7c0,s32 *,836)-112;*(struct Point*)((u8*)p+92)=point;}
