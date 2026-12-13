/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFadeTilemapControl_Fade159 ov004_021e8844_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ShowFadeTilemapControl_Fade15A ov004_021e88d4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RedrawHintPageAndFadeIn ov004_021e8d7c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StartSelectedLesson ov004_021e9c58_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetMenuStorageMessage ov004_021ea0a4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define StartTutorial target_02034cdc
#define LoadTileResourceAt target_02008fac
#define gTutorialScript target_021cc990
#define ShowControlWithParams target_02012198
#define GetCompanyListSelection target_021ea560
#define StartScreenFadeOnce target_02005f30
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define RequestSceneMode target_02002298
#define SetMessageWindowText target_02043ae4
#define CheckCompanyNotice target_021e3b8c
#define ShowExplanationPicture target_021e5fcc
#define gSubBg1 target_021a0b34
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/company.h"

extern SceneCallback gNoCallback;
extern int target_020ca010;
extern int gTutorialScript;        /* the tutorial state StartTutorial runs on */
extern s16 gCompanyEntry;
extern s32 gMessageBank;
extern u8 gCompanyRoom;
extern u8 gCompanyLesson;
extern u8 gCompanyLessonKind;
s16 GetCompanyListSelection(void *, u8);
s8 * GetMessageString(void *, s32);
void RequestSceneMode(void *, s32);
void StartScreenFadeOnce(void *, s32);
void LoadTileResourceAt(void *, s32, void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void StartTutorial(void *, s32, s32, s32);
void SetMessageWindowText(void *, s32);
void CheckCompanyNotice(void *, u32);
void ShowExplanationPicture(void *, s16, u8);

/* Scene mode of the lessons (StartTutorial). */
#define SCENE_MODE_TUTORIAL 0x1D
/* Lesson 1's last step (in the lesson's own numbering). */
#define LESSON_1_LAST_STEP 7

/* Shows result screen A: resultTilemaps[1] on sub BG1 and [8] on main
 * BG2, fades in over 8 frames with no callback, and starts screen fade
 * 0x159. */
void ShowFadeTilemapControl_Fade159(CompanyScene *scene) {
    LoadTileResourceAt(&gSubBg1, 0, &scene->resultTilemaps[1]);
    LoadTileResourceAt(&gMainBg2, 0, &scene->resultTilemaps[8]);
    ShowControlWithParams(&scene->fade, SCENE_FADE_IN, 8, 1, 1U);
    scene->fade.done = gNoCallback;
    StartScreenFadeOnce(&target_020ca010, 0x159);
}

/* The same with resultTilemaps[2] and [9] and screen fade 0x15A. */
void ShowFadeTilemapControl_Fade15A(CompanyScene *scene) {
    LoadTileResourceAt(&gSubBg1, 0, &scene->resultTilemaps[2]);
    LoadTileResourceAt(&gMainBg2, 0, &scene->resultTilemaps[9]);
    ShowControlWithParams(&scene->fade, SCENE_FADE_IN, 8, 1, 1U);
    scene->fade.done = gNoCallback;
    StartScreenFadeOnce(&target_020ca010, 0x15A);
}

/* Redraws the hint page hintPage of technique gCompanyEntry and fades in
 * over 16 frames with no callback. */
void RedrawHintPageAndFadeIn(CompanyScene *scene) {
    ShowExplanationPicture(scene, gCompanyEntry, scene->hintPage);
    ShowControlWithParams(&scene->fade, SCENE_FADE_IN, 0x10, 1, 1U);
    scene->fade.done = gNoCallback;
}

/* Starts the chosen lesson: requests the tutorial scene and starts the
 * tutorial for the kind (games: lesson gCompanyLesson at the selected
 * step; records and comics: their single lesson). Starting the last step
 * of game lesson 1 when it is the next one to do sets the room to the
 * lesson room for the return and clears two step callbacks. */
void StartSelectedLesson(CompanyScene *scene) {
    u8 room;
    u8 lesson;

    room = gCompanyRoom;
    RequestSceneMode(scene->base.manager, SCENE_MODE_TUTORIAL);
    switch (gCompanyLessonKind) {
    case COMPANY_LESSON_GAMES:
        lesson = gCompanyLesson;
        StartTutorial(&gTutorialScript, COMPANY_LESSON_GAMES, (s32) lesson, (s32) GetCompanyListSelection(scene, room));
        break;
    case COMPANY_LESSON_RECORDS:
        StartTutorial(&gTutorialScript, COMPANY_LESSON_RECORDS, 0, 0);
        break;
    case COMPANY_LESSON_COMICS:
        StartTutorial(&gTutorialScript, COMPANY_LESSON_COMICS, 0, 0);
        break;
    }
    if ((gCompanyLessonKind == COMPANY_LESSON_GAMES) && (gCompanyLesson == 1)) {
        if ((GetCompanyListSelection(scene, room) == LESSON_1_LAST_STEP) && (scene->lessonProgress[1] == COMPANY_LESSON_1_STEPS)) {
            gCompanyRoom = COMPANY_ROOM_LESSONS;
            scene->listSprites[1].step = gNoCallback;
            scene->widgets[1].step = gNoCallback;
        }
    }
}

/* Runs when the fade-in of the company ends (probably after the player
 * named the company): sets the fade's engines to 0x30 and clears its
 * callback, marks startState 2, checks for a notice for the room, and
 * shows message 0x16F ("... Software," huh? That's great!). */
void ResetMenuStorageMessage(CompanyScene *scene) {
    scene->fade.engines = 0x30;
    scene->fade.done = gNoCallback;
    scene->startState = 2;
    CheckCompanyNotice(scene, (u32) gCompanyRoom);
    SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(0x16F)));
}
