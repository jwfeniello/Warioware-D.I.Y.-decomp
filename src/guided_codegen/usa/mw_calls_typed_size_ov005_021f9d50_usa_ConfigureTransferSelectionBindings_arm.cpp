/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureTransferSelectionBindings ov005_021f9d50_usa_ConfigureTransferSelectionBindings
#define SetTransferSlotEnabled target_0220185c
#define IsTransferReceiveModeActive target_021ea9f4
#define SetControlVisibility target_0200ea20
#define SetTransferPromptEnabled target_02201bec
#define DisableAllTransferSlots target_0220193c
#define SetTransferSelectionAnimation target_021fce78
#define ConfigureTransferSceneLayers target_021fa5b0
#define SetTransferSelectionPreview target_02201e48
#define SetTransferSelectionControlVisibility target_02201cac
/* NAMES END */
typedef unsigned char u8;
struct Scene;
typedef void (Scene::*Binding)();
extern "C" {
extern Binding target_02204fa0[];
extern int target_021a2b80;
int IsTransferReceiveModeActive(u8 *);
void SetTransferPromptEnabled(u8 *, int, int), DisableAllTransferSlots(u8 *),
    SetTransferSlotEnabled(u8 *, int, int, int), SetTransferSelectionAnimation(u8 *, int, int, int),
    target_021fcbf4(u8 *, int, int, int, int), SetControlVisibility(u8 *, int),
    ConfigureTransferSceneLayers(u8 *, int), SetTransferSelectionPreview(u8 *, int, int, int),
    SetTransferSelectionControlVisibility(u8 *, int, int);
}

extern "C" void ConfigureTransferSelectionBindings(
    u8 *s, u8 picking, u8 show, u8 keep, u8 deferred, Binding action0,
    Binding action1, Binding action2, Binding action3, Binding action4) {
  *(Binding *)(s + 0x2560) = action0;
  *(Binding *)(s + 0x2568) = action1;
  *(Binding *)(s + 0x2570) = action2;
  *(Binding *)(s + 0x2578) = action3;
  *(Binding *)(s + 0x2580) = action4;
  if (!deferred) {
    int clear = 0;
    if (!show && !keep)
      clear = 1;
    if (show) {
      SetTransferPromptEnabled(s, 1, s[0x25f6]);
      DisableAllTransferSlots(s);
      if (picking) {
        int index = IsTransferReceiveModeActive(s) ? 15 : 1;
        ((Binding *)(s + 0x28d54))[index] = target_02204fa0[111];
        SetTransferSlotEnabled(s, index, 1, 1);
      }
      int index = IsTransferReceiveModeActive(s) ? 18 : 2;
      Binding action;
      if (!picking)
        action = target_02204fa0[297];
      else
        action = *(Binding *)(s + 0x2580);
      ((Binding *)(s + 0x28d54))[index] = action;
      SetTransferSlotEnabled(s, index, 1, 1);
      int category = target_021a2b80;
      *(int *)(s + 0x25c8) = category;
      SetTransferSelectionAnimation(s, category, 0, 1);
      target_021fcbf4(s, !picking, 1, *(int *)(s + 0x25c8), -1);
      if (picking && *(int *)(s + 0x22b84) < 0) {
        SetTransferSlotEnabled(s, 18, 0, 1);
        SetTransferSlotEnabled(s, 2, 0, 1);
      }
      SetControlVisibility(s + 0x6bec, 0);
      ConfigureTransferSceneLayers(s, 1);
    }
    if (clear) {
      SetControlVisibility(s + 0x191f4, 0);
      SetTransferSelectionPreview(s, 0, 0, 0);
      SetTransferSelectionControlVisibility(s, 0, 1);
    }
  }
}
