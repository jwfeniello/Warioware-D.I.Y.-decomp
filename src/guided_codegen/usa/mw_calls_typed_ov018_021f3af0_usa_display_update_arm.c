/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementBarControls_021f3af0 ov018_021f3af0_usa_display_update
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define IsSoundOptionFlag4Clear target_021f79c0
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define IsArrangementBarEditable target_021f7a8c
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char byte;
typedef int bool;

extern s32 IsSoundPatternInactive_021ed3c8();
extern s32 IsSoundOptionFlag4Clear(int);
extern s32 IsArrangementBarEditable();
extern u8 target_021a2bfc[];
extern u8 gMusicSong[];
extern u8 target_021a2c24[];
extern void SetControlVisibility();
extern void SetEntryAnimation();

/* Refreshes the arrangement bar controls of the sound editor (passed as an
 * int address). When target_021a2c24 is 1: control +0xb844 is shown only if
 * pattern target_021a2bfc is inactive, +0xb6d4 and +0xbbfc get animation 2
 * and the other bar controls are hidden. Otherwise +0xb6d4 gets animation 2
 * when IsSoundOptionFlag4Clear returns 0, and if bar target_021a2bfc is not
 * editable the bar controls are hidden (+0xbbfc animation 2), else +0xbbfc
 * gets animation 0. */
void RefreshArrangementBarControls_021f3af0(int editor)

{
  bool inactive;
  int result; /* a call result, or an animation index */
  
  if ((*(s32 *)target_021a2c24) == 1) {
    inactive = IsSoundPatternInactive_021ed3c8((*(s32 *)gMusicSong),(*(s32 *)target_021a2bfc));
    if (inactive) {
      SetControlVisibility(editor + 0xb844,1);
    }
    else {
      SetControlVisibility(editor + 0xb844,0);
    }
    /* Bit 0x80 of byte 0x20 of control +0xb114; probably hides it. */
    *(byte *)(editor + 0xb134) = *(byte *)(editor + 0xb134) | 0x80;
    SetEntryAnimation((void *)(editor + 0xb6d4),0,2);
    SetControlVisibility(editor + 0xb91c,0);
    SetControlVisibility(editor + 0xba8c,0);
    if((*(s32 *)target_021a2c24)!=1)result=0;else result=2;
    SetEntryAnimation((void *)(editor + 0xbbfc),0,result);
    SetControlVisibility(editor + 0xbe44,0);
    SetControlVisibility(editor + 0xbfb4,0);
    return;
  }
  result = IsSoundOptionFlag4Clear(editor);
  if (result == 0) {
    SetEntryAnimation((void *)(editor + 0xb6d4),0,2);
  }
  result = IsArrangementBarEditable(editor,(*(s32 *)target_021a2bfc));
  if (result == 0) {
    SetControlVisibility(editor + 0xb91c,0);
    SetControlVisibility(editor + 0xba8c,0);
    SetEntryAnimation((void *)(editor + 0xbbfc),0,2);
    SetControlVisibility(editor + 0xbe44,0);
    SetControlVisibility(editor + 0xbfb4,0);
    return;
  }
  SetEntryAnimation((void *)(editor + 0xbbfc),0,0);
  return;
}
