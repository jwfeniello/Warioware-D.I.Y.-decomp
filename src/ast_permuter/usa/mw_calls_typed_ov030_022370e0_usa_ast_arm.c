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
extern int target_0208f7e8();
extern int target_0208f824();
extern int target_0208fd10();
extern int target_020945dc();
extern int target_020947d0();
extern int target_02094ec0();
extern int target_0209ec90();
extern int target_020a8d1c();
extern int target_0220c4a8();
extern int target_0220c578();
extern int target_02214714();
extern int target_02214f28();
extern int target_02215c0c();
extern int target_02242408();
extern int target_022427ac();
extern int target_02243d7c();
extern int target_0224469c();
extern signed char target_02229794();
extern u8 target_0224e570[];
extern u8 target_0224e58c[];
extern u8 target_0224e610[];
extern u8 target_0224e614[];
extern u8 target_0224e628[];
extern u8 target_0224e638[];
extern u8 target_0224e648[];
extern u8 target_0224e658[];
extern u8 target_0224e8d4[];
extern u8 target_0224e8dc[];
extern u8 target_0224e8e0[];
extern u8 target_0224e8fc[];
extern u8 target_0224e904[];
extern u8 target_0224ead0[];
extern u8 target_0224ead2[];
extern u8 target_0224ead4[];
extern u8 target_0224eaf8[];
extern u8 target_0224eafc[];
extern u8 target_0224eb1c[];
extern u8 target_0224ebe2[];
extern u8 target_0224ec94[];
extern u8 target_0224ee44[];
extern u8 target_0224ee48[];
extern u8 target_0224ee94[];
extern u8 target_0224f004[];
extern u8 target_02253194[];
extern u8 target_02255668[];
extern u8 target_022556b0[];
extern u8 target_022556bc[];
extern u8 target_022556c0[];
extern u8 target_022556cc[];
extern u8 target_02255718[];
extern u8 target_0225571c[];
extern u8 target_02255734[];
extern u8 target_02255738[];
extern u8 target_02255740[];
extern u8 target_0225574c[];
extern u8 target_02255760[];
extern u8 target_0225577c[];
extern u8 target_02255788[];
extern u8 target_0225578c[];
extern u8 target_022557a4[];
extern u8 target_022557a8[];
extern void * target_022427d8();
extern void * target_022438b4();
extern void target_0208fbc0();
extern void target_0208fd44();
extern void target_02093df0();
extern void target_0209561c();
extern void target_020956d8();
extern void target_02098a70();
extern void target_0209a95c();
extern void target_0209c4ac();
extern void target_02229838();
extern void target_0222a0a8();
extern void target_0222a254();
extern void target_0222a4a4();
extern void target_0222b3a8();
extern void target_0222ce50();
extern void target_0222d038();
extern void target_0222de28();
extern void target_02232dc4();
extern void target_02232f3c();
extern void target_02232fc8();
extern void target_0223537c();
extern void target_02236414();
extern void target_022365b0();
extern void target_02236a88();
extern void target_0223b89c();
extern void target_0223b8b4();
extern void target_0223d1e0();
extern void target_0223d248();
extern void target_02241c8c();
extern void target_02242540();
extern void target_02242630();
extern void target_02242718();
extern void target_02242960();
extern void target_0224323c();
extern void target_022432e8();
extern void target_022433a8();
extern void target_02243454();
extern void target_0224349c();
extern void target_02243804();
extern void target_022438d8();
extern void target_02243958();
extern void target_022440e8();
extern void target_02244710();
extern void target_02244974();
extern void target_02244c20();
extern void target_02244c28();


void ov030_022370e0_usa_ast()
{
  int v0;
  int v1;
  int v2;
  int v3;
  if ((*(((u8 *) (*((u32 *) (target_0225574c + 0x8)))) + 68)) != 0)
  {
    v0 = target_0208f7e8((unsigned short) (*((u16 *) (target_0225574c + 0x4))), 29);
    v1 = target_0208f824((unsigned short) (*((u16 *) (target_0225574c + 0x4))), 29);
    v2 = v1 - 51;
    v2 = (v2 << 16) & 0x1FF0000;
    v3 = (v1 - 51) + ((u8 *) target_0224ec94)[v0];
    *((volatile u32 *) 0x4000010u) = v2;
    *((volatile u32 *) 0x4000018u) = (v3 << 16) & 0x1FF0000;
    *(((u8 *) (*((u32 *) (target_0225574c + 0x8)))) + 68) = 0;
  }
}



