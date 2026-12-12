/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectAnimationNameTaken main_020318e8_usa_flowtables
#define HasObjectAnimationFrames target_0203099c
#define strcmp target_020ab570
/* NAMES END */
#include "wwdiy/microgame_engine.h"

int HasObjectAnimationFrames(u8 *game, int object, int art);
int strcmp(const char *a, const char *b);

/* SavedArt.name of art `art` of `object`, addressed in the retail order:
 * art * 0x1c + (object * 0x88 + (address of the first art's name)). The
 * struct form ((SavedObject *)...)[object].arts[art].name compiles
 * differently. */
#define ART_NAME(game, object, art) \
    ((const char *)((art) * sizeof(SavedArt) + \
                    ((object) * GAME_OBJECT_RECORD_SIZE + \
                     ((game) + GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, arts) + \
                      OFFSET_OF(SavedArt, name)))))

/* Returns 1 when an art of `object` other than `except` that has frames
 * already has the name `name` (SavedArt.name), else 0. */
int IsObjectAnimationNameTaken(u8 *game, const char *name, int object, int except) {
    int art;

    for (art = 0; art < MICROGAME_ARTS; art += 1) {
        if (art != except && HasObjectAnimationFrames(game, object, art) != 0 &&
            strcmp(ART_NAME(game, object, art), name) == 0) {
            return 1;
        }
    }
    return 0;
}
