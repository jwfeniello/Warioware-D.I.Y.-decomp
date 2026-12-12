/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScrolledPanelSlideA ov019_02203014_usa_two_points
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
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


extern int target_020c94f4,target_0220b5e0;
extern void SetControlPositionAndRefresh(),MoveWidgetToAbsolutePositionAlt();
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

void SetupScrolledPanelSlideA(void *actor, void *p){struct Point {s32 x,y;} first,second;
s16 y=(s16)-M2C_FIELD(&target_020c94f4,s32 *,0xb4); s16 x=(s16)(-M2C_FIELD(actor,s32 *,0x2b85c)*8);
SetControlPositionAndRefresh(p,y,x);MoveWidgetToAbsolutePositionAlt(p,-256,x,7,2);
first.x=M2C_FIELD(&target_0220b5e0,s32 *,2104);
first.y=M2C_FIELD(&target_0220b5e0,s32 *,2108)-0x70;
*(struct Point*)((u8*)p+92)=first;
second.x=M2C_FIELD(&target_0220b5e0,s32 *,2072);
second.y=M2C_FIELD(&target_0220b5e0,s32 *,2076)-0x70;
*(struct Point*)((u8*)p+180)=second;
}
