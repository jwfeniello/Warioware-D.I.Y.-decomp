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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK target_01ff87cc();
M2C_UNK target_0200aa2c();
M2C_UNK target_0200c084();
M2C_UNK target_0200c250();
M2C_UNK target_0200ea20();
M2C_UNK target_0209561c();
M2C_UNK target_021debec();
M2C_UNK target_021ef884();
M2C_UNK target_021efc30();
M2C_UNK target_021f031c();
M2C_UNK target_021f46a4();
M2C_UNK target_021fa5b0();
M2C_UNK target_021fa784();
M2C_UNK target_021fbcd8();
M2C_UNK target_021fc004();
M2C_UNK target_021fc71c();
M2C_UNK target_0220185c();
M2C_UNK target_0220193c();
M2C_UNK target_02201974();
M2C_UNK target_02201b00();
M2C_UNK target_02201bec();
M2C_UNK target_02201e48();
M2C_UNK target_022025a8();
M2C_UNK target_0220276c();
M2C_UNK target_02202800();
M2C_UNK target_02202a90();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205238;
extern M2C_UNK target_02205258;
extern M2C_UNK target_02205548;
extern M2C_UNK target_02205730;
extern M2C_UNK target_02205738;
extern M2C_UNK target_02205790;
extern M2C_UNK target_02205fa0;
extern s32 target_021f0880();
extern s32 target_021f08d0();
extern s32 target_021f0910();
extern void *target_021a2b90;
s32 target_0200c3cc();
s32 target_021efa54();
s32 target_021efb34();
s32 target_021efb78();
s32 target_021efbbc();
s32 target_021f0774();
u32 target_021efc68();
void target_021f1550();
void target_021f15b0();
void target_021f15f4();


void ov005_021f17ec_usa_ast(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  Copy2 local_0_2;
  s32 var_r4;
  unsigned int new_var;
  u32 temp_r4;
  if (arg3 == 0)
  {
    var_r4 = 0;
    if ((arg1 == 0) && (arg2 == 0))
    {
      var_r4 = 1;
    }
    if (arg1 != 0)
    {
      target_02201bec(arg0, 1, 1);
      new_var = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x7B8));
      *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x7BC))) - 0x70;
      *((s32 *) (&local_0_2.word[0])) = new_var;
      target_021fc004(arg0, 1, local_0_2);
      target_021fc71c(arg0, target_0200c3cc(&target_021a2760, 0x70020), 0);
      target_0220193c(arg0);
      *((Copy2 *) (((u8 *) arg0) + 0x28dcc)) = *((const Copy2 *) (((u8 *) (&target_02204fa0)) + 0x7b0));
      target_0220185c(arg0, 0xF, 1, 0);
      *((Copy2 *) (((u8 *) arg0) + 0x28dec)) = *((const Copy2 *) (((u8 *) (&target_02204fa0)) + 0x590));
      target_0220185c(arg0, 0x13, 1, 0);
      target_0220185c(arg0, 0xF, 1, 1);
      target_0220185c(arg0, 0x13, target_021f0880(arg0), 1);
      if (arg2 != 0)
      {
        target_021fa5b0(arg0, 1);
      }
      target_021fa784(arg0, 0xF);
    }
    target_021f46a4(arg0);
    if (var_r4 != 0)
    {
      target_02201e48(arg0, 0, 1, 0);
    }
    if (arg1 != 0)
    {
      target_0200ea20(arg0 + 0x1810C, target_021f0774(arg0));
      *((s16 *) (((u8 *) arg0) + 0x18120)) = 0xCB;
      *((s16 *) (((u8 *) arg0) + 0x18122)) = 0x8D;
      target_0200aa2c(arg0 + 0x181D4, 0x60);
      temp_r4 = target_021f08d0(arg0);
      target_021f031c(arg0, temp_r4, target_021f0910(arg0), 1);
    }
  }
}



