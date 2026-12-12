/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
#define MemCopyBytes target_020a8c44
#define MemMove target_020a8c64
#define RecvIntoBuffer target_02060e18
#define StrToLongBase10 target_020ad0a4
#define gsirealloc target_02051214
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

M2C_UNK target_020506bc();
M2C_UNK target_02061350();
M2C_UNK target_02063a80();
M2C_UNK target_0206a23c();
M2C_UNK target_0206a260();
M2C_UNK MemCopyBytes();
M2C_UNK MemMove();
extern M2C_UNK target_020c4958;
extern M2C_UNK target_020c495c;
extern M2C_UNK target_020c4990;
extern M2C_UNK target_020c49c8;
extern s8 target_020c4988;
extern s8 target_020c49a0;
extern s8 target_020c49a8;
extern s8 target_020c49b0;
extern s8 target_020c49b8;
extern s8 target_020c49c0;
extern s8 target_020c49f0;
s32 target_02050664();
s32 target_0205eb30();
s32 target_0205f760();
s32 RecvIntoBuffer();
s32 target_02060f68();
s32 target_02065750();
s32 target_0206579c();
s32 target_020657d8();
s32 target_02069ee4();
s32 target_02069fbc();
s32 strncmp();
s32 StrToLongBase10();
s8 * gsirealloc();
s8 * target_020ab7b4();
void target_02060b9c();


