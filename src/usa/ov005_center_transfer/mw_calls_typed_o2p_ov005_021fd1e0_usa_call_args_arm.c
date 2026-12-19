/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TurnCase ov005_021fd1e0_usa_call_args
#define GetKindIndex target_0220247c
#define ShowButtonStateAndPlaySound target_02037bd4
#define ShowCaseSide target_021fd248
/* NAMES END */
#include "wwdiy/center_exchange.h"
int GetKindIndex(int kind);
void ShowButtonStateAndPlaySound(void *, void *button, unsigned char, int animation, int);
void ShowCaseSide(CenterScene *, int);

/* The button beside the shelf's title (titleSprites[1] and [2]): turns the
 * case on the top screen over, to its back with the sales chart, or to the
 * front again. */
void TurnCase(CenterScene *scene, unsigned int *button) {
    int last;
    int animation;
    unsigned char turned;

    if (scene->caseTurned != 0) {
        animation = 3;
    } else {
        animation = 1;
    }
    last = 0;
    ShowButtonStateAndPlaySound(scene, button, 0U, animation, last);
    if (scene->caseTurned == 0) {
        turned = 1;
    } else {
        turned = 0;
    }
    scene->caseTurned = turned;
    GetKindIndex(scene->previewKind);
    ShowCaseSide(scene, 0);
}
