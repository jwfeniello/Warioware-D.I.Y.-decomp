/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PM_SetLCDPower target_0209c234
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


struct Point {u16 x,y;};struct Input {char pad[0x28];struct Point pressed,released;char tail[8];unsigned char active:1;};struct State {u8 folded;struct Input *input;};extern struct State target_022557ec;extern int PM_SetLCDPower(int);

u8 ov030_02244004_usa_DWCi_TPlGet(struct Point *pos){struct Input *input;if((*(volatile u16*)0x027fffa8 & 0x8000) >> 15)return 0;input=target_022557ec.input;if(!target_022557ec.input->active){*pos = target_022557ec.input->released;return 0;}*pos = target_022557ec.input->pressed;return 1;}
