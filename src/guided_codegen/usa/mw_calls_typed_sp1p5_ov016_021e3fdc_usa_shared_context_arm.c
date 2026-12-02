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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
target_0200136c();
target_02005ba4();
target_02005f8c();
target_02008fac();
target_02009380();
target_02009770();
target_02009b8c();
target_0200e360();
target_0200e4a4();
target_0200ea20();
target_0200ee2c();
target_0200efac();
target_0200f144();
target_0200f274();
target_020116a4();
target_02011960();
target_02012198();
target_02037bd4();
target_020387d4();
target_02038bbc();
target_02038c68();
target_021e0694();
target_021e296c();
target_021e2a0c();
target_021e2abc();
target_021e2cb0();
target_021e2e78();
target_021e3268();
target_021e3358();
target_021e3684();
target_021e37c4();
target_021e3aa0();
target_021e3bec();
target_021e3dec();
target_021e4064();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021e41a0;
extern M2C_UNK target_021e41ec;
extern M2C_UNK target_021e421c;
extern M2C_UNK target_021e53f0;
extern M2C_UNK target_021e6108;
extern s32 target_021a2c24;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
s32 target_02007eb0();
s32 target_021e3890();
s8 *target_0200c3cc();
u16 target_021e38b8();

void ov016_021e3fdc_usa_shared_context(void *arg0) {
  M2C_UNK *context = &target_020c94f4;

  if (M2C_FIELD(arg0, s32 *, 0xC6E8) == 0x1000) {
    target_021e2a0c(arg0, arg0 + 0x5B40, 1);
  } else {
    M2C_FIELD(&(*context), s32 *, 0x138) =
        (s32)((M2C_FIELD(&(*context), s32 *, 0x138) | 1) & ~8);
  }
  target_021e4064(arg0, M2C_FIELD(arg0, s32 *, 0xC6C4));
}
