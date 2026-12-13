/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundEditorPanelFlags_021e6f48 ov018_021e6f48_usa_cache_types
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* Sets bit 7 of a flags byte (offset 0x20 in each control) to `on`. The
 * shifts are the matched translation's; they move bit 0 of `on` to bit 7. */
#define SET_BIT7(flags, on) ((flags) = (((flags) & ~0x80u) | (((on) << 0x1fu) >> 0x18u)))

/* Sets or clears bit 7 of the flags of the editor's panel controls (the
 * tool group, group2CA4, list3074, list43FC, the sound panel list and the
 * list controls at 0x21C0C and 0x21CD4); bit 7 is probably "hidden". */
void SetSoundEditorPanelFlags_021e6f48(NoteEditor *editor, unsigned int on) {
    SET_BIT7(editor->toolGroup.flags, on);
    SET_BIT7(editor->group2CA4.flags, on);
    SET_BIT7(editor->list3074.flags, on);
    SET_BIT7(editor->list43FC.flags, on);
    SET_BIT7(editor->panelList.flags, on);
    SET_BIT7(editor->listControl21C0C[0x20], on);
    SET_BIT7(editor->listControl21CD4[0x20], on);
}
