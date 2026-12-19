/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnLost ov023_021ea5dc_usa_m2c_abi_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowAshleyFigureStep target_021ed69c
#define ShowAshleySceneryStep target_021ed7c4
#define NextMicrogameRandomValue target_01ff8024
#define gRandom target_01ffe200
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

int SetSpriteAnimationIndex();
int SetControlVisibility();
void ShowAshleyFigureStep();
void ShowAshleySceneryStep();
int NextMicrogameRandomValue();
/* The runtime's unsigned division, declared to return both its results:
 * the quotient in the low word, the remainder in the high one. */
extern unsigned long long target_020b4174_pair();
#define RANDOM_BELOW(n) \
    ((int)(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), n) >> 32))

/* A lost game: shows the score and the books; the book of the lost life
 * burns. Picks what becomes of Ashley's head, one of the three outcomes at
 * random, and starts the inverted picture. */
void AshleyStage_OnLost(AshleyStage *stage) {
    int i;
    SceneSprite *lostBook;

    for (i = 0; i < STAGE_SCORE_DIGITS; i++)
        SetControlVisibility(&stage->scoreDigits[i], 1);
    for (i = 0; i < STAGE_MAX_LIVES; i++)
        SetControlVisibility(&stage->books[i], i < gPlayMaxLives ? 1 : 0);
    lostBook = &stage->books[stage->play.lives];
    SetSpriteAnimationIndex(lostBook->image, ASHLEY_SUB_BOOK_BURNS);
    stage->curse = RANDOM_BELOW(ASHLEY_CURSES);
    stage->red.x = ASHLEY_RED_X;
    stage->red.y = ASHLEY_RED_Y;
    SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
    SetControlVisibility(&stage->red, 1);
    if (stage->curse != ASHLEY_CURSE_NONE) {
        SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_NONE);
        stage->ashleyHead.x = 122;
        stage->ashleyHead.y = 77;
        SetControlVisibility(&stage->ashleyHead, 0);
    }
    ShowAshleySceneryStep(stage, 0, gAshleyLostScenery, ASHLEY_LOST_SCENERY_STEPS);
    ShowAshleyFigureStep(stage, 0, gAshleyLostFigure, ASHLEY_LOST_FIGURE_STEPS);
    STAGE_SET_BG_PRIORITIES();
    stage->soundPlayed = 0;
}
