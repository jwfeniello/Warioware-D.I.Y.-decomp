/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSceneGridEntry ov010_021df4a0_usa_SelectSceneGridEntry
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define gSaveManagerHigh target_021cad24
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UpdateAnimationTimer target_0200d814
#define IsSceneEntryTypeSelectable target_021dffe4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_021e1920[];
extern u8 target_021a5955[], gSaveManagerHigh[];
void PlaySoundEffect(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int),
    SetControlVisibility(u8 *, int), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, unsigned short, short, short, short, int);
int IsSceneEntryTypeSelectable(u8 *, int);
}

extern "C" void SelectSceneGridEntry(u8 *s, u8 *w) {
  int index = w[188];
  if (index == (*(int *)(s + 0x27314)))
    return;
  (*(int *)(s + 0x27314)) = index;
  PlaySoundEffect(s + 0x120, 14);
  MoveWidgetToAbsolutePositionAlt(s + 0x1129c, *(short *)(w + 20), *(short *)(w + 22), 8, 4);
  SetControlVisibility(s + 0x5b34, 0);
  SetControlVisibility(s + 0x5ca4, 0);
  SetControlVisibility(s + 0x5e14, 0);
  SetControlVisibility(s + 0x5f84, 0);
  SetControlVisibility(s + 0x60f4, 0);
  SetControlVisibility(s + 0x6264, 0);
  SetControlVisibility(s + 0x63d4, 0);
  UpdateAnimationTimer(s + 0x59e8);
  StartWidgetMotionDefault(s + 0x59e8, 0, 37, 0, 0, 0);
  StartWidgetMotionDefault(s + 0x59e8, 14, -1, 0, 0, 0);
  s[0x59f0] &= ~2;
  CB cb = target_021e1920[20];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x5a78) = cb;
  if (IsSceneEntryTypeSelectable(s, (*(int *)(s + 0x27314)))) {
    u8 *states = (u8 *)target_021a5955;
    if (((u8 *)states)[(*(int *)(s + 0x27314))] == 1)
      ((u8 *)states)[(*(int *)(s + 0x27314))] = 2;
    if (((u8 *)states)[(*(int *)(s + 0x27314))] == 3)
      ((u8 *)states)[(*(int *)(s + 0x27314))] = 4;
    if (((u8 *)states)[(*(int *)(s + 0x27314))] == 5)
      ((u8 *)states)[(*(int *)(s + 0x27314))] = 6;
    gSaveManagerHigh[0xb08] = 1;
  }
}
