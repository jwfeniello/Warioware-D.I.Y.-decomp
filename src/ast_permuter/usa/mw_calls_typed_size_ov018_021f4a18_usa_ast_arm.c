/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetButtonAndUpdatePatternToggle ov018_021f4a18_usa_ast
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define UpdateAnimationTimer target_0200d814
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

/* Resets a button (copies an 8-byte default from target_020bfc00 to its
 * field 0xA4 and restarts its animation timer), clears flag 0x80 of editor
 * byte 0x58 and, unless the editor field at 0x1C5CC is 1, shows one of the
 * two controls at 0xB844 / 0xBD6C depending on whether the selected
 * arrangement slot (target_021a2bfc) of gMusicSong holds an inactive pattern. */
void ResetButtonAndUpdatePatternToggle(u8 *editor, u8 *button)
{
  u8 *control;
  *(Copy2 *)(button + 0xA4) = *(const Copy2 *)&target_020bfc00;
  UpdateAnimationTimer(button + 0x24);
  editor[0x58] &= ~0x80;
  if (*(s32 *)(editor + 0x1C5CC) == 1)
  {
    return;
  }
  /* Two-step assignment needed to match the retail register use. */
  control = editor;
  control = control + 0xB844;
  if (IsSoundPatternInactive_021ed3c8(gMusicSong, target_021a2bfc) != 0)
  {
    SetControlVisibility(control, 1);
    SetControlVisibility(editor + 0xBD6C, 0);
    return;
  }
  SetControlVisibility(control, 0);
  SetControlVisibility(editor + 0xBD6C, 1);
}
