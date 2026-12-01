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


M2C_UNK target_02005ba4();
M2C_UNK target_0200ea20();
M2C_UNK target_020346e8();
M2C_UNK target_021f3560();
M2C_UNK target_021f374c();
M2C_UNK target_021f38f0();
M2C_UNK target_021f4510();
M2C_UNK target_021f4584();
M2C_UNK target_021f5ba0();
M2C_UNK target_021f66a4();
M2C_UNK target_021f6df4();
M2C_UNK target_021f6f18();
M2C_UNK target_021f719c();
extern s32 target_021a2bfc;
extern void *target_021a2c1c;
s32 target_021f7958();

void ov018_021ef8f4_usa_ast(void *arg0)
{
  void *temp_ip;
  void *temp_r0;
  target_021f66a4(arg0, 0);
  target_0200ea20(arg0 + 0xCADC, 1);
  target_0200ea20(arg0 + 0xCC4C, 1);
  target_021f4584(arg0);
  temp_ip = target_021a2c1c + 7;
  target_021f719c(arg0, ((*((s32 *) (((u8 *) arg0) + 0x1C604))) * 0x114) + ((s32) temp_ip), (target_021a2bfc * 0x114) + ((s32) temp_ip));
  target_021f6f18(arg0);
  target_021f3560(arg0);
  target_021f5ba0(arg0, target_021a2bfc);
  target_021f38f0(arg0);
  target_021f374c(arg0);
  target_0200ea20(arg0 + 0xB844, 1);
  target_0200ea20(arg0 + 0xBD6C, 0);
  target_0200ea20(arg0 + 0xC124, 0);
  temp_r0 = arg0;
  temp_r0 = temp_r0 + 0xB91C;
  if (target_021f7958(arg0) != 0)
  {
    target_0200ea20(temp_r0, 1);
  }
  else
  {
    target_0200ea20(temp_r0, 0);
  }
  *((u8 *) (((u8 *) arg0) + 0x58)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x58))) & (~0x80));
  target_021f4510(arg0);
  target_021f6df4(arg0, target_021a2bfc, 0);
  target_021f5ba0(arg0, target_021a2bfc);
  target_020346e8(arg0 + 0x1C5E4, target_021a2bfc << 5);
  target_02005ba4(arg0 + 0x25A0, 0x23);
}



