/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelObjectName ov017_021fbfd0_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuObject target_021a2c64
#define ShowControlWithParams target_02012198
#define DeleteObjectArt target_02030328
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsMenuObject;                /* object chosen on the object screen */
extern GraphicsCallback target_02205524[]; /* the object screen's callback table */
extern u8 target_020ca010[];               /* passed to ResetMenuSoundState */
extern int ResetMenuSoundState(), ShowControlWithParams(), DeleteObjectArt();

#define CALLBACK_LEAVE_SCENE 38 /* MarkField10Dirty_021fd0d4: SetSceneDirtyFlag */

/* Cancel callback of the object name editor (table entry 40, set by
 * RestoreGraphicsEditorPositions): deletes the object being created,
 * starts the screen fade with MarkField10Dirty_021fd0d4 (which leaves the
 * scene) at its end and calls ResetMenuSoundState(020ca010, 16), probably
 * fading the music out. */
void CancelObjectName(GraphicsObjectMenu *menu, void *editor) {
    GraphicsCallback callback;
    DeleteObjectArt(gSaveManagerHigh.game, gGraphicsMenuObject);
    ShowControlWithParams(menu->fadeControl, 2, 16, 1, 1);
    callback.function = target_02205524[CALLBACK_LEAVE_SCENE].function;
    callback.thisAdjust = target_02205524[CALLBACK_LEAVE_SCENE].thisAdjust - 0x70;
    menu->fadeCallback = callback;
    ResetMenuSoundState(target_020ca010, 16);
}
