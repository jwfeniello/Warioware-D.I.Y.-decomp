/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetButtonAndUpdatePatternToggle ov018_021f4a18_usa_ast
#define SetControlVisibility target_0200ea20
#define UpdateAnimationTimer target_0200d814
#define gMusicSong target_021a2c1c
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
M2C_UNK UpdateAnimationTimer();
M2C_UNK SetControlVisibility();
extern M2C_UNK target_020bfc00;
extern s32 target_021a2bfc;
extern void *gMusicSong;
s32 IsSoundPatternInactive_021ed3c8();

void ResetButtonAndUpdatePatternToggle(void *arg0, void *arg1)
{
  void *temp_r0;
  *((Copy2 *) (((u8 *) arg1) + 0xa4)) = *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0));
  UpdateAnimationTimer(arg1 + 0x24);
  *((u8 *) (((u8 *) arg0) + 0x58)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x58))) & (~0x80));
  if ((*((s32 *) (((u8 *) arg0) + 0x1C5CC))) == 1)
  {
    return;
  }
  temp_r0 = arg0;
  temp_r0 = temp_r0 + 0xB844;
  if (IsSoundPatternInactive_021ed3c8(gMusicSong, target_021a2bfc) != 0)
  {
    SetControlVisibility(temp_r0, 1);
    SetControlVisibility(arg0 + 0xBD6C, 0);
    return;
  }
  SetControlVisibility(temp_r0, 0);
  SetControlVisibility(arg0 + 0xBD6C, 1);
}

