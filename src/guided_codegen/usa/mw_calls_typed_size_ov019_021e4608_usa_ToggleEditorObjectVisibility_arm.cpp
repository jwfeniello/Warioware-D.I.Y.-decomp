/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorObjectVisibility ov019_021e4608_usa_ToggleEditorObjectVisibility
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define ResetEditorIdleTimer target_02039d3c
#define IsObjectRuleSlotUsed target_02030a34
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 low : 3, focus : 1, rest : 4;
};
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern u8 target_021cad24[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    AnimatePromptTextFromTable(u8 *, u8 *, int, int), SetControlVisibility(u8 *, int),
    ResetEditorIdleTimer(u8 *);
int IsObjectRuleSlotUsed(u8 *, int, int);
}

extern "C" void ToggleEditorObjectVisibility(u8 *s,
                                                                u8 *button) {
  s[0x2b74c] = !s[0x2b74c];
  ActivateButtonAndPlaySound(s, button, !s[0x2b74c], 1, 0);
  AnimatePromptTextFromTable(s, button, s[0x2b74c], 0);
  for (int i = 0; i < 15; ++i) {
    bool visible =
        s[0x2b74c] && IsObjectRuleSlotUsed(*(u8 **)(target_021cad24 + 0xb2c), i, 0);
    SetControlVisibility(((u8 *)((Widget *)(s + 0x9468))[i].bytes), visible);
    SetControlVisibility(
        ((Widget *)(s + 0x7ed8))[i].bytes,
        s[0x2b9c1] ||
            ((Flags *)(((u8 *)((Widget *)(s + 0x9468))[i].bytes) + 32))->focus);
  }
  ResetEditorIdleTimer(s);
}
