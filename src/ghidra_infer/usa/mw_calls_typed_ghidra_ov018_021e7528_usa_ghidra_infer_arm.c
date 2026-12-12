/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitMusicSetting10C ov018_021e7528_usa_ghidra_infer
#define gMusicEditTrack target_021a2c48
#define SetPromptTextImmediate target_02039814
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char uchar;
typedef int bool;
typedef unsigned int undefined4;
extern s32 SetPromptTextImmediate();
extern u8 * GetMessageString();
extern u8 gMessageBank[];
extern u8 gMusicEditPatternIndex[];
extern u8 gMusicEditTrack[];
extern u8 gMusicEditSong[];
extern void SetSoundEditorPanelFlags_021e6f48();
extern void ConfigureScoreTouchRegion();
extern void SetMusicSettingSpriteFrame10C();

void CommitMusicSetting10C(void *param_1)

{
  int iVar1;
  uchar *arg1;
  int iVar2;
  int iVar3;
  
  iVar1 = (*(s32 *)gMusicEditTrack);
  iVar3 = (*(s32 *)gMusicEditPatternIndex) * 0x114 + (*(s32 *)gMusicEditSong);
  iVar2 = iVar3 + (*(s32 *)gMusicEditTrack);
  *(char *)(iVar2 + 0x10c) = (char)*(undefined4 *)((int)param_1 + 0x2b76c);
  ConfigureScoreTouchRegion((int)param_1,iVar2,iVar1,iVar3);
  SetMusicSettingSpriteFrame10C(param_1,0);
  arg1 = GetMessageString(((u32)gMessageBank),0x130006);
  SetPromptTextImmediate((int)param_1,arg1);
  SetSoundEditorPanelFlags_021e6f48((int)param_1,0);
  return;
}

