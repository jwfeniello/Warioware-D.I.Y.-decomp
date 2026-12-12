/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferRecordMessage ov005_021f5544_usa_ShowTransferRecordMessage
#define SetControlVisibility target_0200ea20
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define gNoCallback target_020bfc00
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTransferWidgetAnimations target_022025a8
#define MoveTransferPromptCursor target_022026f8
#define SetTransferRecordActionButtons target_021f5a68
#define ConfigurePromptWindow_02038600 target_02038600
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
typedef unsigned char u8;
struct Store {
  u8 pad[0xf64];
  u8 list[0xb10];
};
extern "C" {
extern Store *target_021a2b90;
extern CB target_02204fa0[];
void UpdateTransferChoiceWidgets(u8 *, void *, int, int), SetSpriteAnimationIndex(void *, short),
    target_021f5544(u8 *, int, CB), SetControlVisibility(void *, int),
    SetTransferWidgetAnimations(u8 *, int), MoveTransferPromptCursor(u8 *, void *, int),
    SetTransferRecordActionButtons(u8 *, int);
}
extern "C" {
void ConfigurePromptWindow_02038600(u8 *, CB, CB),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, void *, int,
                    int, int, int, int, int, int);
}
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" void ConfigurePromptWindow_0203812c(u8 *, u8 *, CB, CB, CB, CB);

extern "C" void ShowTransferRecordMessage(u8 *s, int message,
                                                             CB next) {
  SetSelectionPromptLayout(s, 4, 4, 24, 15, 5, 5, 22, 13, s + 0x28b4c,
                  GetMessageString(gMessageBank, message), 256, 4, 0, 2, 11,
                  12);
  CB cb = target_02204fa0[443];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(s, s + 0x18634, next, cb, gNoCallback, gNoCallback);
  SetControlVisibility(s + 0x1870c, 0);
}
