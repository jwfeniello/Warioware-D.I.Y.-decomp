/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScenePanelState main_020456c8_usa_SetScenePanelState
#define SetControlVisibility target_0200ea20
#define UpdateMessageScrollPosition target_02044bfc
#define ComputeMessageScrollPosition target_02045c58
#define ResetMessageScrollState target_02045c94
#define FillScenePanelCanvasRows target_02045a5c
#define PushScenePanelKeyframes target_0200da28
#define MeasureMessageWidth target_02042fa0
/* NAMES END */
typedef unsigned char u8;
struct PanelBits {
  u8 a : 1, visible : 1, pad : 3, pending : 1, high : 2;
};
extern "C" {
void SetControlVisibility(u8 *, int), UpdateMessageScrollPosition(u8 *), ComputeMessageScrollPosition(u8 *),
    ResetMessageScrollState(u8 *), FillScenePanelCanvasRows(u8 *, int, int),
    PushScenePanelKeyframes(u8 *, int, int);
unsigned MeasureMessageWidth(u8 *, int);
}

extern "C" int SetScenePanelState(u8 *panel, int state) {
  int done = 0;
  switch (state) {
  case 0:
    SetControlVisibility(panel + 0x638, 0);
    UpdateMessageScrollPosition(panel);
    done = 1;
    break;
  case 1:
    SetControlVisibility(panel + 0x638, 1);
    done = 1;
    ComputeMessageScrollPosition(panel);
    ResetMessageScrollState(panel);
    break;
  case 2:
    ((PanelBits *)(panel + 0x1400))->pending = 0;
    ((PanelBits *)(panel + 0x1400))->visible = 1;
    SetControlVisibility(panel + 0x638, 1);
    panel[0x13f2] =
        (MeasureMessageWidth(*(u8 **)(panel + 0x1394) + *(int *)(panel + 0x13e4),
                         0) +
         51) >>
        3;
    if (panel[0x13f2] > 24)
      panel[0x13f2] = 24;
    if (panel[0x13f5]) {
      *(short *)(panel + 0x7bc) = 203;
      *(short *)(panel + 0x7be) = 104;
    } else {
      *(short *)(panel + 0x7bc) = 203 - ((24 - panel[0x13f2]) << 3);
      *(short *)(panel + 0x7be) = 104;
    }
    ComputeMessageScrollPosition(panel);
    ResetMessageScrollState(panel);
    FillScenePanelCanvasRows(panel, panel[0x13f5], panel[0x13f1]);
    break;
  case 3:
    ((PanelBits *)(panel + 0x1400))->pending = 0;
    ((PanelBits *)(panel + 0x1400))->visible = 0;
    UpdateMessageScrollPosition(panel);
    panel[0x13f1] = 0;
    FillScenePanelCanvasRows(panel, panel[0x13f5], panel[0x13f1]);
    break;
  case 4:
    done = 1;
    PushScenePanelKeyframes(panel + 0x584, 4, 16);
    break;
  }
  return done;
}
