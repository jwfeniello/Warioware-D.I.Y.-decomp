/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorToolbarTilesTop ov019_021f72fc_usa_call
#define LoadEditorRowTilesNext ov019_021f7370_usa_call
#define LoadEditorToolbarTilesBottom ov019_021f7734_usa_call
#define LoadEditorRowTilesOffset30 ov019_021f77a8_usa_call
#define ResetEditorPanelControlVisibility ov019_021fc9c0_usa_call
#define CloseEditorPopupWithSound ov019_02201864_usa_call
#define SetMotionReverse target_0200ee2c
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define GetSpriteTileNumber target_0200aa84
#define JumpObjectMotionForward target_0200e4a4
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define UpdateRegionPopupButtons target_021fc8a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int QueueCanvasToVramDmaCopy();
extern int PlaySoundEffect();
extern int GetSpriteTileNumber();
extern int JumpObjectMotionForward();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int UpdateRegionPopupButtons();

int  LoadEditorToolbarTilesTop(int a1)
{
  int v2;
  int v3;

  v2 = GetSpriteTileNumber(a1 + 62152);
  QueueCanvasToVramDmaCopy(a1 + 9552, 24, 0, v2 << 7, 640);
  v3 = GetSpriteTileNumber(a1 + 62152);
  return QueueCanvasToVramDmaCopy(a1 + 9552, 40, 0, v3 << 7, 640);
}

int  LoadEditorRowTilesNext(int a1)
{
  int v2;

  v2 = GetSpriteTileNumber(a1 + 62152);
  return QueueCanvasToVramDmaCopy(a1 + 9552, 40, 640 * (*(u32 *)(a1 + 178028) + 1), v2 << 7, 640);
}

int  LoadEditorToolbarTilesBottom(int a1)
{
  int v2;
  int v3;

  v2 = GetSpriteTileNumber(a1 + 62152);
  QueueCanvasToVramDmaCopy(a1 + 9552, 24, 18560, v2 << 7, 640);
  v3 = GetSpriteTileNumber(a1 + 62152);
  return QueueCanvasToVramDmaCopy(a1 + 9552, 40, 18560, v3 << 7, 640);
}

int  LoadEditorRowTilesOffset30(int a1)
{
  int v2;

  v2 = GetSpriteTileNumber(a1 + 62152);
  return QueueCanvasToVramDmaCopy(a1 + 9552, 40, 640 * (*(u32 *)(a1 + 178028) + 30), v2 << 7, 640);
}

int  ResetEditorPanelControlVisibility(int a1)
{
  JumpObjectMotionForward(a1 + 13160);
  JumpObjectMotionForward(a1 + 13528);
  JumpObjectMotionForward(a1 + 13896);
  SetMotionReverse(a1 + 11688, 0);
  SetMotionReverse(a1 + 12056, 1);
  SetMotionReverse(a1 + 14264, 1);
  SetMotionReverse(a1 + 14632, 0);
  SetMotionReverse(a1 + 15000, 1);
  SetMotionReverse(a1 + 15368, 0);
  SetMotionReverse(a1 + 15736, 0);
  SetMotionReverse(a1 + 16104, 0);
  SetMotionReverse(a1 + 17944, 0);
  SetMotionReverse(a1 + 18312, 0);
  SetMotionReverse(a1 + 18680, 0);
  SetMotionReverse(a1 + 19048, 0);
  SetMotionReverse(a1 + 16472, 0);
  SetMotionReverse(a1 + 16840, 0);
  SetMotionReverse(a1 + 17208, 0);
  return SetMotionReverse(a1 + 17576, 0);
}

int  CloseEditorPopupWithSound(int a1)
{
  *(u8 *)(a1 + 178220) = 0;
  UpdateRegionPopupButtons(a1);
  if ( *(u32 *)(a1 + 177968) != 22 )
    SetControlVisibility(a1 + 388384 + 280 * *(u32 *)(a1 + 178024), 0);
  return PlaySoundEffect(a1 + 10712, 6);
}
