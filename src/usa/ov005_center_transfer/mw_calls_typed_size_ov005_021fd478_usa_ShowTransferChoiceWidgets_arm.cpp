/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferChoiceWidgets_021fd478 ov005_021fd478_usa_ShowTransferChoiceWidgets
#define SetTransferPromptEnabled target_02201bec
#define gMessageBank target_021a2760
#define ResetTransferPromptFields target_021fff00
#define StartTransferPromptAction target_021fc26c
#define SetTransferDialogText target_021fc71c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetSpriteAnimationIndex target_0200aa2c
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
struct Widget {
  u8 prefix[32];
  unsigned char low : 7, hidden : 1;
  u8 more[167], animation[168];
};
extern "C" {
extern Callback target_02205588, target_022055f8;
extern u8 gMessageBank[];
void ResetTransferPromptFields(u8 *), SetTransferPromptEnabled(u8 *, int, int),
    StartTransferPromptAction(u8 *, Callback), SetTransferDialogText(u8 *, const char *, int),
    RefreshTransferPanelEntrySprites(u8 *, Widget *, Callback), SetSpriteAnimationIndex(u8 *, int);
const char *GetMessageString(u8 *, int);
}

extern "C" void ShowTransferChoiceWidgets_021fd478(u8 *s) {
  ResetTransferPromptFields(s);
  SetTransferPromptEnabled(s, 1, 0);
  StartTransferPromptAction(s, target_02205588);
  SetTransferDialogText(s, GetMessageString(gMessageBank, *(int *)(s + 0x28e48)),
                  0);
  if (!s[0x25a1]) {
    s[0x25a1] = 1;
    SetTransferPromptEnabled(s, 1, 0);
    RefreshTransferPanelEntrySprites(s, ((Widget *)(s + 0x94ac)) + 3, target_022055f8);
  }
  Widget *widgets = (Widget *)(s + 0x94ac);
  for (int i = 0; i < 4; i++) {
    widgets[i].hidden = i != 3;
    if (i != 3)
      SetSpriteAnimationIndex(widgets[i].animation, 107);
  }
}
