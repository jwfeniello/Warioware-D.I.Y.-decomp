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
TextExtent target_021f7e90(TextCanvas *, const char *);
}

extern "C" void ov005_02201974_usa_DrawSceneText(u8 *scene, const char *text,
                                                 int x, int y, int flags,
                                                 u8 color) {

  if (!(flags & 8) || !(flags & 64)) {
    TextExtent size = target_021f7e90((TextCanvas *)(scene + 0x28c18), text);
    if (flags & 16)
      x -= size.width / 2;
    else if (flags & 32)
      x -= size.width;
    if (flags & 2)
      y -= size.height / 2;
    else if (flags & 4)
      y -= size.height;
  }
  target_0208b9cc((TextCanvas *)(scene + 0x28c18), x, y, color, text,
                  target_0200b8a0, 0,
                  target_02037360(((TextCanvas *)(scene + 0x28c18))->font));
}
