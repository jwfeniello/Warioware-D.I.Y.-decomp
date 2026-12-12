/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitGraphicsEditorLayer ov017_021e76b4_usa_CommitGraphicsEditorLayer
#define CopyCanvasLayerBuffer target_02012c1c
#define GetEntryAt target_0201168c
#define SetPromptTextFromTable target_02037cb4
#define FillCanvasRectangle target_02013a84
#define GetSpriteTileOffsetForEngine target_020168f8
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
#define GetGraphicsToolPaletteOffset target_021f5de8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
u8 *GetEntryAt(u8 *, int);
void SetPromptTextFromTable(u8 *, u8 *, int), CopyCanvasLayerBuffer(u8 *, u8 *),
    FillCanvasRectangle(u8 *, int, int, int, int, int), GetSpriteTileOffsetForEngine(u8 *),
    PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
int GetGraphicsToolPaletteOffset(u8 *);
}

extern "C" void CommitGraphicsEditorLayer(u8 *scene) {
  SetPromptTextFromTable(
      scene, GetEntryAt(scene + 0x5950, *(short *)(scene + 0x5a26)), 0);
  if (*(int *)(scene + 0x1cd94) == 5) {
    scene[0x1cd9e] = 1;
    for (int i = 0; i < 4; i++)
      CopyCanvasLayerBuffer(scene + 0x1ce40 + i * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      scene + 0x1d6c0 + i * 128);
    if (*(short *)(scene + 0x5a26) == 1)
      FillCanvasRectangle(scene + 0x1ce40 + *(int *)(scene + 0x1ddb0) * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      *(int *)(scene + 0x1ddb4), *(int *)(scene + 0x1ddb8),
                      *(int *)(scene + 0x1ddbc), *(int *)(scene + 0x1ddc0),
                      GetGraphicsToolPaletteOffset(scene));
    int i = *(int *)(scene + 0x1ddb0);
    CopyCanvasLayerBuffer(scene + 0x1d440 + i * 128,
                    scene + 0x1ce40 + i * 256 +
                        *(int *)(scene + 0x1dd40) * 128);
    GetSpriteTileOffsetForEngine(scene + 0x1ce04 + *(int *)(scene + 0x1ddb0) * 12);
  }
  PlaySoundEffect(scene + 0x2b64, 5);
  ResetEditorIdleTimer(scene);
}
