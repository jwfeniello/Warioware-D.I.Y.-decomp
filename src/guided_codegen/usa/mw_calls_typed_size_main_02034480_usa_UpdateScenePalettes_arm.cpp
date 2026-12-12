/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScenePalettes main_02034480_usa_UpdateScenePalettes
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteResourceAt target_02007a24
#define LightenPaletteColors target_02007c60
#define LoadPaletteData target_02007a08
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

extern "C" void UpdateScenePalettes(u8 *scene) {
  if (scene[0x10e4]) {
    LoadPaletteResourceAt(&target_021a0a6c[GetSpriteShapeSizeIndex(20)],
                    *(int *)(scene + 16) * 32, scene + 4236);
    LoadPaletteResourceAt(&target_021a0a6c[GetSpriteShapeSizeIndex(24)],
                    *(int *)(scene + 20) * 32, scene + 4236);
  } else if (*(int *)(scene + 0x10d8)) {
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
    LoadPaletteResourceAt(&target_021a0a6c[GetSpriteShapeSizeIndex(20)],
                    *(int *)(scene + 16) * 32, scene + 4224);
    LoadPaletteResourceAt(&target_021a0a6c[GetSpriteShapeSizeIndex(24)],
                    *(int *)(scene + 20) * 32, scene + 4224);
  }
}
