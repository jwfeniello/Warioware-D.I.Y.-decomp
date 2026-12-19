/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGamesLessonKind ov004_021e735c_usa_m2c_consensus_sweep_sp2p4_natural_s
#define SelectRecordsLessonKind ov004_021e73f8_usa_m2c_consensus_sweep_sp2p4_natural_s
#define SelectComicsLessonKind ov004_021e7494_usa_m2c_consensus_sweep_sp2p4_natural_s
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define MoveDisplayObjectToObject target_0200f144
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetMessageWindowText target_02043ae4
#define AnimateClassKindButtons target_021e5594
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/company.h"

extern s32 gMessageBank;
extern u8 gCompanyLessonKind;
s8 * GetMessageString(void *, s32);
void PlaySoundEffect(void *, s32);
void MoveDisplayObjectToObject(void *, void *, u16, s32);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);
void SetMessageWindowText(void *, s32);
void AnimateClassKindButtons(void *, u8);

/* Sound played on base.sounds[0] when a kind is chosen. */
#define SOUND_KIND 0xE

/* The class room's three kind handlers (games, records, comics): unless
 * the kind is already selected, move the cursor to the pressed sprite,
 * select the kind, highlight its button, show its message ("Do you want
 * to learn how to make games", ... records, ... comics) and play the
 * sound. */
void SelectGamesLessonKind(CompanyScene *scene, MenuSprite *pressed) {
    if (gCompanyLessonKind != COMPANY_LESSON_GAMES) {
        MoveDisplayObjectToObject(&scene->classSprites[COMPANY_CLASS_CURSOR], pressed, 8U, 4);
        ShowButtonStateAndPlaySound(scene, &scene->classSprites[COMPANY_CLASS_CURSOR], 0U, 0, 0);
        gCompanyLessonKind = COMPANY_LESSON_GAMES;
        AnimateClassKindButtons(scene, COMPANY_LESSON_GAMES);
        SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(0x190)));
        PlaySoundEffect(scene->base.sounds[0], SOUND_KIND);
    }
}

/* The same for records. */
void SelectRecordsLessonKind(CompanyScene *scene, MenuSprite *pressed) {
    if (gCompanyLessonKind != COMPANY_LESSON_RECORDS) {
        MoveDisplayObjectToObject(&scene->classSprites[COMPANY_CLASS_CURSOR], pressed, 8U, 4);
        ShowButtonStateAndPlaySound(scene, &scene->classSprites[COMPANY_CLASS_CURSOR], 0U, 0, 0);
        gCompanyLessonKind = COMPANY_LESSON_RECORDS;
        AnimateClassKindButtons(scene, COMPANY_LESSON_RECORDS);
        SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(0x192)));
        PlaySoundEffect(scene->base.sounds[0], SOUND_KIND);
    }
}

/* The same for comics. */
void SelectComicsLessonKind(CompanyScene *scene, MenuSprite *pressed) {
    if (gCompanyLessonKind != COMPANY_LESSON_COMICS) {
        MoveDisplayObjectToObject(&scene->classSprites[COMPANY_CLASS_CURSOR], pressed, 8U, 4);
        ShowButtonStateAndPlaySound(scene, &scene->classSprites[COMPANY_CLASS_CURSOR], 0U, 0, 0);
        gCompanyLessonKind = COMPANY_LESSON_COMICS;
        AnimateClassKindButtons(scene, COMPANY_LESSON_COMICS);
        SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(0x191)));
        PlaySoundEffect(scene->base.sounds[0], SOUND_KIND);
    }
}
