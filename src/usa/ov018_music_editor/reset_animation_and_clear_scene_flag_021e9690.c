typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern MusicCallback gNoCallback; /* empty callback */

/* Updates the motion timer of `widget`, clears its callbackA4 and clears
 * bit 7 of the editor's flags58. */
void ResetAnimationAndClearSceneFlag_021e9690(NoteEditor *editor, MusicWidget *widget) {
    ClearMotion(widget->motion);
    widget->callbackA4 = gNoCallback;
    editor->flags58 = (u8) (editor->flags58 & ~0x80);
}
