/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneFlashAndShake main_0203392c_usa_UpdateSceneFlashAndShake
#define GetSpriteShapeSizeIndex target_02007eb0
#define LightenPaletteColors target_02007c60
#define LoadPaletteData target_02007a08
#define UpdateScenePalettes target_02034480
#define LoadPaletteResourceAt target_02007a24
/* NAMES END */
typedef unsigned char u8;
struct PaletteSlot {
  int flags;
  void *colors;
  int size;
};
extern "C" {
extern PaletteSlot target_021a0a6c[];
int GetSpriteShapeSizeIndex(int);
void LoadPaletteResourceAt(PaletteSlot *, int, u8 *),
    LightenPaletteColors(PaletteSlot *, int, int, u8 *, int),
    LoadPaletteData(PaletteSlot *, int, void *, int, int);
}
struct ScrollState {
  u8 pad[0xb4];
  int first;
  u8 gap[20];
  int second;
};
extern "C" {
extern ScrollState target_020c94f4;
void UpdateScenePalettes(u8 *);
}

extern "C" void UpdateSceneFlashAndShake(u8 *scene,
                                                           int elapsed) {
  if (scene[0x10e4])
    return;
  if (*(int *)(scene + 0x10d8) > 0) {
    *(int *)(scene + 0x10d8) -= elapsed;
    if (*(int *)(scene + 0x10d8) > 0) {
      int amount = (*(int *)(scene + 0x10d8) / 4096) * 4 - 32;
      if (amount < 0)
        amount = -amount;
      PaletteSlot *first = target_021a0a6c + GetSpriteShapeSizeIndex(20);
      int second = GetSpriteShapeSizeIndex(24);
      LightenPaletteColors(first, *(int *)(scene + 16) * 16, 16, scene + 0x1080,
                      amount);
      LoadPaletteData(target_021a0a6c + second, *(int *)(scene + 20) * 32,
                      first->colors, *(int *)(scene + 16) * 32, 32);
    } else {
      *(int *)(scene + 0x10d8) = 0;
      UpdateScenePalettes(scene);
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
