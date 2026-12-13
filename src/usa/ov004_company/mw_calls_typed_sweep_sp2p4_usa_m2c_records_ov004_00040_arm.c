/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpLessonRoom ov004_021e5084_usa_m2c_records_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimateLessonButtons target_021e4f64
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/company.h"

void SetControlVisibility(void *, s32);
void MoveControlToControl(void *, void *);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimateLessonButtons(void *, s32);

#define LESSON_SPRITE(scene, index) (&(scene)->lessonSprites[index])

/* Sets up the game lesson room with `lesson` selected: lessons 1 and 2 are
 * hidden and their buttons blanked (animation -1) while they have no
 * progress; the cursor goes to the first lesson with steps left (progress
 * 1-6, 1-8, 1-8) or is hidden; then the selected button is animated. */
void SetUpLessonRoom(CompanyScene *scene, u8 lesson) {
    u8 progress0;
    u8 progress1;
    u8 progress2;

    if (scene->lessonProgress[1] == 0) {
        SetControlVisibility(LESSON_SPRITE(scene, COMPANY_LESSON_SPOT + 1), 0);
        SetControlVisibility(LESSON_SPRITE(scene, COMPANY_LESSON_SPOT + 2), 0);
        SetControlVisibility(LESSON_SPRITE(scene, COMPANY_LESSON_SHOWN + 1), 0);
        SetControlVisibility(LESSON_SPRITE(scene, COMPANY_LESSON_SHOWN + 2), 0);
        ActivateButtonAndPlaySound(scene, LESSON_SPRITE(scene, COMPANY_LESSON_BUTTON + 1), 0U, -1, 0);
        ActivateButtonAndPlaySound(scene, LESSON_SPRITE(scene, COMPANY_LESSON_BUTTON + 2), 0U, -1, 0);
    } else if (scene->lessonProgress[2] == 0) {
        SetControlVisibility(LESSON_SPRITE(scene, COMPANY_LESSON_SPOT + 2), 0);
        SetControlVisibility(LESSON_SPRITE(scene, COMPANY_LESSON_SHOWN + 2), 0);
        ActivateButtonAndPlaySound(scene, LESSON_SPRITE(scene, COMPANY_LESSON_BUTTON + 2), 0U, -1, 0);
    }
    progress0 = scene->lessonProgress[0];
    if ((progress0 != 0) && ((u32) progress0 < COMPANY_LESSON_0_STEPS + 1)) {
        MoveControlToControl(LESSON_SPRITE(scene, COMPANY_LESSON_CURSOR), LESSON_SPRITE(scene, COMPANY_LESSON_SPOT + 0));
    } else {
        progress1 = scene->lessonProgress[1];
        if ((progress1 != 0) && ((u32) progress1 < COMPANY_LESSON_1_STEPS + 1)) {
            MoveControlToControl(LESSON_SPRITE(scene, COMPANY_LESSON_CURSOR), LESSON_SPRITE(scene, COMPANY_LESSON_SPOT + 1));
        } else {
            progress2 = scene->lessonProgress[2];
            if ((progress2 != 0) && ((u32) progress2 < COMPANY_LESSON_2_STEPS + 1)) {
                MoveControlToControl(LESSON_SPRITE(scene, COMPANY_LESSON_CURSOR), LESSON_SPRITE(scene, COMPANY_LESSON_SPOT + 2));
            } else {
                SetControlVisibility(LESSON_SPRITE(scene, COMPANY_LESSON_CURSOR), 0);
            }
        }
    }
    AnimateLessonButtons(scene, (s32) lesson);
}
