typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"

extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsMenuObject;                /* object chosen on the object screen */
extern GraphicsCallback gObjectMenuCallbacks[]; /* the object screen's callback table */
extern u8 gSound[];               /* passed to StopMusic */
extern int DeleteObjectArt();

#define CALLBACK_LEAVE_SCENE 38 /* MarkField10Dirty_021fd0d4: SetSceneDirtyFlag */

/* Cancel callback of the object name editor (table entry 40, set by
 * RestoreGraphicsEditorPositions): deletes the object being created,
 * starts the screen fade with MarkField10Dirty_021fd0d4 (which leaves the
 * scene) at its end and calls StopMusic(020ca010, 16), probably
 * fading the music out. */
void CancelObjectName(GraphicsObjectMenu *menu, void *editor) {
    GraphicsCallback callback;
    DeleteObjectArt(gSaveManagerHigh.game, gGraphicsMenuObject);
    StartDisplayFade(menu->fadeControl, 2, 16, 1, 1);
    callback.function = gObjectMenuCallbacks[CALLBACK_LEAVE_SCENE].function;
    callback.thisAdjust = gObjectMenuCallbacks[CALLBACK_LEAVE_SCENE].thisAdjust - 0x70;
    menu->fadeCallback = callback;
    StopMusic(gSound, 16);
}
