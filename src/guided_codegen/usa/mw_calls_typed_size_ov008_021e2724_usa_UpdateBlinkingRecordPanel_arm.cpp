/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateBlinkingRecordPanel ov008_021e2724_usa_UpdateBlinkingRecordPanel
#define gNoCallback target_020bfc00
#define LoadTwoResources target_0200136c
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define LoadScreenTilemap target_02009380
#define CopyTilemap target_02008fe0
#define StartRecordPanelSlide target_021e2464
#define RestartControlAnimation target_0200f274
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

extern "C" void UpdateBlinkingRecordPanel(u8 *s) {
  LoadTwoResources(target_021e63a4);
  int phase = ((*(int *)(s + 0x25948) / 4096) >> 2) & 1;
  Panel panel;
  ConstructSceneControlBase(&panel);
  LoadScreenTilemap(&panel, phase ? target_021e654c : target_021e6560, 0, 0);
  CopyTilemap(target_021a0b20, 4, 4, &panel);
  if (*(int *)(s + 0x25948) / 4096 >= 30) {
    *(MemberCallbackRecord *)(s + 0x25998) = gNoCallback;
    StartRecordPanelSlide(s);
  }
  DestructImageBufferC(&panel);
}
