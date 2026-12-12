/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameObjectNameTaken main_0203187c_usa_flowtables
#define IsObjectSlotUsed target_02030964
#define strcmp target_020ab570
/* NAMES END */
#include "wwdiy/microgame_engine.h"

int IsObjectSlotUsed(u8 *game, int object);
int strcmp(const char *a, const char *b);

/* SavedObject.name of `object`. The retail code adds object * 0x88 to the
 * name's address in the first record; ((SavedObject *)(game +
 * GAME_OBJECT_RECORDS))[object].name compiles differently. */
#define OBJECT_NAME(game, object) \
    ((const char *)((object) * GAME_OBJECT_RECORD_SIZE + \
                    ((game) + GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, name))))

/* Returns 1 when a used object other than `except` already has the name
 * `name` (SavedObject.name), else 0. */
int IsMicrogameObjectNameTaken(u8 *game, const char *name, int except) {
    int object;

    object = 0;
    while (object < MICROGAME_OBJECTS) {
        if (object != except && IsObjectSlotUsed(game, object) != 0 &&
            strcmp(OBJECT_NAME(game, object), name) == 0) {
            return 1;
        }
        object += 1;
    }
    return 0;
}
