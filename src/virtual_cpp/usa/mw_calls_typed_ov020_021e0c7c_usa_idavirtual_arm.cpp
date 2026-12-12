/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneTimerAndScroll ov020_021e0c7c_usa_idavirtual
#define SetSceneTimerFields target_021e089c
#define ResetConditionalScenePosition target_021e4034
#define ResetRecordBuffer_021e4e04 target_021e4e04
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
struct VirtualInterface0 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void invoke();
};
extern "C" u8 target_020c0b70[];
extern "C" void SetSceneTimerFields(...);
extern "C" void ResetConditionalScenePosition(...);
extern "C" void ResetRecordBuffer_021e4e04(...);

extern "C" void  ResetSceneTimerAndScroll(void *a1)
{
  char *v2; 

  *((u8 *)((u8 *)a1) + 88) &= ~0x80u;
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 9988))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 26244))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 27564))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 27780))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 11308))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 9772))->invoke();
  v2 = (char *)a1;
  if ( a1 != 0 )
    v2 = (char *)((u8 *)a1) + 56;
  *((u32 *)((u8 *)a1) + 2519) = (unsigned int)(v2);
  *((u32 *)((u8 *)a1) + 66686) = 0;
  *((u32 *)((u8 *)a1) + 66687) = 0;
  (*(u32 *)target_020c0b70) = 120;
  ResetRecordBuffer_021e4e04((unsigned int)((u8 *)a1) + 264620);
  *((void **)((u8 *)a1) + 66155) = a1;
  SetSceneTimerFields((unsigned int)((u8 *)a1) + 54848, (*(u32 *)target_020c0b70));
  ResetConditionalScenePosition(a1);
}

