/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundEditorPrompt ov018_021e24e4_usa_OpenSoundEditorPrompt
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
extern int target_021a2be4;
extern MemberCallbackRecord target_02207820[], target_020bfc00;
void target_021e2770(u8 *),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), SetControlVisibility(u8 *, int),
    PlaySoundEffect(u8 *, int), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}

extern "C" void OpenSoundEditorPrompt(u8 *s) {
  target_021e2770(s);
  if (target_021a2be4 >= 0) {
    SizePromptToText(s, s + 0x24fc, GetMessageString(gMessageBank, 0x120001),
                    0x300, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_02207820[78];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(s, cb, target_020bfc00);
    SetSoundEditorPanelFlags_021e6f48(s, 1);
    SetControlVisibility(s + 0x4924, 0);
    PlaySoundEffect(s + 0x2347c, 35);
    PlaySoundEditorOpenCloseSound(s);
  }
}
