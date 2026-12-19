/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPreviewScene ov013_021df040_usa_call
#define SetPanelModeAndRefresh ov013_021e00a0_usa_call
#define LoadPreviewScenePage ov013_021e0b98_usa_call
#define LoadPreviewScreenResources ov013_021e0cf0_usa_call
#define HideBgLayers_021e1984 ov013_021e1984_usa_call
#define ComputeTimedDuration ov013_021e1f3c_usa_call
#define SetControlVisibility target_0200ea20
#define SetRomDirectory target_0200136c
#define PlaySoundEffect target_02005ba4
#define LoadTileResourceAt target_02008fac
#define LoadScreenTilemap target_02009380
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define _s32_div_f target_020b3f68
#define ApplyRecordEditLock target_021e1684
#define InitPreviewSceneDisplay target_021df0e0
#define SelectPreviewPageAndAnimate target_021e00c4
#define SelectPreviewScenePage target_021e0110
#define GetSpeedScaledValue target_021e2088
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetRomDirectory();
extern int PlaySoundEffect();
extern int LoadTileResourceAt();
extern int LoadScreenTilemap();
extern int SetControlVisibility();
extern int NNS_SndPlayerStopSeqByPlayerNo();
extern int _s32_div_f();
extern int InitPreviewSceneDisplay();
extern int SelectPreviewPageAndAnimate();
extern int SelectPreviewScenePage();
extern int ApplyRecordEditLock();
extern int GetSpeedScaledValue();

int  InitPreviewScene(int a1)
{
  InitPreviewSceneDisplay();
  return SelectPreviewScenePage(a1);
}

int  SetPanelModeAndRefresh(int a1)
{
  PlaySoundEffect(a1 + 9592, 13);
  return SelectPreviewPageAndAnimate(a1);
}

int  LoadPreviewScenePage(int a1)
{
  SetControlVisibility(a1 + 53208, 0);
  SetRomDirectory(0x21e4224u);
  LoadScreenTilemap(0x21a0ad0u, 0x21e4260u, 0, 0);
  LoadTileResourceAt(0x21a0ad0u, 0, a1 + 9512 + 20 * *(u32 *)(a1 + 99876));
  SetControlVisibility(a1 + 9608, 1);
  SetControlVisibility(a1 + 10584, 1);
  SetControlVisibility(a1 + 22424, 1);
  SetControlVisibility(a1 + 23376, 0);
  SetControlVisibility(a1 + 23960, 0);
  SetControlVisibility(a1 + 24912, 1);
  ApplyRecordEditLock(a1);
  return PlaySoundEffect(a1 + 9592, 8);
}

int  LoadPreviewScreenResources(int a1)
{
  SetControlVisibility(a1 + 53208, 0);
  SetRomDirectory(0x21e4224u);
  LoadScreenTilemap(0x21a0ad0u, 0x21e4260u, 0, 0);
  LoadTileResourceAt(0x21a0ad0u, 0, a1 + 9512 + 20 * *(u32 *)(a1 + 99876));
  SetControlVisibility(a1 + 9608, 1);
  SetControlVisibility(a1 + 10584, 1);
  SetControlVisibility(a1 + 22424, 1);
  SetControlVisibility(a1 + 23376, 0);
  SetControlVisibility(a1 + 23960, 0);
  SetControlVisibility(a1 + 24912, 1);
  return ApplyRecordEditLock(a1);
}

int HideBgLayers_021e1984()
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, 0);
  return NNS_SndPlayerStopSeqByPlayerNo(15, 0);
}

int  ComputeTimedDuration(int a1)
{
  int v2;
  int v3;

  v2 = GetSpeedScaledValue();
  v3 = _s32_div_f(*(u32 *)(a1 + 99904), v2);
  return _s32_div_f(v3, 60);
}
