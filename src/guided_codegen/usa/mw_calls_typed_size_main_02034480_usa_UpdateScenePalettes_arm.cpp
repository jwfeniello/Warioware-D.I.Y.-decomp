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

extern "C" void main_02034480_usa_UpdateScenePalettes(u8 *scene) {
  if (scene[0x10e4]) {
    target_02007a24(&target_021a0a6c[target_02007eb0(20)],
                    *(int *)(scene + 16) * 32, scene + 4236);
    target_02007a24(&target_021a0a6c[target_02007eb0(24)],
                    *(int *)(scene + 20) * 32, scene + 4236);
  } else if (*(int *)(scene + 0x10d8)) {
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
    target_02007a24(&target_021a0a6c[target_02007eb0(20)],
                    *(int *)(scene + 16) * 32, scene + 4224);
    target_02007a24(&target_021a0a6c[target_02007eb0(24)],
                    *(int *)(scene + 20) * 32, scene + 4224);
  }
}
