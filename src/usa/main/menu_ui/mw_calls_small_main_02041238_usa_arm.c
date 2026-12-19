/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCreationCase main_02041238_usa_call
#define DrawGameCase target_02040f98
#define DrawRecordCase target_02041068
#define DrawComicCase target_020411f4
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

void DrawGameCase(CreationCase *box, void *header, int dateSource, char otherTiles);
void DrawRecordCase(CreationCase *box, void *header, int dateSource);
void DrawComicCase(CreationCase *box, void *header, int dateSource);

/* Draws the package of a creation of `kind` from its header: a game's case,
 * a record's sleeve or a comic's cover. `otherTiles` is
 * CreationCase.unknown1C5, for games only. */
void DrawCreationCase(CreationCase *box, int kind, void *header, int dateSource, char otherTiles) {
    switch (kind) {
    case SAVE_KIND_GAME:
        DrawGameCase(box, header, dateSource, otherTiles);
        break;
    case SAVE_KIND_RECORD:
        DrawRecordCase(box, header, dateSource);
        break;
    case SAVE_KIND_COMIC:
        DrawComicCase(box, header, dateSource);
        break;
    }
}
