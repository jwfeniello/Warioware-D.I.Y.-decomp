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

#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_020c1478[];
extern u8 target_0200b7d4[];
void target_01ff8724(u8 *, int, int);
u8 *target_0209127c();
void target_0208b098(CharCanvas *, u8 *, int, int, int);
void target_0208b9cc(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

extern "C" void main_0203724c_usa_DrawPromptMessage(u8 *scene, u8 *control) {
  CharCanvas characters;
  TextCanvas canvas;
  target_0208b098(&characters, *(u8 **)(scene + 0x2368), 27, 3, 4);
  target_0203734c(&canvas, &characters, target_021a0a38, 0, 0);
  characters.methods->clear(&characters, 1);
  const char *text = *(const char **)(scene + 0x23d8);
  if (text)
    target_0208b9cc(&canvas, 2, 1, 2, text, target_0200b7d4, 0,
                    target_02037360(canvas.font));
  target_01ff8724(scene + 0x2364, 37, 0xe00);
  MemberCallbackRecord next = target_020c1478[36];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(control + 0xa4) = next;
}
