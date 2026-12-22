typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"

extern u8 gSaveWriteRecord[]; /* the current game: GraphicsAppState.game of 021cad24 */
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
