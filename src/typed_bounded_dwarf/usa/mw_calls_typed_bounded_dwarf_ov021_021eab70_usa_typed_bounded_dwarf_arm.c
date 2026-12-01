/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int target_02007eb0();
extern int target_02008a28();
extern int target_02008fac();
extern u8 target_020c94f4[];
extern u8 target_021a0a6c[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_021ed694[];
extern unsigned int target_02007bac();
extern void target_02005b84();
extern void target_0200ea20();

void  ov021_021eab70_usa_typed_bounded_dwarf(void *a1)
{
  int v2; 
  int v3; 

  (*(u32 *)(target_020c94f4 + 0x64)) = 0;
  (*(u32 *)(target_020c94f4 + 0x68)) = 1;
  (*(u32 *)(target_020c94f4 + 0x6c)) = 2;
  (*(u32 *)(target_020c94f4 + 0x120)) = 20;
  (*(u32 *)(target_020c94f4 + 0x248)) = 20;
  v2 = target_02007eb0(20);
  target_02007bac((char *)((void *)target_021a0a6c) + 12 * v2, (*(u32 *)(target_021ed694 + 0x1c)), 0, 0, 0x40u);
  v3 = target_02007eb0(36);
  target_02007bac((char *)((void *)target_021a0a6c) + 12 * v3, (*(u32 *)(target_021ed694 + 0x5c)), 0, 0, 0x40u);
  target_02008a28(22, (unsigned int *)(*(u32 *)(target_021ed694 + 0xdc)), 0, 1);
  target_02008fac((int)((void *)target_021a0af8), 0, (int)a1 + 271668);
  target_02008a28(38, (unsigned int *)(*(u32 *)(target_021ed694 + 0x2c)), 0, 1);
  target_02008fac((int)((void *)target_021a0b48), 0, (int)a1 + 271748);
  *((u16 *)a1 + 141246) = 304;
  *((u16 *)a1 + 141247) = 130;
  target_0200ea20((char *)a1 + 282472, 1);
  *((u32 *)a1 + 71787) = 0;
  target_02005b84((int)a1 + 266696, 451);
}

