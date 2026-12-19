/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicCursorPosition ov018_021eaf00_usa_body
#define MuteSoundChannels ov018_021ebda8_usa_call
#define RefreshInstrumentEditorTabs ov018_021ebdfc_usa_call
#define DeleteSoundEditorWidgetGroup ov018_021ec3a4_usa_call
#define CloseSoundPanelElement ov018_021ed948_usa_call
#define ResetPromptAndFlags ov018_021ed978_usa_call
#define ClearFlagBit7_021efbf0 ov018_021efbf0_usa_body
#define CopySoundEditorTilemap ov018_021f320c_usa_call
#define DrawEditorPanelTilemap ov018_021f3274_usa_call
#define ApplyArrangementSelectionAndPlay ov018_021f332c_usa_call
#define ClearFlagBit7_021f339c ov018_021f339c_usa_call
#define ClearFlagBit7_021f3424 ov018_021f3424_usa_call
#define HideBgLayers_021f43fc ov018_021f43fc_usa_call
#define SetBgLayersVisibility_021f4430 ov018_021f4430_usa_call
#define SetArrangementStripSpritePosition ov018_021f4464_usa_call
#define RestoreSoundEditorSnapshot ov018_021f4778_usa_call
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define DestroyArray target_020b6020
#define DestructImageBuffer target_01ff81fc
#define CopyTilemapRectangle target_0200906c
#define DestructDisplayContainer target_02012908
#define SetSoundEditorPanelVisibilityWide_021f7428 target_021f7428
#define OperatorDelete_02002878 target_02002878
#define DestroySoundHandle target_02005b70
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearMotion target_0200d814
#define SetMotionOffset target_0200e560
#define DestructDisplayContainerBase target_02011b80
#define SetWidgetTextFromTable target_02037c78
#define SlideHelpTextIn target_02039834
#define SlideHelpTextOut target_0203984c
#define ReturnMessageBar target_02039864
#define MemCopyAsm target_020956d8
#define SetSpritePosition_021dee60 target_021dee60
#define HandleNoteEditorStopButton target_021e5240
#define ToggleSoundEditorMode target_021e5934
#define SetSongTrackInstrument target_021f4d20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DestructImageBuffer();
extern int OperatorDelete_02002878();
extern int DestroySoundHandle();
extern int CopyTilemapRectangle();
extern int SetSpriteAnimationIndex();
extern int ClearMotion();
extern int SetMotionOffset();
extern int DestructDisplayContainerBase();
extern int DestructDisplayContainer();
extern int SetWidgetTextFromTable();
extern int SlideHelpTextIn();
extern int SlideHelpTextOut();
extern int ReturnMessageBar();
extern int NNS_SndPlayerStopSeqByPlayerNo();
extern int MemCopyAsm();
extern int DestroyArray();
extern int SetSpritePosition_021dee60();
extern int HandleNoteEditorStopButton();
extern int ToggleSoundEditorMode();
extern int SetSongTrackInstrument();
extern int SetSoundEditorPanelVisibilityWide_021f7428();

u32 SetMusicCursorPosition(u32 arg0)
{
    u32 v0 = *(volatile u32 *)((arg0 + 0x2b000u) + 0x74cu);
    *(volatile u16 *)((arg0 + 0xaa00u) + 8u) = ((v0 * 6u) + 0x50u);
    u32 v2 = *(volatile u32 *)0x21a2c48u;
    *(volatile u16 *)((arg0 + 0xaa00u) + 0xau) = ((v2 * 0x18u) + 0x3au);
    return ((v2 * 0x18u) + 0x3au);
}

int  MuteSoundChannels(int a1)
{
  int v1;

  v1 = 0;
  *(u8 *)(a1 + 177962) = 1;
  do
  {
    NNS_SndPlayerStopSeqByPlayerNo(v1 + 11, 0);
    ++v1;
  }
  while ( v1 < 4 );
  return NNS_SndPlayerStopSeqByPlayerNo(15, 0);
}

