/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollOffsetsFromNode_021e9f38 ov019_021e9f38_usa_context
#define SetScrollOffsetsFromNode ov019_021e9d0c_usa_context
#define UpdateIfPastThreshold ov019_021eacf4_usa_context
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_editor.h"

 target_021f9724();
/* data_020c94f4: background layer settings; words 0x1DC/0x1E0 and
 * 0x1F4/0x1F8 are the x/y scroll of the two sub-screen layers. */
extern M2C_UNK target_020c94f4;

/* Scrolls both sub-screen layers so that `anchor` sits at the origin. */
void SetScrollOffsetsFromNode_021e9f38(MicrogameEditor *editor, EditorControl *anchor) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = (s32) (0 - (anchor->x + anchor->originX));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = (s32) (0 - (anchor->y + anchor->originY));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = (s32) (0 - (anchor->x + anchor->originX));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = (s32) (0 - (anchor->y + anchor->originY));
}

/* As SetScrollOffsetsFromNode_021e9f38, with the second layer 24 pixels
 * higher. */
void SetScrollOffsetsFromNode(MicrogameEditor *editor, EditorControl *anchor) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = (s32) (0 - (anchor->x + anchor->originX));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = (s32) (0 - (anchor->y + anchor->originY));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = (s32) (0 - (anchor->x + anchor->originX));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = (s32) (-0x18 - (anchor->y + anchor->originY));
}

/* A control callback (data_0220bb98): calls target_021f9724 once word 0xC of
 * `source` reaches 0x14000 (20.0 in 20.12 fixed point). */
void UpdateIfPastThreshold(MicrogameEditor *editor, void *source) {
    if (M2C_FIELD(source, s32 *, 0xC) < 0x14000) {
        return;
    }
    target_021f9724(editor);
}
