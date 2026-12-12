/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenBlinkingRecordPanel ov008_021e268c_usa_OpenBlinkingRecordPanel
#define LoadTwoResources target_0200136c
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define LoadScreenTilemap target_02009380
#define CopyTilemap target_02008fe0
#define RestartControlAnimation target_0200f274
#define gNoCallback target_020bfc00
#define StartRecordPanelSlide target_021e2464
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Panel {
  int state[5];
};
extern "C" {
extern u8 target_021e63a4[], target_021a0b20[], target_021e6538[],
    target_021e654c[], target_021e6560[];
extern MemberCallbackRecord target_021e5540[], gNoCallback;
void LoadTwoResources(u8 *), ConstructSceneControlBase(Panel *), DestructImageBufferC(Panel *),
    LoadScreenTilemap(Panel *, u8 *, int, int),
    CopyTilemap(u8 *, int, int, Panel *), RestartControlAnimation(u8 *, int),
    StartRecordPanelSlide(u8 *);
}

extern "C" void OpenBlinkingRecordPanel(u8 *s) {
  LoadTwoResources(target_021e63a4);
  Panel panel;
  ConstructSceneControlBase(&panel);
  LoadScreenTilemap(&panel, target_021e6538, 0, 0);
  CopyTilemap(target_021a0b20, 4, 4, &panel);
  RestartControlAnimation(s + 0x2593c, 30);
  MemberCallbackRecord cb = target_021e5540[11];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x259f0) = cb;
  DestructImageBufferC(&panel);
}
