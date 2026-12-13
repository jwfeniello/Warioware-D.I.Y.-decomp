/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneLayerAnimationState ov023_021eab18_usa_cache_types
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define SetAnimationIfChanged target_0200aa6c
#define SetTrackTempoAndPitch target_021e42ec
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern s32 target_021ee0c8;
extern s32 target_021ee678;
void PlaySoundEffect(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetAnimationIfChanged(void *, s32);
void SetControlVisibility(void *, s32);
void SetTrackTempoAndPitch(void *, void *);
void ApplySceneLayerStep_021ed69c(void *, s32, M2C_UNK *, s32);
void ApplySceneLayerStep_021ed7c4(void *, s32, M2C_UNK *, s32);

void UpdateSceneLayerAnimationState(void *arg0, s32 arg1)
{
  s32 temp_r1;
  s32 temp_r4;
  u32 temp_r0;
  temp_r4 = arg1 >> 0xC;
  ApplySceneLayerStep_021ed7c4(arg0, temp_r4, &target_021ee0c8, 5);
  ApplySceneLayerStep_021ed69c(arg0, temp_r4, &target_021ee678, 0xC);
  temp_r1 = *((s32 *) (((u8 *) arg0) + 0x45014));
  if (temp_r1 != 0)
  {
    temp_r0 = (*((s32 *) (((u8 *) arg0) + 0x4500C))) - 0x2B;
    switch (temp_r0)
    {
      case 0:
        if (temp_r1 == 1)
      {
        SetSpriteAnimationIndex(arg0 + 0x44DEC, 0xF);
      }
      else
      {
        SetSpriteAnimationIndex(arg0 + 0x44DEC, 0x12);
      }
        SetControlVisibility(arg0 + 0x44D24, 1);
        break;

      case 1:

      case 2:

      case 3:

      case 4:

      case 5:
        if (temp_r1 == 1)
      {
        SetSpriteAnimationIndex(arg0 + 0x44DEC, 0x10);
      }
      else
      {
        SetSpriteAnimationIndex(arg0 + 0x44DEC, 0x13);
      }
        SetControlVisibility(arg0 + 0x44D24, 1);
        break;

      case 6:
        if (temp_r1 == 1)
      {
        SetSpriteAnimationIndex(arg0 + 0x44DEC, 0x11);
      }
      else
      {
        SetSpriteAnimationIndex(arg0 + 0x44DEC, 0x14);
      }
        SetControlVisibility(arg0 + 0x44D24, 1);
        break;

      default:
        SetControlVisibility(arg0 + 0x44D24, 0);
        break;

    }

  }
  if (temp_r4 <= 0x15)
  {
    return;
  }
  *((s16 *) (((u8 *) arg0) + 0x44EA8)) = 0xD1;
  *((s16 *) (((u8 *) arg0) + 0x44EAA)) = 0x70;
  SetAnimationIfChanged(arg0 + 0x44F5C, 0xD);
  if ((*((u8 *) (arg0 + 0x46068))) != 0)
  {
    return;
  }
  PlaySoundEffect(arg0 + 0x46060, 0x124);
  SetTrackTempoAndPitch(arg0, arg0 + 0x46060);
  *((u8 *) (((u8 *) arg0) + 0x46068)) = 1U;
}
