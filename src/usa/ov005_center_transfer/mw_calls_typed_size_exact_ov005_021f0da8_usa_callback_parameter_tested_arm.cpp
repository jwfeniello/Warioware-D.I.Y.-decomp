/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStoreMenu ov005_021f0da8_usa_callback_parameter
#define SetControlVisibility target_0200ea20
#define MI_CpuFill8 target_0209561c
#define SetMessageArg target_0200c250
#define FormatNumberText target_021debec
#define SetFooterButton target_0220185c
#define gScreens target_020c94f4
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define HasEnteredChallenge target_021f0774
#define DrawBoardText target_02201974
#define gMessageBank target_021a2760
#define QueueCanvasToVram target_01ff87cc
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadStoreGraphics target_021ef884
#define IsStoreClosed target_021efa54
#define HasNewWeeklyGames target_021efb34
#define HasNewBigNameGames target_021efb78
#define HasNewThemeGames target_021efbbc
#define GetWeeklyGamesDate target_021efc30
#define GetNewestThemeNumber target_021efc68
#define GetChallengeThemeNumber target_021f08d0
#define UpdateStoreMenuOk target_021f1550
#define ResetStoreMenuChoice target_021f15b0
#define ShowStoreMenuHelp target_021f15f4
#define HideStoreSprites target_021f46a4
#define SetTopScreen target_021fa5b0
#define SetBoardScreen target_021fa784
#define SetCenterStep target_021fc004
#define HideFooterButtons target_0220193c
#define SelectControl target_02201b00
#define SetSignalShown target_02201bec
#define SetSelectionMarkShape target_022025a8
#define LoadCatalog target_02202a90
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
/* A SceneCallback built from two words. */
struct Step { int function, adjust; Step(int f, int a) : function(f), adjust(a) {} };

extern "C" {
extern u8 gMessageBank[];
extern SceneCallback gCenterSteps[];
extern Callback gCenterStepResetStoreMenuChoice;
extern SceneCallback gCenterSteps2[];
extern CenterWork *gCenterWork;
void QueueCanvasToVram(void *, int, int);
void SetSpriteAnimationIndex(void *, int);
void ExpandTextMarkers(void *, void *);
void SetMessageArg(void *, int, char *);
void *GetMessageString(void *, int);
void SetControlVisibility(void *, int);
void MI_CpuFill8(void *, int, int);
void FormatNumberText(char *, int, int, int, int, int);
void LoadStoreGraphics(CenterScene *, int, int);
int IsStoreClosed(CenterScene *);
int HasNewWeeklyGames(CenterScene *);
int HasNewBigNameGames(CenterScene *);
int HasNewThemeGames(CenterScene *);
void GetWeeklyGamesDate(CenterScene *, int *, int *);
int GetNewestThemeNumber(CenterScene *);
int HasEnteredChallenge(CenterScene *);
int GetChallengeThemeNumber(CenterScene *);
void UpdateStoreMenuOk(CenterScene *, int);
void ResetStoreMenuChoice(CenterScene *);
void ShowStoreMenuHelp(CenterScene *);
void HideStoreSprites(CenterScene *);
void SetTopScreen(CenterScene *, int);
void SetBoardScreen(CenterScene *, int);
void SetCenterStep(CenterScene *, int, Step);
void SetFooterButton(CenterScene *, int, int, int);
void HideFooterButtons(CenterScene *);
void DrawBoardText(CenterScene *, const void *, int, int, int, int);
void SelectControl(CenterScene *, void *, Callback);
void SetSignalShown(CenterScene *, int, int);
void SetSelectionMarkShape(CenterScene *, int);
void LoadCatalog(CenterScene *, int, int);
}

struct Btn { u8 raw[sizeof(MenuSprite)]; };
#pragma always_inline on
/* The store sprite `i`, through a byte address as the matched code has it.
 * */
static inline u8 *ButtonAt(CenterScene *scene, int i) { return (u8 *)scene->storeSprites + i * sizeof(MenuSprite); }

/* Page function: the NinSoft Store's menu, "Games" and "Design Challenge"
 * on a news sheet. The upper news says what is new in the last week: Big
 * Name Games (0x0700aa), the winners of a theme (0x0700ac), Weekly Games
 * (0x0700ad), or "Currently closed." (0x0700ab); the lower one "Accepting
 * game entries for Theme #{0}!" (0x0700a5) or not (0x0700a6), with a stamp
 * when the player has entered. Entered for the first time it forgets all
 * game states, and the store's graphics are loaded. */
