#pragma once
struct CharCanvas;
struct CanvasMethods {
  void (*drawGlyph)();
  void (*clear)(CharCanvas *, int);
  void (*clearArea)();
};
struct CharCanvas {
  u8 *base;
  int width, height;
  u8 bits;
  u8 pad[3];
  unsigned layout;
  const CanvasMethods *methods;
};
struct TextCanvas {
  CharCanvas *characters;
  void *font;
  int horizontalSpacing, verticalSpacing;
};
