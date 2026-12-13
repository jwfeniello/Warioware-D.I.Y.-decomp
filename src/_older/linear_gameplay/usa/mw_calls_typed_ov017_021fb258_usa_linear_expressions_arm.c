/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameCopyOrResize ov017_021fb258_usa_linear_expressions
#define GetObjectSize target_02030fec
#define gSaveWriteRecord target_021cb850
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsSelectorObject target_021a2ba4
#define OpenFrameCopyGrid target_021fa038
#define OpenFrameResizeScreen target_021fa688
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s32 GetObjectSize(u8 *, s32); /* object size 0-3 */
extern u8 gSaveWriteRecord[]; /* the current game: GraphicsAppState.game of 021cad24 */
extern s32 gGraphicsMenuObject; /* object chosen on the object screen (the copy destination) */
extern s32 gGraphicsSelectorObject; /* object of the animation selector (the copy source) */
extern void OpenFrameCopyGrid(GraphicsObjectMenu *);
extern void OpenFrameResizeScreen(GraphicsObjectMenu *);

/* The game pointer, read through its address cast to an integer: read
 * through a pointer variable or a u8 * array the address is loaded twice
 * (compiles differently). */
#define CURRENT_GAME (*(u8 **)((u32)gSaveWriteRecord))

/* "Back" action of the copy prompt (table entry 27): returns to the frame
 * copy grid when both objects have the same size, else to the frame
 * resize screen. */
void OpenFrameCopyOrResize(GraphicsObjectMenu *menu) {
    s32 destSize;
    s32 sourceSize;
    destSize = GetObjectSize(CURRENT_GAME, gGraphicsMenuObject);
    sourceSize = GetObjectSize(CURRENT_GAME, gGraphicsSelectorObject);
    if (destSize == sourceSize) {
        OpenFrameCopyGrid(menu);
        return;
    }
    OpenFrameResizeScreen(menu);
}
