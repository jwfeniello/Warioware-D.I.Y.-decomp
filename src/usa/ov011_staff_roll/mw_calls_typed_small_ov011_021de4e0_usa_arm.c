/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStaffCaption ov011_021de4e0_usa_call
#define InitStaffRoll ov011_021dec8c_usa_call
#define SetSpritePosition_021e0318 ov011_021e0318_usa_call
#define PokeHangingFigure ov011_021e03b4_usa_call
#define GetStaffCreatureAnimation ov011_021e1788_usa_body
#define LowerHangingFigure ov011_021e26e8_usa_call
#define RaiseHangingFigure ov011_021e2aa8_usa_call
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define ConstructDisplayContainer target_0200fe84
#define StartSceneBase target_0203566c
#define SndPlayerSetTrackPan target_0208c3d0
#define SetupStaffRoll target_021df8cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundEffect();
extern int SetSpriteAnimationIndex();
extern int SetControlVisibility();
extern int ConstructDisplayContainer();
extern int StartSceneBase();
extern int SndPlayerSetTrackPan();
extern int SetupStaffRoll();

u32 * ConstructStaffCaption(u32 *a1)
{
  ConstructDisplayContainer();
  *a1 = 0x20c07b4u;
  a1[54] = 0;
  return a1;
}

int  InitStaffRoll(int a1)
{
  StartSceneBase();
  return SetupStaffRoll(a1);
}

void SetSpritePosition_021e0318(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

int  PokeHangingFigure(int a1)
{
  int v2;

  SetControlVisibility(a1 + 77316, 0);
  SetControlVisibility(a1 + 77684, 0);
  SetControlVisibility(a1 + 78052, 1);
  SetControlVisibility(a1 + 78420, 1);
  if ( *(u32 *)(a1 + 86200) != 0 )
  {
    PlaySoundEffect(a1 + 86208, 316);
    v2 = *(short *)(a1 + 78072) - 128;
    if ( v2 < -128 )
      v2 = -128;
    if ( v2 > 127 )
      v2 = 127;
    SndPlayerSetTrackPan(a1 + 86208, 0xffffu, v2);
  }
  --*(u32 *)(a1 + 86200);
  return a1 + 86016;
}

int  GetStaffCreatureAnimation(int a1, int a2)
{
  if ( a2 == 5 )
    return 45;
  if ( a2 == 6 )
    return 46;
  return (short)(a2 + 40);
}

int  LowerHangingFigure(int a1)
{
  SetSpriteAnimationIndex(a1 + 76412, 26);
  SetSpriteAnimationIndex(a1 + 77148, 26);
  SetSpriteAnimationIndex(a1 + 76780, 25);
  SetSpriteAnimationIndex(a1 + 77516, 23);
  *(u16 *)(a1 + 0x12e18u) = 25;
  SetControlVisibility(a1 + 77316, 1);
  SetSpriteAnimationIndex(a1 + 77884, 23);
  *(u16 *)(a1 + 0x12f88u) = 25;
  SetControlVisibility(a1 + 77684, 1);
  SetSpriteAnimationIndex(a1 + 78252, 24);
  *(u16 *)(a1 + 78072) = 25;
  SetControlVisibility(a1 + 78052, 0);
  SetSpriteAnimationIndex(a1 + 78620, 24);
  *(u16 *)(a1 + 0x13268u) = 25;
  SetControlVisibility(a1 + 78420, 0);
  *(u8 *)(a1 + 86188) = 1;
  *(u8 *)(a1 + 86189) = 0;
  *(u32 *)(a1 + 86192) = 0;
  *(u32 *)(a1 + 86196) = 0;
  *(u32 *)(a1 + 86200) = 3;
  return a1 + 86016;
}

int  RaiseHangingFigure(int a1)
{
  int result;

  result = *(u32 *)(a1 + 86200);
  if ( result > 0 )
  {
    SetSpriteAnimationIndex(a1 + 76412, 21);
    SetSpriteAnimationIndex(a1 + 77148, 21);
    SetSpriteAnimationIndex(a1 + 76780, 22);
    SetControlVisibility(a1 + 77316, 0);
    SetControlVisibility(a1 + 77684, 0);
    SetControlVisibility(a1 + 78052, 0);
    SetControlVisibility(a1 + 78420, 0);
    *(u8 *)(a1 + 86188) = 0;
    *(u8 *)(a1 + 86189) = 0;
    *(u32 *)(a1 + 86192) = 0;
    *(u32 *)(a1 + 86196) = 0;
    *(u32 *)(a1 + 86200) = 3;
    return a1 + 86016;
  }
  return result;
}
