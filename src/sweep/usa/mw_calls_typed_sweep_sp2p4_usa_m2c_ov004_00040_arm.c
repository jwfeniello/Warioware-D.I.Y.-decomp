/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateLessonButtons ov004_021e4f64_usa_m2c_sweep_sp2p4_byte
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void UpdateAnimationTimer();
void PushControlAnimationKeyframe();
void SetWidgetPosition();

/* Animates the selected game lesson's button (keyframe 3) and stops the
 * other two, putting them back at their rest position. */
void AnimateLessonButtons(CompanyScene *scene, s32 lesson) {
    switch (lesson) {
    case 0:
        PushControlAnimationKeyframe(scene->lessonSprites[COMPANY_LESSON_BUTTON + 0].motion, 3);
        UpdateAnimationTimer(scene->lessonSprites[COMPANY_LESSON_BUTTON + 1].motion);
        SetWidgetPosition(&scene->lessonSprites[COMPANY_LESSON_BUTTON + 1], 0, 0);
        UpdateAnimationTimer(scene->lessonSprites[COMPANY_LESSON_BUTTON + 2].motion);
        SetWidgetPosition(&scene->lessonSprites[COMPANY_LESSON_BUTTON + 2], 0, 0);
        return;
    case 1:
        UpdateAnimationTimer(scene->lessonSprites[COMPANY_LESSON_BUTTON + 0].motion);
        SetWidgetPosition(&scene->lessonSprites[COMPANY_LESSON_BUTTON + 0], 0, 0);
        PushControlAnimationKeyframe(scene->lessonSprites[COMPANY_LESSON_BUTTON + 1].motion, 3);
        UpdateAnimationTimer(scene->lessonSprites[COMPANY_LESSON_BUTTON + 2].motion);
        SetWidgetPosition(&scene->lessonSprites[COMPANY_LESSON_BUTTON + 2], 0, 0);
        return;
    case 2:
        UpdateAnimationTimer(scene->lessonSprites[COMPANY_LESSON_BUTTON + 0].motion);
        SetWidgetPosition(&scene->lessonSprites[COMPANY_LESSON_BUTTON + 0], 0, 0);
        UpdateAnimationTimer(scene->lessonSprites[COMPANY_LESSON_BUTTON + 1].motion);
        SetWidgetPosition(&scene->lessonSprites[COMPANY_LESSON_BUTTON + 1], 0, 0);
        PushControlAnimationKeyframe(scene->lessonSprites[COMPANY_LESSON_BUTTON + 2].motion, 3);
        return;
    }
}
