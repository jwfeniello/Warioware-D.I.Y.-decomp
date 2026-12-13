/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetGraphicsEditorControlsFlag ov017_021ec958_usa_cache_types
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Writes bit 0 of value into bit 7 of a control's flags byte (+0x20). */
#define SET_FLAG7(flags, value) ((flags) = (((flags) & ~0x80u) | (((value) << 0x1fu) >> 0x18u)))

/* Writes bit 7 of the flags byte (+0x20) of the paint screen's controls:
 * the tool, option, colour and page groups, the main buttons, the frame
 * panel and the canvas control. Meaning of the bit not known. */
void SetGraphicsEditorControlsFlag(GraphicsEditor *editor, unsigned int value) {
    SET_FLAG7(editor->toolGroup.flags20, value);
    SET_FLAG7(editor->shapeGroup.flags20, value);
    SET_FLAG7(editor->stampCategoryGroup.flags20, value);
    SET_FLAG7(editor->textOptionGroup.flags20, value);
    SET_FLAG7(editor->selectionOptionGroup.flags20, value);
    SET_FLAG7(editor->tool9OptionGroup.flags20, value);
    SET_FLAG7(editor->buttonList.flags20, value);
    SET_FLAG7(editor->frameList.flags20, value);
    SET_FLAG7(editor->colorGroup.flags20, value);
    SET_FLAG7(editor->pageItemGroup.flags20, value);
    SET_FLAG7(editor->canvasControl.flags20, value);
}
