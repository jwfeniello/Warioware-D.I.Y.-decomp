/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGraphicsLayerCovered ov017_021f5854_usa_IsGraphicsLayerCovered
/* NAMES END */
typedef unsigned char u8;
struct Layer {
  int unused;
  u8 *pixels;
  unsigned count;
  u8 reserved[116];
};
struct Editor {
  u8 prefix[0x1ce40];
  Layer layers[4][2];
  u8 pad[0xb00];
  int active;
};
extern "C" int target_021a2c88;

extern "C" int IsGraphicsLayerCovered(Editor *s) {
  int index;
  int layer;
  layer = target_021a2c88;
  index = s->active;
  u8 *src = s->layers[layer][index].pixels;
  u8 *other = s->layers[layer][(index == 0 ? 1 : 0)].pixels;
  unsigned count = s->layers[layer][index].count;
  for (unsigned i = 0; i < count; ++i, ++other, ++src) {
    if (*other == 0 && *src != 0)
      return 0;
  }
  return 1;
}
