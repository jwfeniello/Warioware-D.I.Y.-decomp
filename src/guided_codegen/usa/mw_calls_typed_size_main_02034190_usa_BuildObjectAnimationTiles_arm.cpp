/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildObjectAnimationTiles main_02034190_usa_BuildObjectAnimationTiles
#define MemCopy32 target_020955c4
#define MemFill32 target_02095568
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte target_02030fec
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTile target_020310dc
#define GetObjectFrameTiles_02031498 target_02031498
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void MemFill32(unsigned, void *, unsigned),
    MemCopy32(const void *, void *, unsigned);
int IsObjectSlotUsed(u8 *, int), GetObjectAnimationByte(u8 *, int),
    GetObjectFrameTileCount(u8 *, int), GetObjectAnimationByte16(u8 *, int, int),
    GetObjectFrameTile(u8 *, int, int, int);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
}

extern "C" void BuildObjectAnimationTiles(u8 *scene) {
  if (!(*(u8 **)(scene + 4)))
    return;
  MemFill32(0, (*(u8 **)(scene + 0x1178)), 0x8000);
  for (int object = 0; object < 15; object++) {
    if (IsObjectSlotUsed((*(u8 **)(scene + 4)), object)) {
      int format = GetObjectAnimationByte((*(u8 **)(scene + 4)), object);
      unsigned size = GetObjectFrameTileCount((*(u8 **)(scene + 4)), object) << 7;
      for (int animation = 0; animation < 4; animation++) {
        int count = GetObjectAnimationByte16((*(u8 **)(scene + 4)), object, animation);
        for (int frame = 0; frame < count; frame++) {
          int tile =
              GetObjectFrameTile((*(u8 **)(scene + 4)), object, animation, frame);
          u8 *src =
              GetObjectFrameTiles_02031498((*(u8 **)(scene + 4)), object, animation, frame);
          if (format == 2) {
            MemCopy32(
                src + 0x0, (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x0, 128);
            MemCopy32(src + 0xc0,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x80,
                            128);
            MemCopy32(src + 0x180,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x100,
                            128);
            MemCopy32(src + 0x240,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x180,
                            128);
            MemCopy32(src + 0x80,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x200,
                            64);
            MemCopy32(src + 0x140,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x240,
                            64);
            MemCopy32(src + 0x200,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x280,
                            64);
            MemCopy32(src + 0x2c0,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x2c0,
                            64);
            MemCopy32(src + 0x300,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x300,
                            128);
            MemCopy32(src + 0x3c0,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x380,
                            128);
            MemCopy32(src + 0x380,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x400,
                            64);
            MemCopy32(src + 0x440,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x440,
                            64);
          } else
            MemCopy32(src, (*(u8 **)(scene + 0x1178)) + (tile << 7),
                            size);
        }
      }
    }
  }
}