extern "C" void ShowStoreMenu(CenterScene *scene, int show, int first, int prepare) {
    if (prepare != 0)
        return;
    int entering = 0;
    if (show != 0 && first != 0)
        entering = 1;
    int leaving = 0;
    if (show == 0 && first == 0)
        leaving = 1;
    if (show != 0) {
        SetSignalShown(scene, 1, 1);
        SetCenterStep(scene, 1, Step(gCenterSteps2[CENTER_STEP_UPDATE_STORE_MENU_2 - 512].function,
                                                 gCenterSteps2[CENTER_STEP_UPDATE_STORE_MENU_2 - 512].adjust - SCENE_CALLBACK_ADJUST));
        HideFooterButtons(scene);
        scene->footerCallbacks[CENTER_BUTTON_STORE_BACK] = gCenterSteps[CENTER_STEP_PRESS_STORE_MENU_BACK];
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 0);
        scene->footerCallbacks[CENTER_BUTTON_STORE_OK] = gCenterSteps[CENTER_STEP_PRESS_STORE_MENU_OK];
        SetFooterButton(scene, CENTER_BUTTON_STORE_OK, 1, 0);
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 1);
        if (first != 0) {
            scene->storeChoice = 0;
            LoadCatalog(scene, 0, 1);
            CenterStore *store = &gCenterWork->store;
            MI_CpuFill8(store->weeklyStates, 0, sizeof(store->weeklyStates));
            MI_CpuFill8(store->bigNameStates, 0, sizeof(store->bigNameStates));
            MI_CpuFill8(store->themeStates, 0, sizeof(store->themeStates));
            MI_CpuFill8(store->weeklyOwned, 0, sizeof(store->weeklyOwned));
            MI_CpuFill8(store->bigNameOwned, 0, sizeof(store->bigNameOwned));
            MI_CpuFill8(store->themeOwned, 0, sizeof(store->themeOwned));
        }
        UpdateStoreMenuOk(scene, 1);
        SetTopScreen(scene, 1);
        SetBoardScreen(scene, CENTER_LAYOUT_STORE_MENU);
        gScreens[SCREEN_MAIN].bgScroll[2][1] = -0x20;
        gScreens[SCREEN_MAIN].bgScroll[2][0] = 0;
    }
    if (leaving != 0) {
        gScreens[SCREEN_MAIN].bgScroll[2][1] = 0;
        gScreens[SCREEN_MAIN].bgScroll[3][1] = 0;
    }
    if (entering != 0 || leaving != 0)
        LoadStoreGraphics(scene, show, first);
    SetControlVisibility(&scene->boardList, leaving);
    SetControlVisibility(&scene->paperList, leaving);
    SetControlVisibility(&scene->crateList, leaving);
    HideStoreSprites(scene);
    if (show != 0) {
        SetSelectionMarkShape(scene, 8);
        SetControlVisibility(&scene->storeList, 1);
        SetControlVisibility(ButtonAt(scene, CENTER_STORE_GAMES), 1);
        SetControlVisibility(&((Btn *)ButtonAt(scene, 0))[CENTER_STORE_CHALLENGE], 1);
        SetControlVisibility(&scene->enteredStamp, HasEnteredChallenge(scene));
        scene->enteredStamp.x = 0xdd;
        scene->enteredStamp.y = 0x98;
        SetSpriteAnimationIndex(scene->enteredStamp.image, 0x61);
        const CenterCanvasMethods *canvas = CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas);
        u8 *messages = gMessageBank;
        canvas->clear(&scene->text28BD8.charCanvas, 0);
        char dayText[64];
        char text[64];
        int news = -1;
        if (gCenterWork->store.closed != 0) {
            news = CENTER_MESSAGE(0xAB);
        } else if (IsStoreClosed(scene) != 0) {
            news = CENTER_MESSAGE(0xAB);
        } else if (HasNewBigNameGames(scene) != 0) {
            news = CENTER_MESSAGE(0xAA);
        } else if (HasNewThemeGames(scene) != 0) {
            news = CENTER_MESSAGE(0xAC);
            FormatNumberText(text, 0x40, GetNewestThemeNumber(scene), 2, 0, 0);
            SetMessageArg(&scene->textBuffer, 0, text);
        } else if (HasNewWeeklyGames(scene) != 0) {
            int month = 0;
            int day = 0;
            news = CENTER_MESSAGE(0xAD);
            GetWeeklyGamesDate(scene, &month, &day);
            FormatNumberText(text, 0x40, month, 2, 0, 0);
            FormatNumberText(dayText, 0x40, day, 2, 0, 0);
            SetMessageArg(&scene->textBuffer, 0, text);
            SetMessageArg(&scene->textBuffer, 1, dayText);
        }
        if (news >= 0) {
            ExpandTextMarkers(&scene->textBuffer, GetMessageString(messages, news));
            DrawBoardText(scene, scene->textBuffer.text, 0x80, 0x3c, 0x10, 1);
        }
        int challenge;
        if (gCenterWork->store.contestCount <= 0) {
            challenge = CENTER_MESSAGE(0xA6);
        } else {
            challenge = CENTER_MESSAGE(0xA5);
            FormatNumberText(text, 0x40, GetChallengeThemeNumber(scene), 2, 0, 1);
            SetMessageArg(&scene->textBuffer, 0, text);
        }
        if (challenge >= 0) {
            int x = 0x80;
            int align = 0x10;
            if (HasEnteredChallenge(scene) != 0) {
                x = 0xbd;
                x += 2;
                align = 0x20;
            }
            ExpandTextMarkers(&scene->textBuffer, GetMessageString(messages, challenge));
            DrawBoardText(scene, scene->textBuffer.text, x, 0x72, align, 1);
        }
        QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
    }
    ResetStoreMenuChoice(scene);
    if (show != 0) {
        int choice = scene->storeChoice;
        int button = CENTER_STORE_GAMES;
        if (choice == 0) {
        } else if (choice == 1) {
            button = CENTER_STORE_CHALLENGE;
        }
        SelectControl(scene, ButtonAt(scene, button), gCenterStepResetStoreMenuChoice);
        ShowStoreMenuHelp(scene);
    }
}
