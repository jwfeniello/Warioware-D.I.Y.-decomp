/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferRecordConfirmation ov005_021f39b4_usa_OpenTransferRecordConfirmation
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetControlVisibility target_0200ea20
#define SetTransferRecordActionButtons target_021f5a68
#define ConfigurePromptWindow_02038600 target_02038600
#define SetSelectionPromptLayout target_02038880
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowTransferRecordMessage target_021f5544
#define SetTransferWidgetAnimations target_022025a8
#define MoveTransferPromptCursor target_022026f8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Store {
  u8 pad[0xf64];
  u8 list[0xb10];
};
extern "C" {
extern Store *target_021a2b90;
extern CB target_02204fa0[];
void UpdateTransferChoiceWidgets(u8 *, void *, int, int), SetSpriteAnimationIndex(void *, short),
    ShowTransferRecordMessage(u8 *, int, CB), SetControlVisibility(void *, int),
    SetTransferWidgetAnimations(u8 *, int), MoveTransferPromptCursor(u8 *, void *, int),
    SetTransferRecordActionButtons(u8 *, int);
}
extern "C" {
void ConfigurePromptWindow_02038600(u8 *, CB, CB),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, void *, int,
                    int, int, int, int, int, int);
}

extern "C" void OpenTransferRecordConfirmation(u8 *s,
                                                                  void *w) {
  CB yes, no;
  UpdateTransferChoiceWidgets(s, w, 1, 1);
  SetSelectionPromptLayout(s, 1, 7, 30, 16, 0, 0, 0, 0, s + 0x28b4c, 0, 256, 4, 0, 2, 11,
                  12);
  no = target_02204fa0[438];
  no.encodedThisAdjustment -= 112;
  yes = target_02204fa0[435];
  yes.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038600(s, yes, no);
  CB cb = target_02204fa0[440];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x180) = cb;
  SetControlVisibility(s + 0x1870c, 0);
  SetTransferRecordActionButtons(s, 0);
}
