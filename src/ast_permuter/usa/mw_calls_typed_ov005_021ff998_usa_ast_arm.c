/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferChannelStatus ov005_021ff998_usa_ast
#define HasTransferField0C target_0201daf4
#define GetTransferStateByte target_0201dc54
#define GetTransferChannelMode target_0201dc78
#define CountActiveChannels target_0201e204
/* NAMES END */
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


extern void *target_021a2b34;
s32 HasTransferField0C();
s32 GetTransferStateByte();
s32 GetTransferChannelMode();
u32 CountActiveChannels();

s32 GetTransferChannelStatus(void *arg0)
{
  s32 temp_r0;
  u8 temp_r4;
  s32 var_r5;
  s32 var_r6;
  s32 var_r7;
  void *temp_r8;
  temp_r8 = target_021a2b34;
  var_r5 = 0;
  temp_r4 = *((u8 *) (((u8 *) arg0) + 0x28E82));
  var_r6 = 0;
  var_r7 = 0;
  if (GetTransferStateByte(temp_r8) != 0)
  {
    return -1;
  }
  if (HasTransferField0C(temp_r8) == 0)
  {
    return 0x7007B;
  }
  temp_r0 = GetTransferChannelMode(temp_r8);
  switch (temp_r0)
  {
    case 5:
      var_r7 = 1;
      break;

    case 4:
      var_r6 = 1;
      break;

    case 1:
      var_r5 = 1;
      break;

  }

  if (CountActiveChannels(temp_r8) < 2U)
  {
    var_r6 = 1;
  }
  if (((*((u8 *) (((u8 *) arg0) + 0x28E8C))) == 0) && ((*((u8 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x28E7C)))) + 1))) == 0))
  {
  }
  else
  {
    var_r7 = 1;
  }
  if (temp_r4 == 0)
  {
    var_r6 = 0;
  }
  if (var_r5 != 0)
  {
    return 0x7007C;
  }
  if (var_r6 != 0)
  {
    return 0x7007A;
  }
  if (var_r7 != 0)
  {
    return 0x7007B;
  }
  return -1;
}



