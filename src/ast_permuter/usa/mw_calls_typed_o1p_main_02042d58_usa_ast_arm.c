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
extern int ** target_0200794c();
extern int ** target_0200dc94();
extern int ** target_02011b80();
extern int target_02007eb0();
extern int target_0200967c();
extern int target_02009c9c();
extern int target_0200aa84();
extern int target_0200b738();
extern int target_0200c4b8();
extern int target_020b3f68();
extern short target_0200eed4();
extern short target_0200eeec();
extern signed char * target_0200c084();
extern unsigned int target_02042d84();
extern unsigned int target_02042fa0();
extern unsigned short target_0202a6a0();
extern void * target_01ff81fc();
extern void * target_02005b54();
extern void * target_02008c44();
extern void * target_0200fe84();
extern void * target_0200feb4();
extern void * target_02011758();
extern void * target_02045c94();
extern void target_01ff81c4();
extern void target_01ff8364();
extern void target_01ff87cc();
extern void target_02002878();
extern void target_02007930();
extern void target_020079c0();
extern void target_02007a08();
extern void target_02008c18();
extern void target_02008dec();
extern void target_02008e20();
extern void target_02008ec0();
extern void target_0200906c();
extern void target_020094f0();
extern void target_02009578();
extern void target_02009770();
extern void target_0200c034();
extern void target_0200c250();
extern void target_0200d75c();
extern void target_0200d78c();
extern void target_0200d814();
extern void target_0200d91c();
extern void target_0200da28();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200ee98();
extern void target_0200f084();
extern void target_020118bc();
extern void target_020175e4();
extern void target_0203734c();
extern void target_020423c8();
extern void target_02042454();
extern void target_02042a18();
extern void target_02042c28();
extern void target_02042e00();
extern void target_0204436c();
extern void target_02044bfc();
extern void target_02044db0();
extern void target_02045a08();
extern void target_02045a5c();
extern void target_02045c58();
extern void target_0204645c();
extern void target_0208b0c4();
extern void target_02095568();
extern void target_020955c4();
extern void target_020b5f70();


unsigned short main_02042d58_usa_ast(void *a1, void *a2, int *a3, int a4)
{
  u32 new_var;
  if ((*(((u32 *) a1) + 115)) == 1)
  {
    new_var = *(((u32 *) a1) + 114);
    return target_0202a6a0(a3, new_var, a4);
  }
  else
  {
    return *(((u16 *) a2) + 86);
  }
}



