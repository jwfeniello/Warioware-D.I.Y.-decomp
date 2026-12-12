/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadGraphicsSelectionFrame ov017_021f5b10_usa_LoadGraphicsSelectionFrame
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define LoadFile target_02001304
#define LoadAndValidateSaveRecord target_0202d79c
#define WritePackedTileRegion target_01ff8bc4
#define AllocWithFlags target_02002730
#define GetObjectFrameTiles_02031498 target_02031498
#define GetObjectAnimationByte16 target_02031458
#define InitCanvasSurface target_01ff82f0
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern u8 target_02205520[];
void LoadTwoResources(u8 *), FreeHeapLocked(u8 *), ClearAndInitRecord_0202e7c0(u8 *),
    LoadFile(u8 *, u8 *), LoadAndValidateSaveRecord(u8 *, int, int),
    WritePackedTileRegion(u8 *, u8 *);
u8 *AllocWithFlags(int, int), *GetObjectFrameTiles_02031498(u8 *, int, int, int);
int GetObjectAnimationByte16(u8 *, int, int);
void InitCanvasSurface(u8 *, int, int);
}
extern "C" void
LoadGraphicsSelectionFrame(u8 *editor, u8 *source, int group,
                                              int slot, int frame) {
  LoadTwoResources(target_02205520);
  if (*(u8 **)(editor + 0x23e58)) {
    FreeHeapLocked(*(u8 **)(editor + 0x23e58));
    *(u8 **)(editor + 0x23e58) = 0;
  }
  *(u8 **)(editor + 0x23e58) = AllocWithFlags(65536, 1);
  ClearAndInitRecord_0202e7c0(*(u8 **)(editor + 0x23e58));
  LoadFile(source, *(u8 **)(editor + 0x23e58));
  LoadAndValidateSaveRecord(*(u8 **)(editor + 0x23e58), 0, 0);
  GetObjectAnimationByte16(*(u8 **)(editor + 0x23e58), group, slot);
  *(short *)(editor + 0x1d954) = 1;
  InitCanvasSurface(editor + 0x1d940, 2, 2);
  WritePackedTileRegion(editor + 0x1d940, GetObjectFrameTiles_02031498(*(u8 **)(editor + 0x23e58),
                                                    group, slot, frame));
}
