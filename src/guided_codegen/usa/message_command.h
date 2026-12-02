#pragma once
#include "src/guided_codegen/usa/text_direction.h"
struct TagCallbackInfo {
  TextCanvas canvas;
  const char *next;
  int x, y, color;
  void *context;
};
struct MessageCommand {
  unsigned short kind;
  unsigned value;
  u8 data[28];
  u8 flag;
};
