/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterEditorFeaturePromptState ov019_021efcd8_usa_call
#define SetMotionReverse target_0200ee2c
#define SetRomDirectory target_0200136c
#define AdvanceSequenceCounter target_02001c50
#define PlaySoundIfEnabled target_02005b84
#define LoadScreenSoundGroup target_0200604c
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define GetMessageString target_0200c3cc
#define JumpObjectMotionForward target_0200e4a4
#define SetControlVisibility target_0200ea20
#define DrawPromptTextLayer target_02038ca0
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define IsNewRuleLocked target_022063dc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetRomDirectory();
extern int AdvanceSequenceCounter();
extern int PlaySoundIfEnabled();
extern int LoadScreenSoundGroup();
extern int LoadScreenTilemap();
extern int FillTilemapSequence();
extern int GetMessageString();
extern int JumpObjectMotionForward();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int DrawPromptTextLayer();
extern int IsSaveFlag2ClearOrEditLocked();
extern int IsNewRuleLocked();

int  EnterEditorFeaturePromptState(int a1)
{
  int v2;
  int v3;
  int v4;
  int result;

  *(u32 *)(a1 + 177972) = 2;
  AdvanceSequenceCounter(a1 + 177968, 0);
  *(u8 *)(a1 + 88) &= ~0x80u;
  SetControlVisibility(a1 + 136824, 1);
  v2 = IsNewRuleLocked(a1);
  v3 = GetMessageString(0x21a2760u, v2 + 1310858);
  DrawPromptTextLayer(a1, a1 + 9512, v3);
  SetMotionReverse(a1 + 12056, 1);
  JumpObjectMotionForward(a1 + 12792);
  SetMotionReverse(a1 + 21256, 1);
  SetMotionReverse(a1 + 21624, 1);
  SetRomDirectory(0x220f170u);
  LoadScreenTilemap(0x21a0ad0u, 0x220f334u, 0, 0);
  FillTilemapSequence(0x21a0b0cu, 3, 4, 481, 32, 5);
  v4 = LoadScreenSoundGroup(0x20ca010u, 32);
  result = IsSaveFlag2ClearOrEditLocked(v4);
  if ( result != 0 )
    return PlaySoundIfEnabled(a1 + 10728, 0x16eu);
  return result;
}
