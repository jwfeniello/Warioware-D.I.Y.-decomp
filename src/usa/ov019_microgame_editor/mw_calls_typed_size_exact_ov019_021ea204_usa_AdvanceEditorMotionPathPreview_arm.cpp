/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceEditorMotionPathPreview ov019_021ea204_usa_AdvanceEditorMotionPathPreview
#define gPreviewMoveSteps target_022089dc
#define ClampInt_021ea514 target_021ea514
#define SetMotionOffset target_0200e560
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define SubmitMicrogameObjectPosition target_01ffdcbc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_editor.h"

extern "C" {
/* The SDK's sine/cosine table (probably FX_SinCosTable_): 4096 pairs of
 * (sin, cos) in 4.12, indexed by a 16-bit angle >> 4. */
extern const s16 target_020ba9c0[];
extern s32 gPreviewMoveSteps[];  /* preview step per chosenSpeed, 20.12 */
void ClampInt_021ea514(s32 *p, s32 lo, s32 hi);
void SetMotionOffset(EditorSprite *p, s16 x, s16 y);
u32 ReadRuleBits(u8 *p, int a, int b);
int ClampUnsigned_021e389c(u32 v, int a, int b);
/* probably UpdateMicrogameObjectMotion (steers the object by its motion) */
void target_01ffc2e4(MicrogameRuntime *p, s32 v);
void ApplyMicrogameObjectVelocity(MicrogameRuntime *p, s32 v);
void SubmitMicrogameObjectPosition(MicrogameRuntime *p, s32 object, s32 art, int frame);
}

#define SIN(i) target_020ba9c0[(i) * 2]
#define COS(i) target_020ba9c0[(i) * 2 + 1]
/* The preview sprite moved by previewX/previewY (20.12, whole pixels on
 * screen). */
#define PLACE()                                                                   \
    SetMotionOffset(&editor->spriteF5B8, (s16)(editor->previewX / 4096), (s16)(editor->previewY / 4096))
/* Bit 36 of the action: the direction mode; 2 is "none". */
#define DIRECTION_MODE_BIT 0x24
#define DIRECTION_NONE 2

/* Advances the motion preview of the rule being edited by one step:
 *   39: moves 1.5 pixels in direction `angle` (0-7, eighths of a turn
 *       from 3/4), keeping previewY within +-96;
 *   40: moves by the chosen speed along `angle` (a 16-bit angle), keeping
 *       previewY within +-96; with direction mode "none" it stops once
 *       the sprite's originX reaches (96 - x) x 2;
 *   52: moves the selected object one step in the runtime and draws it
 *       with previewArt;
 *   55: moves by the chosen speed along `angle`, previewX at most 112.
 * States 39, 40 and 55 then place spriteF5B8 at the preview position. */
extern "C" void AdvanceEditorMotionPathPreview(MicrogameEditor *editor)
{
    switch (editor->state.current) {
    case EDITOR_GO_DIRECTION: {
        int i = (u16)(editor->angle * 0x2000 + 0xc000) >> 4;
        editor->previewX += (COS(i) * 0x1800) / 4096;
        editor->previewY += (SIN(i) * 0x1800) / 4096;
        ClampInt_021ea514(&editor->previewY, -0x60000, 0x60000);
        PLACE();
        break;
    }
    case EDITOR_GO_SPEED: {
        u8 *action = (u8 *)&editor->editingRule.actions[editor->actionIndex];
        s32 speed = gPreviewMoveSteps[editor->chosenSpeed];
        if (ClampUnsigned_021e389c(ReadRuleBits(action, DIRECTION_MODE_BIT, 2), 0, 2) == DIRECTION_NONE) {
            if (editor->spriteF5B8.originX >= (0x60 - editor->spriteF5B8.x) * 2)
                return;
        }
        editor->previewX += (speed * COS(editor->angle >> 4)) / 4096;
        editor->previewY += (speed * SIN(editor->angle >> 4)) / 4096;
        ClampInt_021ea514(&editor->previewY, -0x60000, 0x60000);
        PLACE();
        break;
    }
    case EDITOR_ROAM_SPEED:
        target_01ffc2e4(&editor->runtime, editor->object);
        ApplyMicrogameObjectVelocity(&editor->runtime, editor->object);
        SubmitMicrogameObjectPosition(&editor->runtime, editor->object, editor->previewArt, 0);
        break;
    case EDITOR_TARGET_SPEED: {
        s32 speed = gPreviewMoveSteps[editor->chosenSpeed];
        editor->previewX += (speed * COS(editor->angle >> 4)) / 4096;
        editor->previewY += (speed * SIN(editor->angle >> 4)) / 4096;
        if (editor->previewX > 0x70000)
            editor->previewX = 0x70000;
        PLACE();
        break;
    }
    }
}
