/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySelectionRectangle ov017_021f1ba0_usa_ApplySelectionRectangle
#define gMessageBank target_021a2760
#define GetGraphicsToolPaletteOffset target_021f5de8
#define GetMessageString target_0200c3cc
#define SaveCanvasUndoSnapshot target_021f1a80
#define CopyCanvasLayerBuffer target_02012c1c
#define SetSelectionRectBounds target_02013ba0
#define SetPromptTextImmediate target_02039814
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define CheckGraphicsToolRestriction target_021f5f7c
#define NNS_SndHeapLoadState target_0208dd2c
#define IsIdle target_0208dea0
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define ApplyGraphicsSelection target_021f1dd4
#define FillBufferRange target_01ff8398
#define PlayGraphicsEditorChangeSound target_021f3434
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 active : 1, rest : 7;
};
extern "C" {
extern void *target_0219f040;
extern u8 gMessageBank[];
extern int target_021a2c88;
extern MemberCallbackRecord target_02202600[];
int FinishGraphicsToolStep_021f4ea4(u8 *), CheckGraphicsToolRestriction(u8 *), GetGraphicsToolPaletteOffset(u8 *);
u8 *GetMessageString(u8 *, int);
void NNS_SndHeapLoadState(void *, int), IsIdle(int, void *),
    ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    AnimatePromptTextFromTable(u8 *, u8 *, int, int), ApplyGraphicsSelection(u8 *),
    SaveCanvasUndoSnapshot(u8 *), FillBufferRange(u8 *, int), PlayGraphicsEditorChangeSound(u8 *),
    CopyCanvasLayerBuffer(u8 *, u8 *), SetSelectionRectBounds(u8 *, int, int, int, int, int),
    SetPromptTextImmediate(u8 *, u8 *);
}

extern "C" void ApplySelectionRectangle(u8 *scene) {
  if (*(int *)(scene + 0x1cd94) == 5) {
    for (int i = 0; i < 4; i++)
      CopyCanvasLayerBuffer(scene + 0x1ce40 + i * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      scene + 0x1d6c0 + i * 128);
    SaveCanvasUndoSnapshot(scene);
    scene[0x1cda1] = 1;
    SetSelectionRectBounds(scene + 0x1ce40 + target_021a2c88 * 256 +
                        *(int *)(scene + 0x1dd40) * 128,
                    *(int *)(scene + 0x1dda0), *(int *)(scene + 0x1dda4),
                    *(int *)(scene + 0x1dda8), *(int *)(scene + 0x1ddac),
                    GetGraphicsToolPaletteOffset(scene));
    MemberCallbackRecord cb = target_02202600[108];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x94) = cb;
    ((Flags *)(scene + 23140))->active = 1;
    ((Flags *)(scene + 23512))->active = 1;
    ((Flags *)(scene + 38900))->active = 0;
    ((Flags *)(scene + 39268))->active = 0;
    ((Flags *)(scene + 39636))->active = 0;
    ((Flags *)(scene + 40004))->active = 0;
    ((Flags *)(scene + 40372))->active = 0;
    *(int *)(scene + 0x1cd94) = 7;
    SetPromptTextImmediate(scene, GetMessageString(gMessageBank, 0xf0068));
  }
}
