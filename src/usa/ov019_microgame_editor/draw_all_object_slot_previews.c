typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

void ConstructImageBuffer();
void DestructImageBuffer();
void InitCanvasSurface();
void FillCanvas();
extern u8 gSaveManagerHigh[];
void * FindFirstObjectArt();
void DrawObjectSlotPreview();

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(s32 *)((u8 *)gSaveManagerHigh + 0xB2C))

/* Draws the preview of each of the 15 object slots into object button
 * 1 + slot, using a cleared 4 x 4 scratch image. */
void DrawAllObjectSlotPreviews(MicrogameEditor *editor) {
    struct {
        s32 start;
        u8 rest[36];
    } scratch;   /* a 0x28-byte image buffer */

    s32 slot;

    ConstructImageBuffer(&scratch.start);
    InitCanvasSurface(&scratch.start, 4, 4);
    FillCanvas(&scratch.start, 0);
    slot = 0;
    do {
        DrawObjectSlotPreview(editor, &scratch.start, slot, FindFirstObjectArt(EDITED_GAME, slot), &editor->objectButtons[slot + 1]);
        slot += 1;
    } while (slot < EDITOR_OBJECTS);
    DestructImageBuffer(&scratch.start);
}
