/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyGraphicsSelection ov017_021f1dd4_usa_ApplyGraphicsSelection
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define SetPromptTextFromTable target_02037cb4
#define PlayGraphicsEditorChangeSound target_021f3434
#define RestoreGraphicsSelectionLayers target_021f1f6c
#define SwapGraphicsEditorBuffers target_021f1b04
#define BlitCanvasBrush target_0201308c
#define SetWidgetPositionX target_0200f5e0
#define PlaySoundEffect target_02005ba4
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsMenuObjects target_021f3ae8
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 active : 1, rest : 7;
};
extern "C" {
extern u8 target_021a2760[];
extern int target_021a2c88;
u8 *GetMessageString(u8 *, int);
void SetPromptTextImmediate(u8 *, u8 *), SetPromptTextFromTable(u8 *, u8 *, int),
    PlayGraphicsEditorChangeSound(u8 *), RestoreGraphicsSelectionLayers(u8 *), SwapGraphicsEditorBuffers(u8 *),
    BlitCanvasBrush(u8 *, int, int), SetWidgetPositionX(u8 *, int),
    PlaySoundEffect(u8 *, int), CopyCanvasLayerBuffer(u8 *, u8 *),
    GetSpriteTileOffsetForEngine(u8 *), UpdateFrameIndicator(u8 *), UpdateGraphicsMenuObjects(u8 *, int);
}
static inline int minCoordinate(int a, int b) { return a <= b ? a : b; }
static inline int minCoordint(int a, int b) { return a <= b ? a : b; }
extern "C" void ApplyGraphicsSelection(u8 *scene) {
  if (*(int *)(scene + 0x1cd94) != 5)
    return;
  if (!scene[0x1cdab]) {
    RestoreGraphicsSelectionLayers(scene);
    return;
  }
  scene[0x1cd9e] = 1;
  SwapGraphicsEditorBuffers(scene);
  BlitCanvasBrush(
      scene + 0x1ce40 + target_021a2c88 * 256 + *(int *)(scene + 0x1dd40) * 128,
      *(int *)(scene + 0x1ddcc) +
          minCoordinate(*(int *)(scene + 0x1dda0), *(int *)(scene + 0x1dda8)) +
          ((unsigned)*(unsigned short *)(scene + 0x1de50) >> 1),
      *(int *)(scene + 0x1ddd0) +
          minCoordinate(*(int *)(scene + 0x1dda4), *(int *)(scene + 0x1ddac)) +
          ((unsigned)*(unsigned short *)(scene + 0x1de52) >> 1));
  SetPromptTextImmediate(scene, GetMessageString(target_021a2760, 0xf0067));
  SetPromptTextFromTable(scene, scene + 0x3814, 0);
  PlayGraphicsEditorChangeSound(scene);
  ((Flags *)(scene + 23140))->active = 1;
  ((Flags *)(scene + 23512))->active = 1;
  ((Flags *)(scene + 38900))->active = 0;
  ((Flags *)(scene + 39268))->active = 0;
  ((Flags *)(scene + 39636))->active = 0;
  ((Flags *)(scene + 40004))->active = 0;
  ((Flags *)(scene + 40372))->active = 0;
  SetWidgetPositionX(scene + 0xb318, 32);
  ((Flags *)(scene + 45892))->active = 1;
  *(int *)(scene + 0x1cd94) = 7;
  PlaySoundEffect(scene + 0x2b64, 8);
}
