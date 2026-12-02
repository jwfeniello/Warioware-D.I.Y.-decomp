typedef unsigned char u8;
#include "src/guided_codegen/usa/prompt_char_canvas.h"
struct Direction {
  signed char x, y;
};
extern "C" {
extern u8 target_021a0a38[];
Direction target_02037360(void *);
void target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
void target_01ff87cc(u8 *, int, int);
}
struct Message {
  unsigned state;
  const char *text;
  u8 buffer[68];
};
extern "C" {
void target_0200c034(Message *), target_0200c05c(Message *),
    target_0200c184(Message *, const char *, int);
void target_01ff82f0(u8 *, int, int), target_01ff8398(u8 *, int),
    target_01ff87cc(u8 *, int, int);
void target_0208b098(CharCanvas *, u8 *, int, int, int);
extern u8 target_0200b7d4[], target_021a2760[];
const char *target_0200c3cc(u8 *, int);
void target_0208b9cc(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

extern "C" void ov019_021f19e4_usa_DrawSceneMessage(u8 *scene, int count) {
  Message msg;
  CharCanvas chars;
  TextCanvas canvas;
  target_0200c034(&msg);
  target_01ff82f0(scene + 10352, 26, 3);
  target_01ff8398(scene + 10352, 1);
  target_0208b098(&chars, *(u8 **)(scene + 10356), 26, 3, 4);
  target_0203734c(&canvas, &chars, target_021a0a38, 0, 0);
  if (count >= 1) {
    target_0200c184(
        &msg,
        target_0200c3cc(target_021a2760, 0x150032 + *(int *)(scene + 0x2b75c)),
        count);
    const char *text = msg.text;
    target_0208b9cc(&canvas, 2, 1, 2, text, target_0200b7d4, 0,
                    target_02037360(canvas.font));
  }
  target_01ff87cc(scene + 10352, 39, 12320);
  target_0200c05c(&msg);
}
