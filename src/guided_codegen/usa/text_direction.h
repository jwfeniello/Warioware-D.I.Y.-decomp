#pragma once
typedef unsigned char u8;
#include "src/guided_codegen/usa/prompt_char_canvas.h"
struct Direction {
  signed char x, y;
};
struct GlyphMetrics {
  u8 cellWidth, cellHeight;
  unsigned short cellSize;
  signed char baseline;
  u8 maxWidth, bitsPerPixel, flags;
};
struct FontInfo {
  u8 fontType;
  signed char lineFeed;
  unsigned short alternateCharacter;
  u8 defaultWidth[3], encoding;
  const GlyphMetrics *glyph;
};
struct CanvasFont {
  const FontInfo *info;
};
struct TagCallbackInfo;
typedef void (*TagCallback)(unsigned short, TagCallbackInfo *);
extern "C" void target_020b68d0(void *, unsigned);