s32 main_0205e590_usa_ast(s32 **arg0)
{
  void *sp10;
  s32 spC;
  s32 sp8;
  s32 *temp_r8;
  s32 temp_r0;
  s32 temp_r0_10;
  s32 temp_r0_2;
  s32 temp_r0_3;
  s32 temp_r0_4;
  s32 temp_r0_5;
  s32 temp_r0_8;
  s32 temp_r9;
  s32 var_r1;
  s8 *temp_r0_7;
  s8 *temp_r0_9;
  s8 *temp_r10;
  s8 *temp_r10_2;
  s8 *temp_r1;
  s32 temp_r0_6;
  s8 *var_r10;
  sp8 = 0;
  temp_r8 = *arg0;
  temp_r9 = target_02050664();
  loop_1:
  target_02063a80(arg0, ((u8 *) temp_r8) + 0x210);

  if (((s32) (*((s32 *) (((u8 *) temp_r8) + 0x218)))) > 0)
  {
    *((s32 *) (((u8 *) temp_r8) + 0x630)) = temp_r9;
  }
  temp_r0_5 = target_02060f68(arg0, *((s32 *) (((u8 *) temp_r8) + 0x1F0)), ((u8 *) temp_r8) + 0x210, &sp8, 1, &target_020c4958);
  if (temp_r0_5 != 0)
  {
    return temp_r0_5;
  }
  temp_r0_4 = RecvIntoBuffer(arg0, *((s32 *) (((u8 *) temp_r8) + 0x1F0)), ((u8 *) temp_r8) + 0x1F8, &spC, &sp8, &target_020c4958);
  if (temp_r0_4 != 0)
  {
    if (temp_r0_4 != 3)
    {
      return temp_r0_4;
    }
    target_0206a23c(arg0, 5, &target_020c495c);
    target_02061350(arg0, 3, 1);
    return 3;
  }
  var_r10 = target_020ab7b4(*((s8 **) (((u8 *) temp_r8) + 0x1F8)), &target_020c4988);
  if (var_r10 != 0)
  {
    loop_11:
    *((s32 *) (((u8 *) temp_r8) + 0x630)) = temp_r9;

    *var_r10 = 0;
    var_r1 = var_r10 - (*((s8 **) (((u8 *) temp_r8) + 0x1F8)));
    spC = var_r1;
    if (var_r1 > ((s32) (*((s32 *) (((u8 *) temp_r8) + 0x20C)))))
    {
      if (var_r1 < 0x800)
      {
        var_r1 = 0x800;
      }
      temp_r0_6 = (*((u32 *) (((u8 *) temp_r8) + 0x20C))) + var_r1;
      *((s32 *) (((u8 *) temp_r8) + 0x20C)) = temp_r0_6;
      temp_r0_7 = gsirealloc(*((s8 **) (((u8 *) temp_r8) + 0x208)), ((u8 *) temp_r0_6) + 1);
      if (temp_r0_7 == 0)
      {
        target_0206a260(arg0, &target_020c4990);
        return 1;
      }
      *((s8 **) (((u8 *) temp_r8) + 0x208)) = temp_r0_7;
      goto block_17;
    }
    block_17:
    MemCopyBytes(*((s8 **) (((u8 *) temp_r8) + 0x208)), *((s8 **) (((u8 *) temp_r8) + 0x1F8)), spC + 1);

    temp_r1 = ((u8 *) var_r10) + 7;
    temp_r0_8 = (*((s32 *) (((u8 *) temp_r8) + 0x200)) = (*((s32 *) (((u8 *) temp_r8) + 0x200))) - (temp_r1 - (*((s8 **) (((u8 *) temp_r8) + 0x1F8)))));
    MemMove(*((s8 **) (((u8 *) temp_r8) + 0x1F8)), temp_r1, ((u8 *) temp_r0_8) + 1);
    temp_r10 = *((s8 **) (((u8 *) temp_r8) + 0x208));
    temp_r0_9 = target_020ab7b4(temp_r10, &target_020c49a0);
    if (temp_r0_9 != 0)
    {
      if (target_02065750(arg0, &sp10, StrToLongBase10(((u8 *) temp_r0_9) + 4)) != 0)
      {
        temp_r0_3 = target_020657d8(arg0, sp10, *((s8 **) (((u8 *) temp_r8) + 0x208)));
        if (temp_r0_3 != 0)
        {
          return temp_r0_3;
        }
      }
      goto block_32;
    }
    if (target_02069ee4(arg0, temp_r10, 1) != 0)
    {
      return 4;
    }
    temp_r10_2 = *((s8 **) (((u8 *) temp_r8) + 0x208));
    if (strncmp(temp_r10_2, &target_020c49a8, 4) == 0)
    {
      temp_r0_2 = target_0205eb30(arg0, temp_r10_2);
      if (temp_r0_2 != 0)
      {
        return temp_r0_2;
      }
      goto block_32;
    }
    if (strncmp(temp_r10_2, &target_020c49b0, 4) != 0)
    {
      if (strncmp(temp_r10_2, &target_020c49b8, 4) == 0)
      {
        target_02069fbc(temp_r10_2, &target_020c49b8, ((u8 *) temp_r8) + 0x610, 0x19);
        goto block_32;
      }
      if (strncmp(temp_r10_2, &target_020c49c0, 5) == 0)
      {
        temp_r0 = target_0205f760(arg0, temp_r10_2);
        if (temp_r0 != 0)
        {
          return temp_r0;
        }
      }
      goto block_32;
    }
    block_32:
    var_r10 = target_020ab7b4(*((s8 **) (((u8 *) temp_r8) + 0x1F8)), &target_020c4988);

    if (var_r10 == 0)
    {
      goto block_33;
    }
    goto loop_11;
  }
  block_33:
  if ((sp8 != 0) && ((*((s32 *) (((u8 *) temp_r8) + 0x1F4))) != 5))
  {
    target_0206a23c(arg0, 7, &target_020c49c8);
    target_02061350(arg0, 3, 1);
    return 0;
  }

  temp_r0_10 = target_0206579c(arg0);
  if (temp_r0_10 != 0)
  {
    target_020506bc(0xA);
  }
  if (temp_r0_10 == 0)
  {
    if (((u32) (temp_r9 - (*((s32 *) (((u8 *) temp_r8) + 0x630))))) > 0x1D4C0U)
    {
      target_02060b9c(arg0, ((u8 *) temp_r8) + 0x210, &target_020c49f0);
      *((s32 *) (((u8 *) temp_r8) + 0x630)) = temp_r9;
    }
    return 0;
  }
  goto loop_1;
}



