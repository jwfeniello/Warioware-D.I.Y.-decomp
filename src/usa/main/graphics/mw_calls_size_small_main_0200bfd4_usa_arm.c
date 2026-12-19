/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTaggedTextOptionallyCentered main_0200bfd4_usa_call
#define DrawCenteredTaggedText target_0200bea0
#define DrawOrientedTaggedText target_0200bf04
/* NAMES END */
#include "wwdiy/widget.h"

/* Tag callback of the text drawing: gets the tag's first byte and its info. */
typedef void (*TagCallback)(unsigned short tag, TextTagInfo *info);
int DrawCenteredTaggedText(SceneTextCanvas *canvas, int x, int y, int color, const char *text,
                           TagCallback callback, void *param);
void DrawOrientedTaggedText(SceneTextCanvas *canvas, int x, int y, int color, const char *text,
                            TagCallback callback, void *param);

/* Draws tagged text from x, or centred on x when `centered` is set (the
 * microgame editor's command descriptions). Returns the x the text starts at. */
int DrawTaggedTextOptionallyCentered(SceneTextCanvas *canvas, int x, int y, int color,
                                     const char *text, TagCallback callback, void *param,
                                     char centered) {
    if (centered != 0) {
        return DrawCenteredTaggedText(canvas, x, y, color, text, callback, param);
    }
    DrawOrientedTaggedText(canvas, x, y, color, text, callback, param);
    return x;
}
