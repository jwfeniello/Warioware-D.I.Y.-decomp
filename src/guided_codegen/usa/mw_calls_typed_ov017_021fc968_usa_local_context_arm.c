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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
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
#define __PAIR64__(hi, lo) (((u64)(u32)(hi) << 32) | (u32)(lo))
#define __SPAIR64__(hi, lo) ((s64)__PAIR64__(hi, lo))
#define __PAIR32__(hi, lo) (((u32)(u16)(hi) << 16) | (u16)(lo))
extern int target_0200aa84();
extern int target_0202ed94();
extern int target_02030328();
extern int target_0203039c();
extern int target_02030964();
extern int target_02030b3c();
extern int target_02030f50();
extern int target_02030f94();
extern int target_02031018();
extern int target_020310a4();
extern int target_02031408();
extern int target_02031458();
extern int target_0203187c();
extern int target_020318e8();
extern int target_020b3f68();
extern int target_021ff77c();
extern signed char *target_0200c3cc();
extern u8 target_020ca010[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0b20[];
extern u8 target_021a2760[];
extern u8 target_021a2ba0[];
extern u8 target_021a2ba4[];
extern u8 target_021a2c24[];
extern u8 target_021a2c64[];
extern u8 target_021a2c68[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_022010ac[];
extern u8 target_02202600[];
extern u8 target_0220328c[];
extern u8 target_02203544[];
extern u8 target_02203704[];
extern u8 target_02203944[];
extern u8 target_02203d04[];
extern u8 target_02204184[];
extern u8 target_02204984[];
extern u8 target_02205524[];
extern u8 target_02205be4[];
extern u8 target_02205da4[];
extern u8 target_02206024[];
extern u8 target_02206424[];
extern unsigned char target_02030fec();
extern unsigned int target_0200e360();
extern unsigned short target_02031200();
extern unsigned short target_0203127c();
extern unsigned short target_0203135c();
extern unsigned short target_02031868();
extern void *target_01ff81fc();
extern void *target_021f6b84();
extern void *target_021f6fd0();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff8398();
extern void target_01ff8724();
extern void target_02005ba4();
extern void target_02005f8c();
extern void target_02008fe0();
extern void target_0200910c();
extern void target_0200aa2c();
extern void target_0200e460();
extern void target_0200e47c();
extern void target_0200e4a4();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0200ee5c();
extern void target_0200ef44();
extern void target_0200ef78();
extern void target_0200f084();
extern void target_0200f274();
extern void target_02011960();
extern void target_02012198();
extern void target_020168f8();
extern void target_020169b0();
extern void target_020176c4();
extern void target_0202cce8();
extern void target_02030fd8();
extern void target_02035d60();
extern void target_020375f0();
extern void target_020376c4();
extern void target_02037970();
extern void target_02037ad4();
extern void target_02037bd4();
extern void target_02038514();
extern void target_020388fc();
extern void target_02038ab8();
extern void target_02038ca0();
extern void target_0203b330();
extern void target_0203b350();
extern void target_0203b390();
extern void target_0203b55c();
extern void target_021fb984();
extern void target_021fd148();
extern void target_021fd548();
extern void target_021fd698();
extern void target_021fdc98();
extern void target_021fdd2c();
extern void target_021fe128();
extern void target_021fe378();
extern void target_021fefa4();
extern void target_021ff348();
extern void target_021ff4e0();
extern void target_021ff690();

void ov017_021fc968_usa_local_context(void *a1, int a2, unsigned int a3) {
  int v6;
  int v7;
  int v8;
  char *v9;

  v6 = target_0203135c((*(u32 *)(target_021cad24 + 0xb2c)));
  v7 = v6;
  if (a2 != 0)
    v8 = v6 - a3;
  else
    v8 = v6 + a3;
  u8 *context = target_021a0ae4;
  if (a2 != 0)
    v9 = (char *)a1 + 9772;
  else
    v9 = (char *)a1 + 9792;
  target_02008fe0(((void *)context), 3, 5, v9);
  target_02037970(((void *)context), 9, 7, v7, 3, 15);
  target_02037970(((void *)context), 17, 7, a3, 3, 15);
  target_02037970(((void *)context), 25, 7, v8, 4, 15);
}
