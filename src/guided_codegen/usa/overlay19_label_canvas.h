#pragma once
#include "src/guided_codegen/usa/text_direction.h"
struct LabelPosition {
  short index, x, y;
  u8 rest[58];
};
struct LabelSurface {
  int state;
  u8 *pixels;
  u8 remaining[32];
};
struct LabelMessage {
  unsigned state;
  char *text;
  u8 storage[68];
};
extern "C" {
void target_01ff81c4(LabelSurface *), target_01ff81fc(LabelSurface *),
    target_01ff82f0(LabelSurface *, int, int),
    target_01ff8398(LabelSurface *, int),
    target_01ff8724(LabelSurface *, int, int);
void target_0200c034(LabelMessage *), target_0200c05c(LabelMessage *);
void target_0208b098(CharCanvas *, u8 *, int, int, int),
    target_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
extern u8 target_021a0a50[], target_021a2760[];
void target_0200ba60(unsigned short, TagCallbackInfo *);
const char *target_0200c3cc(u8 *, int);
void target_0200bea0(TextCanvas *, int, int, int, const char *, TagCallback,
                     void *);
}
