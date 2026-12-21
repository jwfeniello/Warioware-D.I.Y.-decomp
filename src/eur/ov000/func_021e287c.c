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
extern int target_0200602c();
extern int target_02007f50();
extern u8 target_020ca1f4[];
extern u8 target_020cad10[];
extern u8 target_021a176c[];
extern u8 target_021a17d0[];
extern u8 target_021a1820[];
extern u8 target_021e4124[];
extern u8 target_021e4158[];
extern u8 target_021e4164[];
extern void target_01ff87cc();
extern void target_0200136c();
extern void target_02005fd0();
extern void target_02007af8();
extern void target_02008e7c();
extern void target_0200910c();
extern void target_0200b090();
extern void target_0200eafc();
extern void target_021e22a0();
extern void target_021e2a7c();

void  ov000_021e287c_eur_layout(void *a1)
{
    struct ObjectFields {
        u8 reserved_0[9488];
        u8 field_2510;
        u8 reserved_2511[999];
        u8 field_28f8;
        u8 reserved_28f9[26207];
        u8 field_8f58;
        u8 reserved_8f59[2215];
        u32 field_9800;
        u8 reserved_9804[12];
        u32 field_9810;
    };
    struct ObjectFields *object=(struct ObjectFields *)a1;

  int v2; 
  int v3; 

  target_021e22a0(a1);
  target_0200eafc(((char *)&object->field_8f58), 0);
  (*(u32 *)(target_020ca1f4 + 0xb8)) = 0;
  (*(u32 *)(target_020ca1f4 + 0x1e0)) = 0;
  (*(u32 *)(target_020ca1f4 + 0xc0)) = 0;
  (*(u32 *)(target_020ca1f4 + 0x1e8)) = 0;
  (*(u32 *)(target_020ca1f4 + 0xb4)) = 0;
  (*(u32 *)(target_020ca1f4 + 0x1dc)) = 0;
  (*(u32 *)(target_020ca1f4 + 0xbc)) = 0;
  (*(u32 *)(target_020ca1f4 + 0x1e4)) = 0;
  (*(u32 *)(target_020ca1f4 + 0x138)) = 17;
  (*(u32 *)(target_020ca1f4 + 0x194)) = 0;
  (*(u32 *)(target_020ca1f4 + 0x190)) = 2;
  (*(u32 *)(target_020ca1f4 + 0x198)) = 2;
  (*(u32 *)(target_020ca1f4 + 0x18c)) = 3;
  (*(u32 *)(target_020ca1f4 + 0x13c)) = 2;
  (*(u32 *)(target_020ca1f4 + 0x10)) = 17;
  (*(u32 *)(target_020ca1f4 + 0x68)) = 2;
  (*(u32 *)(target_020ca1f4 + 0x70)) = 1;
  (*(u32 *)(target_020ca1f4 + 0x6c)) = 2;
  (*(u32 *)(target_020ca1f4 + 0x64)) = 3;
  (*(u32 *)(target_020ca1f4 + 0x14)) = 2;
  target_02008e7c(((void *)target_021a1820), 2, 0);
  target_02008e7c(((void *)target_021a17d0), 2, 0);
  target_0200136c((target_021e4124));
  v2 = target_02007f50(24);
  target_02007af8((char *)((void *)target_021a176c) + 12 * v2, (target_021e4158), 0);
  v3 = target_02007f50(40);
  target_02007af8((char *)((void *)target_021a176c) + 12 * v3, (target_021e4158), 0);
  target_0200b090(16, (target_021e4164), 0, 1);
  target_0200b090(32, (target_021e4164), 0, 1);
  target_01ff87cc(((char *)&object->field_2510), 52, 0);
  target_021e2a7c((unsigned char *)a1, 20, 1);
  target_021e2a7c((unsigned char *)a1, 36, 1);
  target_0200910c(((void *)target_021a1820), 0, 0, 0x20u, 0x33u, ((char *)&object->field_28f8), 0, 0);
  target_0200910c(((void *)target_021a17d0), 0, 0, 0x20u, 0x33u, ((char *)&object->field_28f8), 0, 24);
  object->field_9810 = 0;
  target_0200602c((int)((void *)target_020cad10));
  target_02005fd0(((void *)target_020cad10), 333);
  object->field_9800 = 1;
}

