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
extern int target_0220c4a8();
extern int target_0220c578();
extern int target_02215c0c();
extern u8 target_02253194[];
extern u8 target_0225577c[];
extern void target_0222a4a4();
extern void target_0222de28();
extern void target_0223537c();
extern void target_0223d1e0();
extern void target_0223d248();
extern void target_02244c28();

void  ov030_02221b5c_usa_typed_bounded()
{
  int *i; 

  for ( i = (int *)(*(u32 *)target_02253194); (*(u32 *)target_02253194) != 0; i = (int *)(*(u32 *)target_02253194) )
  {
    (*(u32 *)target_02253194) = i[3];
    target_02215c0c(4, i[1], i[2]);
    target_02215c0c(4, (int)i, 0);
  }
  (*(u32 *)target_02253194) = 0;
  (*(u32 *)(target_02253194 + 0x4)) = 0;
}

void  ov030_0223a6ec_usa_typed_bounded(int a1)
{
  int v1; 
  int v3; 

  if ( (*(u32 *)(target_0225577c + 0x4)) == 0 || (v1 = target_0220c4a8()) != 0 )
  {
    target_0222a4a4();
    target_0223d248();
    if ( (*(u32 *)(target_0225577c + 0x4)) != 0 && v1 > 0 )
    {
      (*(u8 *)target_0225577c) = 1;
      target_0223d1e0(17);
    }
    else
    {
      if ( (*(u32 *)(target_0225577c + 0x4)) != 0 )
        v3 = target_0220c578();
      else
        v3 = -50199;
      if ( v3 >= -10 )
        v3 = -50199;
      target_0223537c(v3);
      target_0223d1e0(18);
    }
    target_0222de28((int *)0x0223a5fcu);
    target_02244c28(0, (void *)a1);
  }
}

