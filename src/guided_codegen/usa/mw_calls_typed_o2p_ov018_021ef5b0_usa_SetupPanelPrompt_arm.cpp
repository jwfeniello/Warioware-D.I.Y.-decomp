
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern SoundPoint target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02037bd4(u8 *, int, int, int, int),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038290(u8 *, int, SoundPoint, SoundPoint, SoundPoint, SoundPoint,
                    SoundPoint);
}
static inline SoundPoint panelPosition(int index) {
  SoundPoint p = target_0220a244[index];
  p.y -= 112;
  return p;
}
extern "C" void ov018_021ef5b0_usa_SetupPanelPrompt(u8 *editor, int mode) {
  target_02037bd4(editor, mode, 0, 1, 0);
  target_020388fc(editor, editor + 0x2514,
                  target_0200c3cc(target_021a2760, 0x160003), 544, 1, 11, 12,
                  20);
  target_02038290(editor, 0, panelPosition(71), panelPosition(28),
                  target_020bfc00, target_020bfc00, target_020bfc00);
  editor[0xa854] |= 0x80;
}
