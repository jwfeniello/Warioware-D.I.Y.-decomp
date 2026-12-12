/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteTileNumber main_0200aa84_usa_GetSpriteTileNumber
#define GetSpriteFrameEntry target_020883f8
#define NNS_G2dMakeCellToOams target_02089b5c
/* NAMES END */
typedef unsigned char u8;
struct Oam {
  unsigned short attr0, attr1;
  unsigned tile : 10;
  unsigned rest : 22;
};
extern "C" {
void *GetSpriteFrameEntry(void *, unsigned short);
int NNS_G2dMakeCellToOams(Oam *, int, void *, void *, void *, int, int);
}
struct TileBits {
  unsigned short tile : 10;
  unsigned short rest : 6;
};

extern "C" int GetSpriteTileNumber(u8 *sprite) {
  Oam entries[128];
  void *cell;
  if (*(void **)(sprite + 0x1c))
    cell = *(void **)(sprite + 0x50);
  else
    cell =
        GetSpriteFrameEntry(*(void **)(sprite + 0x18), *(unsigned short *)sprite);
  if (!NNS_G2dMakeCellToOams(entries, 128, cell, 0, sprite + 4, 0, 1))
    return 0;
  return (entries[0].tile) + (((TileBits *)(sprite + 0x9c))->tile);
}
