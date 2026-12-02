typedef unsigned char u8;
struct Tiles {
  u8 *owner;
  u8 *data;
  u8 rest[32];
};
extern "C" {
u8 *target_02002840(unsigned), *target_01ff9bc0(u8 *);
void target_01ff9ccc(u8 *, int), target_01ff9e48(u8 *),
    target_01ff81c4(Tiles *), target_01ff82f0(Tiles *, int, int),
    target_0202c934(u8 *, Tiles *, int, int, int),
    target_020955c4(const void *, void *, unsigned), target_01ff9ca0(u8 *),
    target_02002878(u8 *), target_01ff81fc(Tiles *);
}

extern "C" void main_02031678_usa_BuildGamePreviewTiles(u8 *game) {
  u8 *preview = target_02002840(0x321e4);
  if (preview)
    preview = target_01ff9bc0(preview);
  target_01ff9ccc(preview, *(int *)(game + 0x18));
  *(u8 **)preview = game;
  target_01ff9e48(preview);
  Tiles tiles;
  target_01ff81c4(&tiles);
  target_01ff82f0(&tiles, 12, 8);
  target_0202c934(preview, &tiles, 1, 0, 2);
  target_020955c4(tiles.data, game + 0xea80, 0xc00);
  if (preview) {
    target_01ff9ca0(preview);
    target_02002878(preview);
  }
  target_01ff81fc(&tiles);
}