int  RefreshInstrumentEditorTabs(int a1)
{
  int result;

  if ( (unsigned int)(*(u32 *)(a1 + 177984) - 1) <= 1 )
    HandleNoteEditorStopButton(a1, a1 + 17620);
  result = *(unsigned char *)0x20c0b57u;
  if ( *(u8 *)0x20c0b57u == 0 )
    return ToggleSoundEditorMode(a1, a1 + 18356);
  return result;
}

int  DeleteSoundEditorWidgetGroup(int a1)
{
  DestroySoundHandle(a1 + 33376);
  DestroyArray(a1 + 33344, 4, 8, 0x2005b70u);
  DestroyArray(a1 + 16048, 47, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 15832);
  DestroyArray(a1 + 1112, 40, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 896);
  DestroyArray(a1 + 336, 14, 40, 0x1ff81fcu);
  DestructImageBuffer(a1 + 296);
  DestructImageBuffer(a1 + 256);
  DestructImageBuffer(a1 + 216);
  DestructDisplayContainerBase(a1);
  OperatorDelete_02002878(a1);
  return a1;
}

int  CloseSoundPanelElement(int a1)
{
  ReturnMessageBar();
  SlideHelpTextOut(a1);
  *(u8 *)(a1 + 9190) = 0;
  *(u8 *)(a1 + 140377) = 1;
  return a1 + 139264;
}

int  ResetPromptAndFlags(int a1)
{
  SlideHelpTextIn();
  *(u8 *)(a1 + 9190) = 1;
  *(u8 *)(a1 + 140377) = 0;
  return a1 + 139264;
}

int  ClearFlagBit7_021efbf0(int a1)
{
  int result;

  result = a1 + 40960;
  *(u8 *)(result + 2132) &= ~0x80u;
  return result;
}

int  CopySoundEditorTilemap(int a1)
{
  CopyTilemapRectangle(0x21a0ae4u, 2, 1, 28, 19, a1 + 9532, 0, 0);
  return SetSoundEditorPanelVisibilityWide_021f7428(a1, 0);
}

int  DrawEditorPanelTilemap(int a1)
{
  int v2;

  if ( *(u32 *)(a1 + 133612) == 4 )
    v2 = a1 + 9572;
  else
    v2 = a1 + 9552;
  CopyTilemapRectangle(0x21a0ae4u, 2, 1, 28, 19, v2, 0, 0);
  return SetSoundEditorPanelVisibilityWide_021f7428(a1, 0);
}

int  ApplyArrangementSelectionAndPlay(int a1, int a2)
{
  int v3;

  v3 = *(unsigned char *)(a1 + 43036);
  SetSongTrackInstrument(a1, (unsigned char)*(u32 *)(a1 + 133612), v3);
  if ( *(u32 *)(a1 + 133612) == 4 )
    v3 += 48;
  return SetWidgetTextFromTable(a1, a2, v3);
}

int  ClearFlagBit7_021f339c(int a1)
{
  int result;

  result = a1 + 40960;
  *(u8 *)(result + 2132) &= ~0x80u;
  return result;
}

int  ClearFlagBit7_021f3424(int a1)
{
  int result;

  result = a1 + 40960;
  *(u8 *)(result + 2132) &= ~0x80u;
  return result;
}

int HideBgLayers_021f43fc()
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, 0);
  return NNS_SndPlayerStopSeqByPlayerNo(15, 0);
}

int  SetBgLayersVisibility_021f4430(int a1, int a2)
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, a2);
  return NNS_SndPlayerStopSeqByPlayerNo(15, a2);
}

int  SetArrangementStripSpritePosition(int a1, int a2, short a3, short a4)
{
  int v4;

  v4 = a1 + 58988 + 368 * (a2 + 25);
  ClearMotion(v4 + 36);
  SetSpritePosition_021dee60(v4, a3, a4);
  return SetMotionOffset(v4, 0, 0);
}

int  RestoreSoundEditorSnapshot(int a1)
{
  if ( *(u8 *)(a1 + 133608) != 0 )
    SetSpriteAnimationIndex(a1 + 52132, 404);
  MemCopyAsm(*(u32 *)0x21a2c1cu, a1 + 125416, 0x19e7u);
  *(u8 *)(a1 + 133608) = 0;
  *(u8 *)(a1 + 133609) = 1;
  return a1 + 0x20000;
}
