/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnPlay ov026_021e99b4_usa_call
#define TvStage_OnResult ov026_021e9af8_usa_call
#define SetSpritePosition_021eb9c4 ov026_021eb9c4_usa_call
#define SetTvSpriteTempo ov026_021ec7dc_usa_call
#define TvStage_OnResume ov026_021ec848_usa_call
#define TvStage_OnPause ov026_021ec84c_usa_call
#define DoNothing_021ec850 ov026_021ec850_usa_call
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int QueueCanvasToVram();
extern int FillTilemapRange();
extern int _s32_div_f();

int  TvStage_OnPlay(int a1)
{
  QueueCanvasToVram(a1 + 271116, 22, 0);
  QueueCanvasToVram(a1 + 271116, 38, 0);
  FillTilemapRange(0x21a0af8u, 0);
  return FillTilemapRange(0x21a0b48u, 0);
}

void TvStage_OnResult(void)
{
}

void SetSpritePosition_021eb9c4(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

int  SetTvSpriteTempo(int a1, int a2)
{
  int result;

  result = _s32_div_f(*(u32 *)0x20c0b70u << 12, 120);
  *(u32 *)(a2 + 52) = result;
  return result;
}

void TvStage_OnResume(void)
{
}

void TvStage_OnPause(void)
{
}

void DoNothing_021ec850(void)
{
}
