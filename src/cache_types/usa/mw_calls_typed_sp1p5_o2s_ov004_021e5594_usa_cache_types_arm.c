/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateClassKindButtons ov004_021e5594_usa_cache_types
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/company.h"

void UpdateAnimationTimer(void *);
void PushControlAnimationKeyframe(void *, s32);
void SetWidgetPosition(void *, s16, s16);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

#define KIND_BUTTON(scene, kind) (&(scene)->classSprites[COMPANY_CLASS_BUTTON + (kind)])

/* Highlights the class room's button for `kind` (animation 1, keyframe 3)
 * and stops the other two at animation 0 and their rest position. */
void AnimateClassKindButtons(CompanyScene *scene, u8 kind) {
    switch (kind) {
case COMPANY_LESSON_GAMES:
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 0), 0U, 1, 0);
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 1), 0U, 0, 0);
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 2), 0U, 0, 0);
        PushControlAnimationKeyframe(KIND_BUTTON(scene, 0)->motion, 3);
        UpdateAnimationTimer(KIND_BUTTON(scene, 1)->motion);
        SetWidgetPosition(KIND_BUTTON(scene, 1), 0, 0);
        UpdateAnimationTimer(KIND_BUTTON(scene, 2)->motion);
        SetWidgetPosition(KIND_BUTTON(scene, 2), 0, 0);
        break;

case COMPANY_LESSON_RECORDS:
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 0), 0U, 0, 0);
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 1), 0U, 1, 0);
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 2), 0U, 0, 0);
        UpdateAnimationTimer(KIND_BUTTON(scene, 0)->motion);
        SetWidgetPosition(KIND_BUTTON(scene, 0), 0, 0);
        PushControlAnimationKeyframe(KIND_BUTTON(scene, 1)->motion, 3);
        UpdateAnimationTimer(KIND_BUTTON(scene, 2)->motion);
        SetWidgetPosition(KIND_BUTTON(scene, 2), 0, 0);
        break;

case COMPANY_LESSON_COMICS:
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 0), 0U, 0, 0);
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 1), 0U, 0, 0);
        ActivateButtonAndPlaySound(scene, KIND_BUTTON(scene, 2), 0U, 1, 0);
        UpdateAnimationTimer(KIND_BUTTON(scene, 0)->motion);
        SetWidgetPosition(KIND_BUTTON(scene, 0), 0, 0);
        UpdateAnimationTimer(KIND_BUTTON(scene, 1)->motion);
        SetWidgetPosition(KIND_BUTTON(scene, 1), 0, 0);
        PushControlAnimationKeyframe(KIND_BUTTON(scene, 2)->motion, 3);
        break;
}
}
