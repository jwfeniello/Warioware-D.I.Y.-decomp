
#include "src/guided_codegen/usa/ov018_sound_panel.h"
struct Flags {
  unsigned char padding : 3, active : 1, rest : 4;
};
extern "C" {
extern u8 target_021a2760[];
extern short target_0220ad1c[];
int target_0200c3cc(u8 *, int);
void target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     int, int, int, int, int, int),
    target_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    target_0200aa2c(u8 *, int), target_0200ea20(u8 *, int),
    target_0200f084(u8 *, short, short, int, int);
}
extern "C" void ov018_021f1d08_usa_RestoreSoundControlGrid(u8 *editor) {
  target_02038880(editor, 1, 0, 30, 21, 9, 2, 12, 2, editor + 0x2500,
                  target_0200c3cc(target_021a2760, 0x160009), 544, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p97, p45, p44, p43;
  p43 = target_0220a244[43];
  p43.encodedThisAdjustment -= 112;
  p44 = target_0220a244[44];
  p44.encodedThisAdjustment -= 112;
  p45 = target_0220a244[45];
  p45.encodedThisAdjustment -= 112;
  p97 = target_0220a244[97];
  p97.encodedThisAdjustment -= 112;
  target_0203812c(editor, editor + 0x1904c, p97, p45, p44, p43);
  editor[0x1c5d0] = 1;
  editor[0x1c5d1] = 1;
  for (int i = 0; i < 5; ++i) {
    if (((Flags *)(editor + (i + 11) * 0x170 + 0xceb4))->active)
      editor[0x1c5d3] = 1;
  }
  if (editor[0x1c5d2]) {
    target_0200aa2c(editor + 0xddbc, 176);
    *(short *)(editor + 0xdd0a) = *(int *)(editor + 0x209ec) * 20 + 70;
  } else {
    target_0200aa2c(editor + 0xddbc, 174);
    *(short *)(editor + 0xdd0a) = 110;
  }
  if (editor[0x22458])
    target_0200ea20(editor + 0xad5c, 1);
  short y = target_0220ad1c[34], x = target_0220ad1c[33];
  target_0200f084(editor + 0xabec, x, y, 8, 4);
  target_0200f084(editor + 0xb114, x, y + 32, 8, 4);
}
