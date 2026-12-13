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
extern void target_0200910c();
extern void target_02009618();
extern void target_02009810();
extern void target_02039e48();

void  main_02037f64_eur_layout(void *a1)
{
    struct ObjectFields {
        u8 reserved_0[9100];
        u8 field_238c;
        u8 reserved_238d[63];
        u32 field_23cc;
        u32 field_23d0;
        u32 field_23d4;
        u8 reserved_23d8[13];
        u8 field_23e5;
    };
    struct ObjectFields *object=(struct ObjectFields *)a1;

  int v2; 
  int v3; 

  v2 = object->field_23d4;
  if ( v2 != 0 )
  {
    target_02039e48(a1, v2);
    object->field_23d4 = 0;
  }
  v3 = object->field_23e5 != 0 && object->field_23cc == object->field_23d0;
  target_0200910c(((void *)0x21a1848u), 0, 20, 0x20u, 4u, ((char *)&object->field_238c), 0, 4 * v3);
  target_02009810(((void *)0x21a1848u), 4u, 21, 0xD010u, 0x1Bu, 3u);
  target_02009618(((void *)0x21a1848u), 3u, 0x14u, 29, 4, 13);
}

