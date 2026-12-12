/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneActorSprite ov024_021ed43c_usa_ast
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define SetAnimationIfChanged target_0200aa6c
#define GetSceneActorPositionIndex target_021ef6ec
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


M2C_UNK ApplySpriteIfEnabled();
M2C_UNK PlaySoundEffect();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetAnimationIfChanged();
M2C_UNK SetControlVisibility();
s16 GetSceneActorPositionIndex();

void UpdateSceneActorSprite(void *arg0)
{
  struct ObjectArray_arg0_44188_170_2
  {
    u8 before[278920];
    u8 items[2][368];
  };
  s32 temp_r3;
  s32 var_r8;
  ApplySpriteIfEnabled(arg0 + 0x411C8, 0x200);
  SetAnimationIfChanged(arg0 + 0x43280, GetSceneActorPositionIndex(arg0, *((s32 *) (((u8 *) arg0) + 0x411F4)), 0));
  SetSpriteAnimationIndex(arg0 + 0x44250, 0xA);
  SetSpriteAnimationIndex(arg0 + 0x443C0, 0xA);
  var_r8 = 0;
  do
  {
    SetControlVisibility((void *) ((s32) ((struct ObjectArray_arg0_44188_170_2 *) arg0)->items[var_r8]), 0);
    var_r8 += 1;
  }
  while (var_r8 < 2);
  *((s16 *) (((u8 *) arg0) + 0x4419C)) = 0x80;
  *((s16 *) (((u8 *) arg0) + 0x4419E)) = 0x32;
  *((s16 *) (((u8 *) arg0) + 0x4430C)) = 0x80;
  *((s16 *) (((u8 *) arg0) + 0x4430E)) = 0x132;
  SetSpriteAnimationIndex(arg0 + 0x44530, 0xC);
  *((s16 *) (((u8 *) arg0) + 0x4447C)) = 0x180;
  *((s16 *) (((u8 *) arg0) + 0x4447E)) = 0x60;
  SetControlVisibility(arg0 + 0x44468, 0);
  temp_r3 = (*((s32 *) (((u8 *) arg0) + 0x4474C)) = *((s32 *) (((u8 *) arg0) + 0x44748)));
  *((s32 *) (((u8 *) arg0) + 0x44750)) = (s32) (temp_r3 + 0x2AA000);
  PlaySoundEffect(arg0 + 0x462FC, 0x248);
}



