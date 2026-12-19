/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCaseSide ov005_021fd248_usa_point_update
#define ShowCase target_02201e48
#define gSaveWorkBuffer target_021a5d24
#define DrawCaseBack target_02041490
#define LayoutCaseView target_02041bbc
#define SlideCaseIn target_02042694
#define SetCaseChartMark target_02042c20
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef int s32;
/* Fields that retail reads again each time. */
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((unsigned char *)(base) + (offset)))
#define SHELF_RECORD 0x22BD4           /* scene->shelf.record */
#define SHELF_SELECTED 0x22B84         /* scene->shelf.selected */
extern SceneCallback gCenterSteps;
extern CreationHeader gSaveWorkBuffer;
void DrawCaseBack(void *, void *, void *, s32 slot);
void LayoutCaseView(void *, unsigned int back);
void SlideCaseIn(void *);
void SetCaseChartMark(void *, void *);      /* CreationCase.backSprite2AC */
void ShowCase(void *, s32, s32, unsigned int);

/* Draws the side of the case that caseTurned asks for: the back of the product
 * loaded, with the mark of the week only for the player's own products, or the
 * front again (ShowCase). */
void ShowCaseSide(CenterScene *scene) {
    void *mark;

    if (scene->caseTurned != 0) {
        if (scene->ownShelf != 0) {
            mark = &scene->caseSprites[35];
        } else {
            mark = 0;
        }
        SetCaseChartMark(&scene->packageCase, mark);
        DrawCaseBack(&scene->packageCase, (s32 *) &gSaveWorkBuffer, VOL_FIELD(scene, s32 **, SHELF_RECORD), VOL_FIELD(scene, s32 *, SHELF_SELECTED));
        LayoutCaseView(&scene->packageCase, (unsigned int) scene->caseTurned);
        SlideCaseIn(&scene->packageCase);
        {
            struct Step { s32 function, adjust; } done;
            done.function = VOL_FIELD(&gCenterSteps, s32 *, 188 * 8);           /* OnCaseTurned */
            done.adjust = VOL_FIELD(&gCenterSteps, s32 *, 188 * 8 + 4) - SCENE_CALLBACK_ADJUST;
            *(struct Step *)&(VOL_FIELD(scene, s32 *, 0x22E90)) = done;         /* packageCase.onScroll */
        }
        return;
    }
    ShowCase(scene, 1, 0, 0U);
}
