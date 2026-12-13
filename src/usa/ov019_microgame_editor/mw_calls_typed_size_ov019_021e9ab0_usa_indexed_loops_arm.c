/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionObjectSelectionCursor ov019_021e9ab0_usa_indexed_loops
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define CountActiveMicrogameObjects target_020313b4_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 gSaveManagerHigh[];
/* CountActiveMicrogameObjects takes only the game; the second argument is
 * passed as in the retail call (it leaves data_021cad24 in r1). */
s32  CountActiveMicrogameObjects(s32, s32);
void SetEntryAnimation(void *, s32, s32);

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame). */
#define EDITED_GAME (*(s32 *)(gSaveManagerHigh + 0xB2C))
#define ORDER_CURSOR controls23000[1]

/* Places controls23000[1], probably the cursor of the object-order view
 * (panel22F28), at the selected object: finds
 * its place in objectOrder among the active objects, centres the active
 * objects in the 15 places, and puts the cursor (with the animation for
 * its side) on a frame of places: 0-5 along the bottom at y 96, 6 and 7
 * on the corner, 8-14 up the right side at x 112. */
void PositionObjectSelectionCursor(MicrogameEditor *editor) {
    s32 count;
    s32 place;
    s32 i;
    u32 emptyPlaces;

    count = CountActiveMicrogameObjects(EDITED_GAME, (s32) gSaveManagerHigh);
    for (i = 0; i < count; i++) {
        if (editor->object == editor->objectOrder[i]) {
            break;
        }
    }
    emptyPlaces = EDITOR_OBJECTS - count;
    place = i + ((s32) (emptyPlaces + (emptyPlaces >> 0x1F)) >> 1);
    if (place >= 8) {
        SetEntryAnimation(&editor->ORDER_CURSOR, 0, 0);
        editor->ORDER_CURSOR.x = 0x70;
        editor->ORDER_CURSOR.y = (((0xE - place) * 6) + 0x30);
        return;
    }
    if (place == 7) {
        SetEntryAnimation(&editor->ORDER_CURSOR, 0, 1);
        editor->ORDER_CURSOR.x = 0x70;
        editor->ORDER_CURSOR.y = (s16) (((0xD - place) * 6) + 0x30);
        return;
    }
    if (place == 6) {
        SetEntryAnimation(&editor->ORDER_CURSOR, 0, 2);
        editor->ORDER_CURSOR.x = 0x70;
        editor->ORDER_CURSOR.y = (s16) (((0xC - place) * 6) + 0x30);
        return;
    }
    if (place >= 4) {
        SetEntryAnimation(&editor->ORDER_CURSOR, 0, 4);
        editor->ORDER_CURSOR.x = (s16) (((place - 1) * 0xC) + 0x30);
        editor->ORDER_CURSOR.y = 0x60;
        return;
    }
    SetEntryAnimation(&editor->ORDER_CURSOR, 0, 3);
    editor->ORDER_CURSOR.x = (s16) ((place * 0xC) + 0x30);
    editor->ORDER_CURSOR.y = 0x60;
}
