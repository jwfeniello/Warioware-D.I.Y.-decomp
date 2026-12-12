/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadObjectPreviewFrames ov012_021e7208_usa_LoadObjectPreviewFrames
#define GetObjectSize target_02030fec
#define gSaveManagerHigh target_021cad24
#define IsObjectSlotUsed target_02030964
#define GetObjectArtFrameCount target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define GetSpriteTileNumber target_0200aa84
#define InitFramePreviewCanvas target_02035d60
#define WritePackedTileRegion target_01ff8bc4
#define UploadSpriteTilesToVram target_020087c8
/* NAMES END */
typedef unsigned char u8;
struct Image {
  int type;
  u8 *data;
  int size;
  u8 rest[28];
};
struct Widget {
  u8 pad[200], image[168];
};
extern "C" {
u8 GetObjectSize(u8 *, int);
extern u8 gSaveManagerHigh[];
extern int target_021a2c98;
extern u8 *target_021cb850;
int IsObjectSlotUsed(u8 *, int), GetObjectArtFrameCount(u8 *, int, int);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
int GetSpriteTileNumber(u8 *);
void InitFramePreviewCanvas(Image *, int), WritePackedTileRegion(Image *, u8 *),
    UploadSpriteTilesToVram(int, u8 *, int, int, int);
}

extern "C" void LoadObjectPreviewFrames(u8 *scene) {
  int frame;
  int dest;
  u8 **owner = (u8 **)(gSaveManagerHigh + 0xb2c);
  if (!IsObjectSlotUsed(*owner, target_021a2c98))
    return;
  int size = (u8)(GetObjectSize(*owner, target_021a2c98));
  for (int i = 0; i < 4; i++)
    InitFramePreviewCanvas(&((Image *)(scene + 0x24d8))[i], size);
  frame = 0;
  for (dest = 0; frame < 4; frame++) {
    if (GetObjectArtFrameCount(*owner, target_021a2c98, frame)) {
      int off = dest * 40;
      WritePackedTileRegion((Image *)((scene + 0x24d8) + off),
                      GetObjectFrameTiles_02031498(*owner, target_021a2c98, frame, 0));
      UploadSpriteTilesToVram(40, *(u8 **)((scene + (dest * 40)) + 0x24dc),
                      (unsigned short)GetSpriteTileNumber(
                          ((Widget *)(scene + 0xed44))[frame].image)
                          << 7,
                      *(int *)((scene + off) + 0x24e0), 0);
      dest++;
    }
  }
}