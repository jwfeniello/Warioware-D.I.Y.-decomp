/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PasteSelectedGraphicsFrame ov017_021ec6c8_usa_PasteSelectedGraphicsFrame
#define GetObjectFrameTiles_02031498 target_02031498
#define GetGraphicsToolPaletteOffset target_021f5de8
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowControlWithParams target_02012198
#define CommitCanvasRectFill target_021f1d0c
#define SaveCanvasUndoSnapshot target_021f1a80
#define WritePackedTileRegion target_01ff8bc4
#define CopyCanvasLayerBuffer target_02012c1c
#define FillCanvasRectangle target_02013a84
#define PlayGraphicsEditorChangeSound target_021f3434
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c8c, target_021a2c88, target_021a2bcc;
extern MemberCallbackRecord target_02202600[];
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
int GetGraphicsToolPaletteOffset(u8 *);
void PlaySoundEffect(u8 *, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int), CommitCanvasRectFill(u8 *),
    SaveCanvasUndoSnapshot(u8 *), WritePackedTileRegion(u8 *, u8 *),
    CopyCanvasLayerBuffer(u8 *, u8 *), FillCanvasRectangle(u8 *, int, int, int, int, int),
    PlayGraphicsEditorChangeSound(u8 *);
}

extern "C" void PasteSelectedGraphicsFrame(u8 *s,
                                                              u8 *button) {
  if (target_021a2c8c == (*(int *)(s + 0x1cdbc)) &&
      target_021a2c88 == (*(int *)(s + 0x1cdc0))) {
    PlaySoundEffect(s + 0x2b64, 3);
    return;
  }
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  ShowControlWithParams(s + 0x1be28, 2, 16, 16, 1);
  MemberCallbackRecord cb = target_02202600[73];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x1bedc) = cb;
  CommitCanvasRectFill(s);
  SaveCanvasUndoSnapshot(s);
  if (!(target_021a2c8c == (*(int *)(s + 0x1cdbc)) &&
        target_021a2c88 == (*(int *)(s + 0x1cdc0)))) {
    WritePackedTileRegion(
        (s + 0x1ce40 + (target_021a2c88) * 256 + (*(int *)(s + 0x1dd40)) * 128),
        GetObjectFrameTiles_02031498(*(u8 **)(target_021cad24 + 0xb2c), target_021a2bcc,
                        (*(int *)(s + 0x1cdbc)), (*(int *)(s + 0x1cdc0))));
    CopyCanvasLayerBuffer(s + 0x1d6c0 + target_021a2c88 * 128,
                    (s + 0x1ce40 + (target_021a2c88) * 256 +
                     (*(int *)(s + 0x1dd40)) * 128));
    if ((*(int *)(s + 0x1cd94)) == 5 && *(short *)(s + 0x5a26) == 1)
      FillCanvasRectangle((s + 0x1ce40 + ((*(int *)(s + 0x1ddb0))) * 256 +
                       (*(int *)(s + 0x1dd40)) * 128),
                      (*(int *)(s + 0x1ddb4)), (*(int *)(s + 0x1ddb8)),
                      (*(int *)(s + 0x1ddbc)), (*(int *)(s + 0x1ddc0)),
                      GetGraphicsToolPaletteOffset(s));
  }
  PlayGraphicsEditorChangeSound(s);
}
