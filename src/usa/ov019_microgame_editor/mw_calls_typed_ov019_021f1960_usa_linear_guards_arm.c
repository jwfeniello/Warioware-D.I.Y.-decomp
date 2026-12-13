/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectSlotPreview ov019_021f1960_usa_linear_guards
#define gSaveWriteRecord target_021cb850
#define CopyCanvasToVram target_01ff8724
#define DrawObjectArtIcon target_0202cce8
#define GetSpriteTileNumber target_0200aa84
#define IsObjectSlotUsed target_02030964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern s32 GetSpriteTileNumber(void *);
extern s32 IsObjectSlotUsed(s32 game, s32 object);
extern u8 gSaveWriteRecord[];  /* CurrentGame: pointer to the game being edited */
extern void CopyCanvasToVram(CanvasSurface *, s32 vramTarget, s32 offset);
extern void DrawObjectArtIcon(s32 game, CanvasSurface *, s32 object, s32 art);

/* VRAM targets (wwdiy/canvas.h): the OBJ tiles of either engine. */
#define MAIN_OBJ (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)

/* If `object` exists, draws the 16 x 16 icon of its art `art` into
 * `image` (DrawObjectArtIcon) and copies it to the tiles of
 * `button`'s sprite: on the main engine when the button's vramTarget has
 * GRAPHICS_MAIN_ENGINE, otherwise on the sub engine. */
void DrawObjectSlotPreview(MicrogameEditor *editor, CanvasSurface *image, s32 object, s32 art, EditorControl *button) {
    /* The address is kept in a register and read before each call;
     * reading gSaveWriteRecord directly loads the address twice. */
    s32 *game = (s32 *)gSaveWriteRecord;
    s32 tile;
    if ((u32)IsObjectSlotUsed(*game, object) == 0) {
        return;
    }
    DrawObjectArtIcon(*game, image, object, art);
    tile = GetSpriteTileNumber(button->image);
    if ((button->vramTarget & GRAPHICS_MAIN_ENGINE) != 0) {
        CopyCanvasToVram(image, MAIN_OBJ, tile << 7);
        return;
    }
    CopyCanvasToVram(image, SUB_OBJ, tile << 7);
}
