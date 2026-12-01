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
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int target_01ff8364();
extern int target_01ff8540();
extern int target_0200136c();
extern int target_02005b54();
extern int target_02007a08();
extern int target_02007eb0();
extern int target_02008dec();
extern int target_02009c9c();
extern int target_0200aa84();
extern int target_0200b678();
extern int target_0200b738();
extern int target_0200c4b8();
extern int target_0200fe84();
extern int target_0200feb4();
extern int target_02011758();
extern int target_02039e10();
extern int target_020406a0();
extern int target_02042a18();
extern int target_02042ebc();
extern int target_02043d28();
extern int target_02044aac();
extern int target_02045294();
extern int target_020454a4();
extern int target_020456c8();
extern int target_02045cd4();
extern short * target_02044d8c();
extern signed char * target_0200c084();
extern signed char * target_020ab428();
extern u8 target_020b802c[];
extern u8 target_020b8030[];
extern u8 target_020b8034[];
extern u8 target_020b803c[];
extern u8 target_020b8050[];
extern u8 target_020b805c[];
extern u8 target_020b806e[];
extern u8 target_020b8080[];
extern u8 target_020b8086[];
extern u8 target_020b808c[];
extern u8 target_020b8092[];
extern u8 target_020b80a4[];
extern u8 target_020b80aa[];
extern u8 target_020b80d0[];
extern u8 target_020b80dc[];
extern u8 target_020b8158[];
extern u8 target_020b8198[];
extern u8 target_020b81d8[];
extern u8 target_020b8218[];
extern u8 target_020c1ff8[];
extern u8 target_020c209c[];
extern u8 target_020c20f0[];
extern u8 target_020c210c[];
extern u8 target_020c2164[];
extern u8 target_020c21b0[];
extern u8 target_020c21bc[];
extern u8 target_020c21d0[];
extern u8 target_020c21e4[];
extern u8 target_020c2218[];
extern u8 target_020c2244[];
extern u8 target_020c2860[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_0219f010[];
extern u8 target_021a0a30[];
extern u8 target_021a0a38[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a78[];
extern u8 target_021a0a90[];
extern u8 target_021a0ad0[];
extern unsigned char * target_02043a90();
extern unsigned int * target_0203734c();
extern unsigned int target_020059d8();
extern unsigned int target_02007a6c();
extern unsigned int target_0200c250();
extern unsigned int target_0200eed4();
extern unsigned int target_0200eeec();
extern unsigned int target_0200fef8();
extern unsigned int target_02042d84();
extern unsigned int target_02042fa0();
extern unsigned long long target_020b3f68();
extern unsigned long long target_020b4174();
extern unsigned short target_0202a6a0();
extern void * target_0200dc94();
extern void * target_02045c94();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff87cc();
extern void target_02005ba4();
extern void target_02007930();
extern void target_020088e0();
extern void target_02008c18();
extern void target_02008e20();
extern void target_0200906c();
extern void target_02009380();
extern void target_02009578();
extern void target_02009770();
extern void target_0200bf04();
extern void target_0200c034();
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
extern void target_02011960();
extern void target_020175e4();
extern void target_0202d44c();
extern void target_02040c04();
extern void target_02040c48();
extern void target_02040d04();
extern void target_02041740();
extern void target_020423c8();
extern void target_02042420();
extern void target_02042454();
extern void target_02042a60();
extern void target_02042c28();
extern void target_02042e00();
extern void target_020431e0();
extern void target_02043b68();
extern void target_02043d08();
extern void target_0204436c();
extern void target_02044bc4();
extern void target_02044bfc();
extern void target_02044db0();
extern void target_02044e04();
extern void target_0204585c();
extern void target_02045a08();
extern void target_02045a5c();
extern void target_02045c58();
extern void target_0204645c();
extern void target_0208b098();
extern void target_0208b0c4();
extern void target_02095568();
extern void target_020955c4();
extern void target_020b5f70();


void main_02042078_usa_ast(void *a1)
{
  int v2;
  int i;
  int j;
  int k;
  int m;
  int v7;
  int v8;
  int v9;
  int v10;
  *(((u8 *) a1) + 454) = 1;
  v2 = *(((u32 *) a1) + 136);
  if (v2 != 0)
  {
    target_02042454(a1, v2);
  }
  target_02042e00((int) a1, *(((u32 *) a1) + 137), 0);
  target_02042e00((int) a1, *(((u32 *) a1) + 138), 0);
  target_02042e00((int) a1, *(((u32 *) a1) + 139), 0);
  target_02042e00((int) a1, *(((u32 *) a1) + 140), 0);
  for (i = 0; i < 15; ++i)
  {
    target_02042e00((int) a1, *((((u32 *) a1) + i) + 141), 0);
  }

  for (j = 0; j < 6; ++j)
  {
    target_02042e00((int) a1, *((((u32 *) a1) + j) + 156), 0);
  }

  for (k = 0; k < 3; ++k)
  {
    target_02042e00((int) a1, *((((u32 *) a1) + k) + 162), 0);
  }

  for (m = 0; m < 6; ++m)
  {
    v7 = *((((u32 *) a1) + m) + 165);
    if (v7 != 0)
    {
      target_0200d814((void *) (v7 + 36));
      target_0200d78c((void *) (v7 + 36), 0, -1, 0, 0, 0, 1u);
    }
  }

  v8 = *(((u32 *) a1) + 171);
  if (v8 != 0)
  {
    target_0200d814((void *) (v8 + 36));
    target_0200d78c((void *) (v8 + 36), 0, -1, 0, 0, 0, 1u);
  }
  v9 = target_02007eb0(*(((u32 *) a1) + 54));
  target_02007a08(((int) ((void *) target_021a0a6c)) + (12 * v9), 160, *(((u32 *) a1) + 56), 32 * ((*(((u32 *) a1) + 114)) + 9), 32);
  v10 = target_02009c9c(*(((u32 *) a1) + 54));
  v10 = 20 * v10;
  target_02008e20(((char *) ((void *) target_021a0ad0)) + v10, 0);
  target_0200906c(((char *) ((void *) target_021a0ad0)) + v10, 0, 0, 0x18u, 0x10u, ((char *) a1) + 412, 0, 0);
  target_02009578(((char *) ((void *) target_021a0ad0)) + v10, 0, 0, 24, 16, 5);
  target_02042a18((int) a1);
  *(((u16 *) a1) + 10) = 62;
  *(((u16 *) a1) + 11) = 27;
}



