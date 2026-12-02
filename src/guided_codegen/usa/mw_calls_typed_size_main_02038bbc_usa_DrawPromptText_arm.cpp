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

extern "C" void main_02038bbc_usa_DrawPromptText(u8 *scene, u8 *layer,
                                                 const char *text) {
  CharCanvas characters;
  TextCanvas canvas;
  target_01ff8724(layer, 22, 0x6600);
  target_0208b098(&characters, target_0209127c() + 0x6600, 32, 3, 4);
  target_0203734c(&canvas, &characters, target_021a0a38, 0, 1);
  target_0208b7c8(&canvas, 128, 13, 1, 0x212, text,
                  target_02037360(canvas.font));
}
