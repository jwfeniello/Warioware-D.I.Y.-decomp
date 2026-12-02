typedef unsigned char u8;
struct PaletteSlot {
  int flags;
  void *colors;
  int size;
};
extern "C" {
extern PaletteSlot target_021a0a6c[];
int target_02007eb0(int);
void target_02007a24(PaletteSlot *, int, u8 *),
    target_02007c60(PaletteSlot *, int, int, u8 *, int),
    target_02007a08(PaletteSlot *, int, void *, int, int);
}
struct ScrollState {
  u8 pad[0xb4];
  int first;
  u8 gap[20];
  int second;
};
extern "C" {
extern ScrollState target_020c94f4;
void target_02034480(u8 *);
}

extern "C" void main_0203392c_usa_UpdateSceneFlashAndShake(u8 *scene,
                                                           int elapsed) {
  if (scene[0x10e4])
    return;
  if (*(int *)(scene + 0x10d8) > 0) {
    *(int *)(scene + 0x10d8) -= elapsed;
    if (*(int *)(scene + 0x10d8) > 0) {
      int amount = (*(int *)(scene + 0x10d8) / 4096) * 4 - 32;
      if (amount < 0)
        amount = -amount;
      PaletteSlot *first = target_021a0a6c + target_02007eb0(20);
      int second = target_02007eb0(24);
      target_02007c60(first, *(int *)(scene + 16) * 16, 16, scene + 0x1080,
                      amount);
      target_02007a08(target_021a0a6c + second, *(int *)(scene + 20) * 32,
                      first->colors, *(int *)(scene + 16) * 32, 32);
    } else {
      *(int *)(scene + 0x10d8) = 0;
      target_02034480(scene);
    }
  }
  if (*(int *)(scene + 0x10dc) > 0) {
    *(int *)(scene + 0x10dc) -= elapsed;
    int shift = ((*(int *)(scene + 0x10dc) / 16384) & 1) ? 2 : -2;
    target_020c94f4.second = shift;
    target_020c94f4.first = shift;
    for (int i = 0; i < 15; i++)
      *(short *)(scene + i * 280 + 0x50) = -target_020c94f4.second;
    if (*(int *)(scene + 0x10dc) <= 0) {
      *(int *)(scene + 0x10dc) = 0;
      target_020c94f4.second = 0;
      target_020c94f4.first = 0;
      for (int i = 0; i < 15; i++)
        *(short *)(scene + i * 280 + 0x50) = 0;
    }
  }
}
