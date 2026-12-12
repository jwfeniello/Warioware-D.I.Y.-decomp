/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreGraphicsSelectionLayers ov017_021f1f6c_usa_RestoreGraphicsSelectionLayers
#define CopyCanvasLayerBuffer target_02012c1c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define PlaySoundEffect target_02005ba4
#define GetSpriteTileOffsetForEngine target_020168f8
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsMenuObjects target_021f3ae8
#define SetPromptTextFromTable target_02037cb4
#define PlayGraphicsEditorChangeSound target_021f3434
#define SwapGraphicsEditorBuffers target_021f1b04
#define BlitCanvasBrush target_0201308c
#define SetWidgetPositionX target_0200f5e0
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 active : 1, rest : 7;
};
extern "C" {
extern u8 gMessageBank[];
extern int target_021a2c88;
u8 *GetMessageString(u8 *, int);
void SetPromptTextImmediate(u8 *, u8 *), SetPromptTextFromTable(u8 *, u8 *, int),
    PlayGraphicsEditorChangeSound(u8 *), target_021f1f6c(u8 *), SwapGraphicsEditorBuffers(u8 *),
    BlitCanvasBrush(u8 *, int, int), SetWidgetPositionX(u8 *, int),
    PlaySoundEffect(u8 *, int), CopyCanvasLayerBuffer(u8 *, u8 *),
    GetSpriteTileOffsetForEngine(u8 *), UpdateFrameIndicator(u8 *), UpdateGraphicsMenuObjects(u8 *, int);
}

extern "C" void RestoreGraphicsSelectionLayers(u8 *scene) {
  if (*(int *)(scene + 0x1cd94) != 5)
    return;
  scene[0x1cd9e] = 1;
  scene[0x1cdab] = 0;
  SetPromptTextImmediate(scene, GetMessageString(gMessageBank, 0xf0066));
  for (int i = 0; i < 4; i++) {
    u8 *work = scene + 0x1ce40 + i * 256;
    CopyCanvasLayerBuffer(work + *(int *)(scene + 0x1dd40) * 128,
                    scene + 0x1d6c0 + i * 128);
    CopyCanvasLayerBuffer(scene + 0x1d440 + i * 128,
                    work + *(int *)(scene + 0x1dd40) * 128);
    GetSpriteTileOffsetForEngine(scene + 0x1ce04 + i * 12);
  }
  UpdateFrameIndicator(scene);
  UpdateGraphicsMenuObjects(scene, 0);
  ((Flags *)(scene + 23140))->active = 1;
  ((Flags *)(scene + 23512))->active = 1;
  ((Flags *)(scene + 38900))->active = 0;
  ((Flags *)(scene + 39268))->active = 0;
  ((Flags *)(scene + 39636))->active = 0;
  ((Flags *)(scene + 40004))->active = 0;
  ((Flags *)(scene + 40372))->active = 0;
  ((Flags *)(scene + 45892))->active = 1;
  *(int *)(scene + 0x1cd94) = 7;
  PlaySoundEffect(scene + 0x2b64, 6);
}
