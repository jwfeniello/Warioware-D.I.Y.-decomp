typedef unsigned char u8;
extern "C" {
int target_0200aa84(u8 *);
u8 target_01ff8a38(u8 *, int, int);
void target_01ff89bc(u8 *, int, int, u8), target_01ff8724(u8 *, int, int);
}
struct TileWidget {
  u8 base[200], animation[168];
};

extern "C" void ov018_021dfe80_usa_RefreshSongEditorTileStrip(u8 *s) {
  int idx = s[0x8274];
  if (*(int *)(s + 0x8270) == 4)
    idx += 48;
  int tile = (idx / 8) * 8;
  int i = 0;
  do {
    unsigned short dest =
        target_0200aa84(((TileWidget *)(s + 0x458))[i + 10].animation);
    int x, y;
    int tx = tile % 16, ty = tile / 16;
    y = 0;
    do {
      x = 0;
      do {
        u8 pixel = target_01ff8a38(s + 0x100, x + tx * 16, y + ty * 16);
        target_01ff89bc(s + 0xd8, x, y, pixel);
        ++x;
      } while (x < 16);
      ++y;
    } while (y < 16);
    target_01ff8724(s + 0xd8, 24, dest << 7);
    ++i;
    ++tile;
  } while (i < 8);
}
