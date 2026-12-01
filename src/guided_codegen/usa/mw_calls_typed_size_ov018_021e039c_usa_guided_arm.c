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


M2C_UNK target_0200138c();
M2C_UNK target_02004f40();
M2C_UNK target_02005b54();
M2C_UNK target_02005b70();
M2C_UNK target_02008c18();
M2C_UNK target_0200dcd0();
M2C_UNK target_0200feb4();
M2C_UNK target_02011758();
M2C_UNK target_020119c8();
M2C_UNK target_02011b58();
M2C_UNK target_02011bc0();
M2C_UNK target_02011f90();
M2C_UNK target_02012898();
M2C_UNK target_02012968();
M2C_UNK target_020129c0();
M2C_UNK target_02012a90();
M2C_UNK target_0201683c();
M2C_UNK target_02016fac();
M2C_UNK target_020184f8();
M2C_UNK target_020346c0();
M2C_UNK target_02035084();
M2C_UNK target_02045d24();
M2C_UNK target_02046ad8();
M2C_UNK target_021f7b48();
extern M2C_UNK target_020c975c;
extern M2C_UNK target_02207d8c;
extern M2C_UNK target_02207f6c;
extern M2C_UNK target_02207fcc;
extern M2C_UNK target_0220803c;
extern s32 target_021de6f0();
typedef M2C_UNK Function();
void target_020b5f70(void *, unsigned, unsigned, Function *, Function *);

void *ov018_021e039c_usa_guided(void *arg0)
{
  s32 var_r3;
  s32 var_ip;
  void *temp_lr;
  void *temp_r0;
  target_0200138c(arg0 + 0x30548);
  target_02035084(arg0, &target_02207d8c);
  *((M2C_UNK **) (((u8 *) arg0) + 0)) = &target_02207f6c;
  *((M2C_UNK **) (((u8 *) arg0) + 0x30548)) = &target_0220803c;
  *((M2C_UNK **) (((u8 *) arg0) + 0x38)) = &target_02207fcc;
  target_02008c18(arg0 + 0x24E8);
  target_02008c18(arg0 + 0x24FC);
  target_02008c18(arg0 + 0x2510);
  target_02008c18(arg0 + 0x2524);
  target_02008c18(arg0 + 0x2538);
  target_02008c18(arg0 + 0x254C);
  target_02008c18(arg0 + 0x2560);
  target_02008c18(arg0 + 0x2574);
  target_02008c18(arg0 + 0x2588);
  target_02008c18(arg0 + 0x259C);
  target_02008c18(arg0 + 0x25B0);
  target_02008c18(arg0 + 0x25C4);
  target_02008c18(arg0 + 0x25D8);
  target_02011bc0(arg0 + 0x25EC);
  target_020b5f70(arg0 + 0x26D4, 4, 0x174, target_02011b58, target_020129c0);
  target_02011bc0(arg0 + 0x2CA4);
  target_020b5f70(arg0 + 0x2D8C, 2, 0x174, target_02011b58, target_020129c0);
  target_0200feb4(arg0 + 0x3074);
  target_020b5f70(arg0 + 0x314C, 0xD, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x43FC);
  target_020b5f70(arg0 + 0x44D4, 4, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x4A94);
  target_020b5f70(arg0 + 0x4B6C, 5, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x529C);
  target_020b5f70(arg0 + 0x5374, 7, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x5D84);
  target_020b5f70(arg0 + 0x5E5C, 2, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x613C);
  target_020b5f70(arg0 + 0x6214, 0x36, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0xAFB4);
  target_020b5f70(arg0 + 0xB08C, 0x80, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x1688C);
  target_020b5f70(arg0 + 0x16964, 8, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x174E4);
  target_020b5f70(arg0 + 0x175BC, 0x20, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x1A3BC);
  target_020b5f70(arg0 + 0x1A494, 2, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x1A774);
  target_020b5f70(arg0 + 0x1A84C, 2, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x1AB2C);
  target_020b5f70(arg0 + 0x1AC04, 0xA, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x1BA64);
  target_020b5f70(arg0 + 0x1BB3C, 0xE, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x1CF5C);
  target_020b5f70(arg0 + 0x1D034, 0x19, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x1F424);
  target_020b5f70(arg0 + 0x1F4FC, 0xA, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x2035C);
  target_020b5f70(arg0 + 0x20434, 8, 0x170, target_02011758, target_02012898);
  target_0200feb4(arg0 + 0x20FB4);
  target_020b5f70(arg0 + 0x2108C, 8, 0x170, target_02011758, target_02012898);
  target_0200dcd0(arg0 + 0x21C0C);
  target_0200dcd0(arg0 + 0x21CD4);
  target_02011758(arg0 + 0x21D9C);
  target_02011758(arg0 + 0x21F0C);
  target_02011758(arg0 + 0x2207C);
  target_020b5f70(arg0 + 0x221EC, 6, 0x18C, target_020119c8, target_02012968);
  target_02011f90(arg0 + 0x22B34);
  target_02045d24(arg0 + 0x22C10);
  target_02011758(arg0 + 0x23000);
  target_02046ad8(arg0 + 0x23170);
  target_02005b54(arg0 + 0x2347C);
  target_02005b54(arg0 + 0x23484);
  target_020b5f70(arg0 + 0x2348C, 4, 8, target_02005b54, target_02005b70);
  target_02005b54(arg0 + 0x234AC);
  target_021de6f0(arg0 + 0x234B4);
  target_020346c0(arg0 + 0x2BE4C);
  target_0201683c(arg0 + 0x2BE6C);
  target_02012a90(arg0 + 0x2BE78);
  target_02016fac(arg0 + 0x2BF24);
  target_020184f8(arg0 + 0x2BF78);
  target_021f7b48(arg0 + 0x2CFB4);
  var_r3 = 0;
  *((s32 *) (((u8 *) arg0) + 0x24C8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x24CC)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x24D0)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x24D4)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x24D8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x24DC)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x24E0)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x24E4)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B740)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B744)) = 0;
  *((s16 *) (((u8 *) arg0) + 0x2B748)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B74C)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B750)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B754)) = -1;
  *((s32 *) (((u8 *) arg0) + 0x2B758)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B75C)) = -1;
  *((s8 *) (((u8 *) arg0) + 0x2B760)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B761)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B762)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B764)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B768)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B769)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B76C)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B770)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B771)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2B774)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B778)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2B779)) = 0;
  do
  {
    temp_lr = arg0 + var_r3;
    var_ip = 0;
    *((s8 *) (((u8 *) temp_lr) + 0x2BDF9)) = -1;
    loop_2:
    temp_r0 = (temp_lr + (var_ip * 0x10)) + 0x2B000;

    var_ip += 1;
    *((s8 *) (((u8 *) temp_r0) + 0xE09)) = -1;
    if (var_ip < 4)
    {
      goto loop_2;
    }
    var_r3 += 1;
  }
  while (var_r3 < 0x10);
  *((s8 *) (((u8 *) arg0) + 0x2BE68)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BEF8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BEFC)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF00)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF04)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF08)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF0C)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF10)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF14)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF18)) = -1;
  *((s32 *) (((u8 *) arg0) + 0x2BF1C)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x2BF20)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x2CFB0)) = -1;
  *((s8 *) (((u8 *) arg0) + 0x30544)) = 0;
  target_02004f40(&target_020c975c, 0xC, 1);
  return arg0;
}



