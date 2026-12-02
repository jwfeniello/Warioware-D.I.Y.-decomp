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
extern int target_020017cc();
extern int target_02002c04();
extern int target_02002c48();
extern int target_02002c8c();
extern int target_02002efc();
extern int target_02003274();
extern int target_02003314();
extern int target_020033c8();
extern int target_02003418();
extern int target_02003474();
extern int target_020076b4();
extern int target_0208dce0();
extern int target_0208dea0();
extern int target_0208e930();
extern int target_02098d78();
extern int target_02098dc0();
extern int target_0209ad28();
extern int target_020a7c48();
extern u8 target_020b7500[];
extern u8 target_020bfdd0[];
extern u8 target_020c94a8[];
extern u8 target_0219f010[];
extern u8 target_0219f920[];
extern u8 target_021a2b3c[];
extern u8 target_027e0000[];
extern unsigned char target_02003068();
extern unsigned short * target_02005950();
extern void *** target_0200180c();
extern void target_0200138c();
extern void target_0200147c();
extern void target_020017e4();
extern void target_02001820();
extern void target_02001840();
extern void target_02002620();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002b8c();
extern void target_02003054();
extern void target_020030a0();
extern void target_020030b4();
extern void target_020030c8();
extern void target_020030e8();
extern void target_020030fc();
extern void target_02004fdc();
extern void target_02005000();
extern void target_02005ca0();
extern void target_0208bf3c();
extern void target_0208c33c();
extern void target_0208c368();
extern void target_0208dd2c();
extern void target_0208fdc8();
extern void target_0208fe30();
extern void target_02091324();
extern void target_02093e28();
extern void target_02094eec();
extern void target_02094f6c();
extern void target_02094fdc();
extern void target_0209505c();
extern void target_0209528c();
extern void target_02095408();
extern void target_02095468();
extern void target_02098a98();
extern void target_02098f14();
extern void target_0209af24();
extern void target_020a8c64();
extern void target_020b68d0();

unsigned short * main_02005950_usa_value_pairs(void *a1, int a2)
{
  int v2; 
  int v3; 
  int i; 

  if ( *((u32 *)a1 + 517) == 1 && (v2 = *((u32 *)a1 + 519)) != 0 )
  {
    v3 = *((u32 *)a1 + 520) - a2;
    if (v3 >= 0) return (unsigned short *)(v2 + 8 * v3);
    return (unsigned short *)target_020b7500;
  }
  else
  {
    for ( i = *(u32 *)a1 - a2; i < 0; i += 256 )
      ;
    while ( i >= 256 )
      i -= 256;
    return (unsigned short *)(((char *)a1 + 8) + 8 * i);
  }
}
