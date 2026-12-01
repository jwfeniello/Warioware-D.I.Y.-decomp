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
M2C_UNK target_02005bb0();
M2C_UNK target_0200aa2c();
M2C_UNK target_0200d814();
M2C_UNK target_0200ea20();
M2C_UNK target_021e41c4();
M2C_UNK target_021e42ec();
extern M2C_UNK target_020c94f4;
extern s32 target_020c0b70;
s16 target_021ef6ec();
s32 target_020b3f68();

void ov024_021ebfcc_usa_ast(void *arg0)
{
  struct ObjectArray_arg0_44188_170_2
  {
    u8 before[278920];
    u8 items[2][368];
  };
  struct ObjectArray_arg0_438e8_170_4
  {
    u8 before[276712];
    u8 items[4][368];
  };
  s32 temp_r0;
  s32 temp_r3;
  s32 var_r7;
  s32 var_r7_2;
  s32 var_r8;
  void *temp_r1;
  void *temp_r9;
  target_0200aa2c(arg0 + 0x43280, target_021ef6ec(arg0, *((s32 *) (((u8 *) arg0) + 0x411F4)), 5));
  *((s32 *) (((u8 *) arg0) + 0x432B4)) = target_020b3f68(target_020c0b70 << 0xC, 0x78);
  var_r7 = 0;
  do
  {
    target_0200ea20((void *) ((s32) ((struct ObjectArray_arg0_438e8_170_4 *) arg0)->items[var_r7]), 0);
    var_r7 += 1;
  }
  while (var_r7 < 4);
  target_0200ea20(arg0 + 0x44468, 0);
  var_r7_2 = 0;
  do
  {
    target_0200ea20((void *) ((s32) ((struct ObjectArray_arg0_44188_170_2 *) arg0)->items[var_r7_2]), 0);
    var_r7_2 += 1;
  }
  while (var_r7_2 < 2);
  var_r8 = 0;
  do
  {
    temp_r0 = var_r8 * 0x170;
    temp_r1 = arg0 + temp_r0;
    temp_r9 = (arg0 + 0x43328) + temp_r0;
    *((s16 *) (((u8 *) temp_r1) + 0x4333C)) = 0;
    *((s16 *) (((u8 *) temp_r1) + 0x4333E)) = 0;
    target_0200d814(temp_r9 + 0x24);
    target_0200ea20((arg0 + 0x43328) + temp_r0, 0);
    var_r8 += 1;
  }
  while (var_r8 < 2);
  target_0200ea20(arg0 + 0x445D8, 0);
  target_02005bb0(arg0 + 0x411C8, 1);
  target_02005b84(arg0 + 0x411C8, 0x1FB);
  target_021e41c4(arg0);
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x68)) = 1;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x6C)) = 1;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x190)) = 1;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0x194)) = 1;
  temp_r3 = *((s32 *) (((u8 *) arg0) + 0x44748));
  *((s32 *) (((u8 *) arg0) + 0x4474C)) = temp_r3;
  *((s32 *) (((u8 *) arg0) + 0x44750)) = (s32) (temp_r3 + 0xAA000);
  target_02005ba4(arg0 + 0x462FC, 0x246);
  target_021e42ec(arg0, arg0 + 0x462FC);
}



