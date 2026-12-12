/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAllObjectSlotPreviews ov019_021f18cc_usa_m2c_sweep_sp2p4_frame_2c_s
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define gSaveManagerHigh target_021cad24
#define FindObjectSlotIndex target_02030f50
#define DrawObjectSlotPreview target_021f1960
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

M2C_UNK ConstructImageBuffer();
M2C_UNK DestructImageBuffer();
M2C_UNK InitCanvasSurface();
M2C_UNK FillCanvas();
extern M2C_UNK gSaveManagerHigh;
void * FindObjectSlotIndex();
void DrawObjectSlotPreview();

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))

/* Draws the preview of each of the 15 object slots into object button
 * 1 + slot, using a cleared 4 x 4 scratch image. */
void DrawAllObjectSlotPreviews(MicrogameEditor *editor) {
    struct {
        M2C_UNK start;
        u8 rest[36];
    } scratch;   /* a 0x28-byte image buffer */

    s32 slot;

    ConstructImageBuffer(&scratch.start);
    InitCanvasSurface(&scratch.start, 4, 4);
    FillCanvas(&scratch.start, 0);
    slot = 0;
    do {
        DrawObjectSlotPreview(editor, &scratch.start, slot, FindObjectSlotIndex(EDITED_GAME, slot), &editor->objectButtons[slot + 1]);
        slot += 1;
    } while (slot < EDITOR_OBJECTS);
    DestructImageBuffer(&scratch.start);
}
