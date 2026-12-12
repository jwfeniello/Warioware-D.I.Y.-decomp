/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementBarControls_021f3af0 ov018_021f3af0_usa_display_update
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define IsSoundOptionFlag4Clear target_021f79c0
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

void RefreshArrangementBarControls_021f3af0(int param_1)

{
  bool bVar1;
  int iVar2;
  
  if ((*(s32 *)target_021a2c24) == 1) {
    bVar1 = IsSoundPatternInactive_021ed3c8((*(s32 *)gMusicSong),(*(s32 *)target_021a2bfc));
    if (bVar1) {
      SetControlVisibility(param_1 + 0xb844,1);
    }
    else {
      SetControlVisibility(param_1 + 0xb844,0);
    }
    *(byte *)(param_1 + 0xb134) = *(byte *)(param_1 + 0xb134) | 0x80;
    SetEntryAnimation((void *)(param_1 + 0xb6d4),0,2);
    SetControlVisibility(param_1 + 0xb91c,0);
    SetControlVisibility(param_1 + 0xba8c,0);
    if((*(s32 *)target_021a2c24)!=1)iVar2=0;else iVar2=2;
    SetEntryAnimation((void *)(param_1 + 0xbbfc),0,iVar2);
    SetControlVisibility(param_1 + 0xbe44,0);
    SetControlVisibility(param_1 + 0xbfb4,0);
    return;
  }
  iVar2 = IsSoundOptionFlag4Clear(param_1);
  if (iVar2 == 0) {
    SetEntryAnimation((void *)(param_1 + 0xb6d4),0,2);
  }
  iVar2 = IsArrangementBarEditable(param_1,(*(s32 *)target_021a2bfc));
  if (iVar2 == 0) {
    SetControlVisibility(param_1 + 0xb91c,0);
    SetControlVisibility(param_1 + 0xba8c,0);
    SetEntryAnimation((void *)(param_1 + 0xbbfc),0,2);
    SetControlVisibility(param_1 + 0xbe44,0);
    SetControlVisibility(param_1 + 0xbfb4,0);
    return;
  }
  SetEntryAnimation((void *)(param_1 + 0xbbfc),0,0);
  return;
}
