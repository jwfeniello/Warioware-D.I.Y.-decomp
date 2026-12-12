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
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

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

