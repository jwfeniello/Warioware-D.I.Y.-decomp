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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ba9c0;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_022089dc;
extern M2C_UNK target_0220b5e0;
extern s32 target_01ffe200;
extern s32 target_021a2760;
extern s32 target_021cb850;
extern u64 target_020b4174_pair();
s16 target_0200eeec(void *);
s32 target_01ff80b4(M2C_UNK *, s32, s32);
s32 target_0200604c(void *, s32);
s32 target_0202dde8(s32);
s32 target_0202de40(s32);
s32 target_0202de9c(s32);
s32 target_02030a34(void *, s32, s32);
s32 target_02030ad8(s32, s32);
s32 target_02030f94(s32, s32);
s32 target_020313b4(s32);
s32 target_02031458(s32, s32, s32);
s32 target_02039dbc(void);
s32 target_020b3f68(s32, s32);
s32 target_020b4174(s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32 target_0200e360(void *);
u32 target_0202d690(s32, s32, s32);
u32 target_021e389c(u32, u32, u32);
void target_01ffc2e4(void **, s32);
void target_01ffd0e0(void **, s32);
void target_01ffd8f4(void **, s32, s32, s32);
void target_01ffdcbc(void *, s32, s32, s32);
void target_02001c50(void *, s32);
void target_02005b84(void *, s32);
void target_02005ba4(void *, s32);
void target_02005bb0(void *, s32);
void target_02005bbc(void *, s32);
void target_02005be0(void *, s32);
void target_02008ec0(void *, s32, s32, u32, u32, s32);
void target_0200906c(void *, s32, s32, u32, u32, void *, s32, s32);
void target_0200aa2c(void *, s16);
void target_0200d49c(void *);
void target_0200e460(void *);
void target_0200e4a4(void *);
void target_0200e560(void *, s16, s16);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200ef44(void *, s16, s16);
void target_02011910(void *);
void target_02011960(void *, s32, s32);
void target_02011994(void *, s32, s32);
void target_02016854(void *, void *, s32, s16);
void target_02032fd8(void *, s32, s32);
void target_02038ca0(void *, void *, s32);
void target_02039864(void *);
void target_0208c368(void **, s8);
void target_021e31d0(void *, s32);
void target_021e8274(void *, void *);
void target_021e93b8(s32 *, s32, s32);
void target_021ea514(s32 *, s32, s32);
void target_021eb858(s16 *, s32, s16);
void target_021f17e0(void *, s8, void *, M2C_UNK *, s32);
void target_021f697c(void *, s32, s32, s32, s32);
void target_021f69e8(void *, s32, s32, s32, s32);
void target_021f73c0(void *);
void target_021f7418(void *);
void target_021f7470(void *);
void target_021f750c(void *);
void target_021f75ac(void *);
void target_021f7684(void *);
void target_021f76dc(void *);
void target_021f7b18(void *, s32);
void target_021f908c(void *);
void target_021f9654(void *);
void target_021f9724(void *);
void target_021fb9cc(void *, s16, s16, s32);
void target_021fc800(void *);
void target_021fc8a0(void *);
void target_021fd3ac(void *);
void target_021fd5b0(void *, s32, s32, s32);
void target_021fdb88(void *, s32);
void target_021fde10(void *, s32);
void target_021fe0d0(void *, s32);
void target_021feafc(void *, s32);
void target_021ffe5c(void *, s32);
void target_0220044c(void *, s32);
void target_02200694(void *, s32);
void target_022008d0(void *, s32);
void target_022011e0(void *, s32);
void target_02201284(void *, s32);
void target_022018bc(void *);
void target_0220197c(void *, s32);
void target_02201c10(void *, s32);
void target_02201d1c(void *, s32);
void target_02202038(void *, s32);
void target_02202ad0(void *);
void target_02202c3c(void *, s32);
void target_02203818(void *);
void target_02203fc4(void *);
void target_022041c0(void *);
void target_02204278(void *, s32, s32);


void ov019_021eac24_usa_ast(void *arg0, void *arg1)
{
  s32 temp_r2;
  s32 temp_r8;
  s32 temp_r9;
  s32 var_r10;
  s32 var_r2;
  if ((((u32) ((*((u8 *) (((u8 *) arg1) + 0x20))) << 0x1C)) >> 0x1F) == 0)
  {
    return;
  }
  if ((((u32) ((*((u8 *) (((u8 *) arg0) + 0x10650))) << 0x1C)) >> 0x1F) != 0)
  {
    temp_r2 = *((s32 *) (((u8 *) arg1) + 0xC));
    if (((s32) (((s32) (temp_r2 + (((u32) (temp_r2 >> 0xB)) >> 0x14))) >> 0xC)) <= 0x14)
    {
      return;
    }
    target_021f9654(arg0);
    target_0200ea20(arg0 + 0x10630, 0);
    return;
  }
  temp_r8 = *((s32 *) (((u8 *) arg0) + 0x10FB8));
  temp_r9 = target_02031458(*((s32 *) (((u8 *) (&target_021cad24)) + 0xB2C)), *((s32 *) (((u8 *) arg0) + 0x2B768)), *((s32 *) (((u8 *) arg0) + 0x2B818)));
  var_r10 = 0;
  do
  {
    if (var_r10 == temp_r8)
    {
      var_r2 = 4;
    }
    else
      if (var_r10 < temp_r9)
    {
      var_r2 = 0;
    }
    else
    {
      var_r2 = 8;
    }
    target_02011960((void *) (((var_r10 + 6) * 0x170) + ((s32) (arg0 + 0xFF00))), 0, var_r2);
    var_r10 += 1;
  }
  while (var_r10 < 4);
}



