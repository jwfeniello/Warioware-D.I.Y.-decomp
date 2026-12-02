#include "src/guided_codegen/usa/text_direction.h"
struct LabelTagState {
  int state, index;
  u8 remaining[32];
};
extern "C" {
void target_01ff82f0(u8 *, int, int),
    target_0208b0c4(CharCanvas *, u8 *, int, int, int),
    target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
extern u8 target_021a0a38[], target_021a2760[], target_021a58d5[];
const char *target_0200c3cc(u8 *, int);
void target_0200bd84(unsigned short, TagCallbackInfo *),
    target_0200bf04(TextCanvas *, int, int, int, const char *, TagCallback,
                    void *);
}

extern "C" void ov009_021e0dcc_usa_DrawTaggedEntryLabel(u8 *scene, int index) {
  CharCanvas chars;
  TextCanvas canvas;
  LabelTagState tag;
  target_01ff82f0(scene + 0x2568 + index * 40, 20, 2);
  target_0208b0c4(&chars, *(u8 **)(scene + index * 40 + 0x256c), 20, 2, 4);
  chars.methods->clear(&chars, 0);
  target_0203734c(&canvas, &chars, target_021a0a38, 0, 1);
  const char *text = target_0200c3cc(target_021a2760, 0x210400 + index);
  target_0200bf04(&canvas, 0, 4, 1, text, target_0200bd84, &tag);
  int value = (short)tag.index;
  if (value < 0)
    value = 0;
  if (value >= 7)
    value = 6;
  ((int *)(scene + 0x3968))[index] = value;
  (scene + index)[0x24e8] = 1;
  if (target_021a58d5[index] == 1)
    (scene + index)[0x3b68] = 1;
  else
    (scene + index)[0x3b68] = 0;
}
