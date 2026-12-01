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
struct Data_func_01ff81c4_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_func_01ff81fc_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_01ff82f0_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_func_0202ce24_arg1 {
    u8 padding_0[24];
    u32 field_18;
    u8 padding_1c[4];
    u32 field_20;
};
extern int target_02030fec();
extern int target_02031498();
extern void * target_01ff81fc();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_0202ce24();

int  main_0202d090_usa_typed_bounded_records(void *a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  unsigned char *v13; 
  unsigned int i; 
  int v15; 
  struct Data_func_01ff81c4_arg0 v16; 
  int v17; 

  v17 = a4;
  target_02030fec((int)a1, a2);
  if ( target_02031498((int)a1, a2, a3, a4) == 0 )
    return 0;
  target_01ff81c4(&v16);
  target_01ff82f0((struct Data_func_01ff82f0_arg0 *)&v16, a7 / 8, a8 / 8);
  target_0202ce24(
    (int)a1,
    (struct Data_func_0202ce24_arg1 *)&v16,
    a2,
    a3,
    a4,
    a5,
    a6,
    a7,
    a8,
    1);
  v13 = (unsigned char *)v16.field_4;
  for ( i = 0; i < v16.field_8; ++i )
  {
    v15 = *v13++;
    if ( v15 != 0 )
    {
      target_01ff81fc((struct Data_func_01ff81fc_arg0 *)&v16);
      return 0;
    }
  }
  target_01ff81fc((struct Data_func_01ff81fc_arg0 *)&v16);
  return 1;
}

