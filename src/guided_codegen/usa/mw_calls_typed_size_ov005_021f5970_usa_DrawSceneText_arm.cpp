typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
extern u8 target_021a0a38[];
int target_0200aa84(u8 *);
void target_0208b0c4(CharCanvas *, u8 *, int, int, int);
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction target_02037360(void *);
void target_0208b7c8(TextCanvas *, int, int, int, int, const char *, Direction);
int target_020011ec(const char *);
int target_0208a1cc(void *, int, const char *);
}

struct TextExtent {
  int width, height;
};
extern "C" {
extern u8 target_0200b8a0[], target_021a2760[], target_021a0ad0[],
    *target_021a2b90;
void target_0208b9cc(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
void target_0208b5ac(TextCanvas *, int, int, int, const char *, int, Direction);
void target_01ff87cc(u8 *, int, int);
const char *target_0200c3cc(u8 *, int), *target_021de820(u8 *, int, int);
void target_021f7e90(TextExtent *, TextCanvas *, const char *);
}

extern "C" void ov005_021f5970_usa_DrawSceneText(u8 *scene) {
  const char *text = target_0200c3cc(target_021a2760, 0x700ae);
  u8 *state = target_021a2b90;
  if (*(int *)(state + 0x1738)) {
    int index = *(int *)(state + 0xf94);
    text = target_021de820(state + 0x189c + index * 221, 221, 2);
  }
  (*(CanvasMethods **)(scene + 0x28cb4))
      ->clear((CharCanvas *)(scene + 0x28ca0), 2);

  if (text)
    target_0208b5ac((TextCanvas *)(scene + 0x28cb8), 0, 3, 1, text, 0,
                    target_02037360(*(void **)(scene + 0x28cbc)));
  target_01ff87cc(scene + 0x28c78, 20, 0x7800);
  target_021a0ad0[0x10] = 1;
}
