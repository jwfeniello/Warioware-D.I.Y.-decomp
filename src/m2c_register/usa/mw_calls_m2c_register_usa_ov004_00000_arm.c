/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpClassRoomKinds ov004_021e27e0_usa_m2c_register
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define AnimateClassKindButtons target_021e5594
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void SetControlVisibility();
void MoveControlToControl();
void AnimateClassKindButtons();

/* Sets up the class room's sprites for lesson kind `kind`: hides the
 * records and comics kinds while their lessons have no progress (and their
 * "new" marks unless the progress is 1), hides the games mark when no step
 * or 25 or more are cleared, moves the cursor to the kind and highlights
 * its button. */
void SetUpClassRoomKinds(CompanyScene *scene, u8 kind) {
    CompanyScene *s;
    u8 selected;
    u8 records;
    u8 comics;
    u8 stepsCleared;

    s = scene;
    records = s->recordProgress;
    selected = kind;
    if (records == 0) {
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_KIND + COMPANY_LESSON_RECORDS], 0U);
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_BUTTON + COMPANY_LESSON_RECORDS], 0U);
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_NEW + COMPANY_LESSON_RECORDS], 0U);
    } else if (records != 1) {
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_NEW + COMPANY_LESSON_RECORDS], 0U);
    }
    comics = s->comicProgress;
    if (comics == 0) {
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_KIND + COMPANY_LESSON_COMICS], 0U);
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_BUTTON + COMPANY_LESSON_COMICS], 0U);
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_NEW + COMPANY_LESSON_COMICS], 0U);
    } else if (comics != 1) {
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_NEW + COMPANY_LESSON_COMICS], 0U);
    }
    stepsCleared = s->stepsCleared;
    if ((stepsCleared == 0) || ((u32) stepsCleared >= 0x19U)) {
        SetControlVisibility(&s->classSprites[COMPANY_CLASS_NEW + COMPANY_LESSON_GAMES], 0U);
    }
    switch (selected) {
    case COMPANY_LESSON_GAMES:
        MoveControlToControl(&s->classSprites[COMPANY_CLASS_CURSOR], &s->classSprites[COMPANY_CLASS_KIND + COMPANY_LESSON_GAMES]);
        break;
    case COMPANY_LESSON_RECORDS:
        MoveControlToControl(&s->classSprites[COMPANY_CLASS_CURSOR], &s->classSprites[COMPANY_CLASS_KIND + COMPANY_LESSON_RECORDS]);
        break;
    case COMPANY_LESSON_COMICS:
        MoveControlToControl(&s->classSprites[COMPANY_CLASS_CURSOR], &s->classSprites[COMPANY_CLASS_KIND + COMPANY_LESSON_COMICS]);
        break;
    }
    AnimateClassKindButtons(s, selected);
}
