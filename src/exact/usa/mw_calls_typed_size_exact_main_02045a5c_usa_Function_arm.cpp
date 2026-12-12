/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillScenePanelCanvasRows main_02045a5c_usa_Function
#define FillCanvasRowWithColor target_01ff83b0
#define CopyClampedBufferRange target_01ff8488
#define FillBufferRange target_01ff8398
#define CopyTileRowsAndClearPadding target_02043444
#define MirrorSpriteTiles target_020434c4
#define GetSpriteTileNumber target_0200aa84
#define UploadSpriteTilesToVram target_020087c8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define TILE_OFS(v) (((v) / 8) * 0x400 + ((v) % 8) * 32)

typedef void (*BlitFn)(void *, void *, int, int, int, int, int, u32);

extern "C" {
void CopyClampedBufferRange(void *, int, void *, int, void *);
void FillBufferRange(void *, int);
void FillCanvasRowWithColor(void *, int, int, int);
void CopyTileRowsAndClearPadding(void *, void *, int, int, int, int, int, u32);
void MirrorSpriteTiles(void *, void *, int, int, int, int, int, u32);
int GetSpriteTileNumber(void *);
void UploadSpriteTilesToVram(int, void *, int, void *, int);

void FillScenePanelCanvasRows(u8 *obj, int dir, u32 n) {
  CopyClampedBufferRange(obj + 0x100, 0, PTR(obj, 0xdc), 0, PTR(obj, 0xe0));
  if (n > 1) {
    u8 *src = PTR(obj, 0xdc);
    u8 *dst = PTR(obj, 0x104);
    int a5 = 0, a6 = 0x8e0;
    int a2, a3, a4;
    BlitFn fn;
    int i;
    if (dir == 0) {
      for (int j = 2; (int)n - 1 < j * 8; j--)
        FillCanvasRowWithColor(obj + 0x100, j << 10, 0, 0x400);
      a2 = 0;
      a3 = TILE_OFS((int)n - 1);
      a4 = TILE_OFS((int)n - 2);
      fn = CopyTileRowsAndClearPadding;
    } else {
      for (int j = 0; (int)n - 1 < (2 - j) * 8; j++)
        FillCanvasRowWithColor(obj + 0x100, j << 10, 0, 0x400);
      a2 = TILE_OFS(0x18 - (int)n);
      a3 = 0x8e0;
      a4 = TILE_OFS(0x18 - ((int)n - 1));
      fn = MirrorSpriteTiles;
    }
    for (i = 0; i < 4; i++) {
      fn(dst, src, a2, a3, a4, a5, a6, n);
      a5 += 0x100;
      a6 += 0x100;
      a2 += 0x100;
      a3 += 0x100;
      a4 += 0x100;
    }
  } else {
    FillBufferRange(obj + 0x100, 0);
  }
  u8 *d = PTR(obj, 0x104);
  UploadSpriteTilesToVram(0x28, d, GetSpriteTileNumber(obj + 0x700) << 7, PTR(obj, 0x108), 0);
}
}
