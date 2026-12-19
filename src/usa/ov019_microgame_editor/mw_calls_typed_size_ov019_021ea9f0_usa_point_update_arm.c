/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideEditorHintAfterTimeout ov019_021ea9f0_usa_point_update
#define gMicrogameEditorCallbacks target_0220b5e0
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gMicrogameEditorCallbacks[];   /* the editor's member callbacks */
extern u8 target_021a0b20[];               /* a tile layer, probably on the sub screen */
void CopyTilemapRectangle(u8 *, s32, s32, u32, u32, void *, s32, s32);
void SetControlVisibility(EditorPanel *, s32);

/* Preview step run from panelF7E8's onUpdate: after 120 ticks (20.12)
 * shows tilemaps[3] in the 24 x 16 tile area at (4, 7) of the layer,
 * hides panelF7E8, resets its time and sets its onUpdate to callback 35
 * (this adjustment reduced by 0x70). */
void HideEditorHintAfterTimeout(MicrogameEditor *editor) {
    if (editor->panelF7E8.time >= 0x78000) {
        CopyTilemapRectangle(target_021a0b20, 4, 7, 0x18U, 0x10, editor->tilemaps[3], 0, 0);
        SetControlVisibility(&editor->panelF7E8, 0);
        editor->panelF7E8.time = 0;
        {
            struct Point { s32 x, y; } point;
            point.x = gMicrogameEditorCallbacks[35].words[0];
            point.y = gMicrogameEditorCallbacks[35].words[1] - 0x70;
            *(struct Point *)&editor->panelF7E8.onUpdate = point;
        }
    }
}
