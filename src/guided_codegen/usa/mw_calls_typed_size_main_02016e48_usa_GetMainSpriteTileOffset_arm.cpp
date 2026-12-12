/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMainSpriteTileOffset main_02016e48_usa_GetMainSpriteTileOffset
/* NAMES END */
struct Graphic {
  char pad[20];
  unsigned short format;
};
struct Sprite {
  Graphic *graphic;
  unsigned flags;
  unsigned short tile;
};

extern "C" int GetMainSpriteTileOffset(Sprite *s) {
  if (s->flags & 8) {
    switch (*(volatile int *)0x04000000 & 0x300010) {
    case 0x10:
      return s->tile << 5;
    case 0x100010:
      return s->tile << 6;
    case 0x200010:
      return s->tile << 7;
    case 0x300010:
      return s->tile << 8;
    }
  } else
    return s->graphic->format == 0 ? s->tile << 5 : s->tile << 6;
  return 0;
}
