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


M2C_UNK target_02005b84();
M2C_UNK target_02005ba4();
M2C_UNK target_0200aa2c();
M2C_UNK target_0200aa6c();
M2C_UNK target_0200ea20();
s16 target_021ef6ec();

void ov024_021ed43c_usa_ast(void *arg0)
{
  struct ObjectArray_arg0_44188_170_2
  {
    u8 before[278920];
    u8 items[2][368];
  };
  s32 temp_r3;
  s32 var_r8;
  target_02005b84(arg0 + 0x411C8, 0x200);
  target_0200aa6c(arg0 + 0x43280, target_021ef6ec(arg0, *((s32 *) (((u8 *) arg0) + 0x411F4)), 0));
  target_0200aa2c(arg0 + 0x44250, 0xA);
  target_0200aa2c(arg0 + 0x443C0, 0xA);
  var_r8 = 0;
  do
  {
    target_0200ea20((void *) ((s32) ((struct ObjectArray_arg0_44188_170_2 *) arg0)->items[var_r8]), 0);
    var_r8 += 1;
  }
  while (var_r8 < 2);
  *((s16 *) (((u8 *) arg0) + 0x4419C)) = 0x80;
  *((s16 *) (((u8 *) arg0) + 0x4419E)) = 0x32;
  *((s16 *) (((u8 *) arg0) + 0x4430C)) = 0x80;
  *((s16 *) (((u8 *) arg0) + 0x4430E)) = 0x132;
  target_0200aa2c(arg0 + 0x44530, 0xC);
  *((s16 *) (((u8 *) arg0) + 0x4447C)) = 0x180;
  *((s16 *) (((u8 *) arg0) + 0x4447E)) = 0x60;
  target_0200ea20(arg0 + 0x44468, 0);
  temp_r3 = (*((s32 *) (((u8 *) arg0) + 0x4474C)) = *((s32 *) (((u8 *) arg0) + 0x44748)));
  *((s32 *) (((u8 *) arg0) + 0x44750)) = (s32) (temp_r3 + 0x2AA000);
  target_02005ba4(arg0 + 0x462FC, 0x248);
}



