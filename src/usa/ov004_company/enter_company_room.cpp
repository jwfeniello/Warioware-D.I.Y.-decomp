#include "wwdiy/company.h"
#include "wwdiy/save.h"
#include "wwdiy/save_access.h"

typedef unsigned char u8;
typedef unsigned short u16;

/* The scene as the callbacks see it: their receiver is the control at 0x38. */
struct SceneHead {
  u8 pad0[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct CompanyRoomScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (CompanyRoomScene::*RoomStep)();
#define RECEIVER(scene) static_cast<SceneControlBase *>((CompanyRoomScene *)(scene))
#define SET_STEP(field, index) \
  (*(ControlStep *)&(field) = static_cast<ControlStep>(((RoomStep *)gCompanyCallbacks)[index]))
/* A callback that is a function of the control itself. */
#define SET_CONTROL_STEP(field, index) (*(ControlStep *)&(field) = ((ControlStep *)gCompanyCallbacks)[index])

/* The scale and rotation in a sprite's image. */
struct ImageTransform {
  u8 pad0[0xC];
  int scaleX, scaleY;
  short rotation;
};
#define TRANSFORM(swing) ((ImageTransform *)(swing).sprite.image)
#define FULL_SCALE 0x1000

/* The entries of gCompanyCallbacks that the rooms install. */
enum RoomCallback {
  ROOM_CB_SCROLL_WIDGET_4 = 1,       /* SetBgScrollFromControlPosAlt */
  ROOM_CB_STEPS_UP = 3,              /* PressListUpArrow */
  ROOM_CB_SCROLL_WIDGET_3 = 6,       /* SetBgScrollFromControlPos */
  ROOM_CB_PROBLEM_BOARD = 11,        /* UpdateDojoBoard */
  ROOM_CB_STEPS_SCROLLED = 29,       /* FinishListScroll */
  ROOM_CB_STEPS_HANDLE = 36,         /* UpdateListHandle */
  ROOM_CB_JOBS_SCROLLED = 39,        /* FinishListScroll */
  ROOM_CB_JOBS_SCROLL = 63,          /* ScrollMainBg0WithObject */
  ROOM_CB_JOBS_HANDLE = 70,          /* UpdateListHandle */
  ROOM_CB_STEPS_SCROLL = 74,         /* ScrollMainBg0WithObject */
  ROOM_CB_STEPS_CURSOR = 77,         /* ForwardSecondArg */
  ROOM_CB_DOJO_BOARD = 80,           /* UpdateDojoBoard */
  ROOM_CB_RESULT = 83,               /* UpdateResultRoom */
  ROOM_CB_EXPLANATION_SCROLL = 86,   /* SetScrollOffsetsFromControl */
  ROOM_CB_EXPLANATION_SCROLLED = 87, /* ShowHintNumber */
  ROOM_CB_JOBS_UP = 98,              /* PressListUpArrow */
  ROOM_CB_LESSON_DETAILS = 110,      /* UpdateDetailsPanel */
  ROOM_CB_JOBS_DOWN = 137,           /* PressListDownArrow */
  ROOM_CB_JOB_DETAILS = 143,         /* UpdateDetailsPanel */
  ROOM_CB_JOBS_CURSOR = 144,         /* ForwardSecondArg */
  ROOM_CB_JOBS_BAR = 146,            /* PressListBar */
  ROOM_CB_STEPS_DOWN = 151,          /* PressListDownArrow */
  ROOM_CB_STEPS_BAR = 160,           /* PressListBar */
  ROOM_CB_STEP_DETAILS = 162         /* UpdateDetailsPanel */
};

extern "C" {
void ShowCompanyRoomSprites(CompanyScene *, int visible);
void StartLobbyZoom(CompanyScene *, int direction, short frames);
void CheckCompanyNotice(CompanyScene *, int room);
void LoadShopkeeperPicture(CompanySprite *, int index);
void SetWidgetListVisibility(SceneList *, int visible);
void SetControlVisibility(void *, int visible);
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, u8 state, int, int);
void PlaceDisplayObjectAt(CompanySprite *, CompanySprite *);
void StartWidgetHop(CompanySprite *);
void LoadMessageWindowThunk(void *window);
void OpenMessageWindow(void *window, int delay);
void SetMessageWindowText(void *window, const char *);
const char *GetMessageString(void *, int);
void ShowCompanyRoomMessage(CompanyScene *, int room);
void ZoomLobby(CompanyScene *, int direction);
void SetUpClassRoomKinds(CompanyScene *, u8 kind);
void RestoreCompanyListSelection(CompanyScene *, u8 room);
void PlaceDisplayObject(void *, short x, short y);
void SetUpLessonRoom(CompanyScene *, u8 lesson);
void SetUpListScrollBar(CompanyScene *);
void SetSlideInFromBottom(CompanySprite *, int distance);
void SetSlideOutDown(CompanySprite *, int distance);
void SetSlideInFromRight(CompanySprite *, short distance);
void SetSlideOutRight(CompanySprite *, short distance);
void SetSlideInFromLeft(CompanySprite *, int distance);
short GetCompanyListSelection(CompanyScene *, int room);
short GetCompanyListTop(CompanyScene *, int room);
void PopUpJobSprite(CompanyScene *, CompanySprite *);
void DrawJobListRows(CompanyScene *, int first);
void ShowLessonDetails(CompanyScene *, u8 lesson);
void DrawStepRows(CompanyScene *, int first);
void ReadTechniqueStates(CompanyScene *);
void SetTechniqueGroupColors(CompanyScene *, long room, short technique);
void UpdateTechniqueButtons(CompanyScene *);
void ShowTechniqueDetails(CompanyScene *, int room, int technique);
void ShowTechniqueProblem(CompanyScene *, int technique);
void SetUpTechniqueExample(CompanyScene *, int technique);
void ShowNumberSprites(CompanyScene *, CompanySprite *, u16 value, long digits, u8 style);
void DrawHintPage(CompanyScene *, short technique, short page);
void ShowExplanationPicture(CompanyScene *, short technique, u8 page);
void SetSpriteAnimParams(void *, int cells, int animations, int);
void StartDisplayFade(SceneFade *, int mode, int frames, int, int);
extern u8 gMessageBank[], gCompanyDoor, gCompanyEntryMode, gCompanyLesson, gCompanyLessonKind;
extern short gCompanyEntry;
extern SceneCallback gCompanyCallbacks[], gNoCallback;
extern const u8 gLessonStepCounts[], gTechniquePageCounts[];
}

#define SHOW_MESSAGE(index) \
  SetMessageWindowText(scene->base.messageWindow, GetMessageString(gMessageBank, COMPANY_MESSAGE(index)))
/* The frame time in the virtual base. */
#define FRAME_CLOCK(scene) (*(int *)((u8 *)(scene) + ((int *)(scene)->base.vtable)[-3] + 0x20))

/* These helpers have to be inlined for the code to match. */
#pragma always_inline on
static inline void SetScale(MenuSprite *sprite, int x, int y) {
  ImageTransform *image = (ImageTransform *)sprite->image;
  image->scaleX = x;
  image->scaleY = y;
}

/* ov004 0x021E0E38: shows the sprites of `room` (enum CompanyRoom) and hides
 * those of the others: places its cursor, lists and labels as they were left,
 * opens the message window with the room's line or starts a notice, and sets
 * the buttons that can be used. */
extern "C" void EnterCompanyRoom(CompanyScene *scene, int room) {
  GameSave *save = &gSaveManager;
  u8 lesson;
  ShowCompanyRoomSprites(scene, 0);
  StartLobbyZoom(scene, 0, 0);
  scene->labels.spriteLabelCount = 0;
  scene->labels.rowLabelCount = 0;
  scene->pageFrame = 0;
  switch (room) {
  case COMPANY_ROOM_LOBBY:
    CheckCompanyNotice(scene, room);
    LoadShopkeeperPicture(&scene->classSprites[2], 0);
    SetScale(&scene->zoomSprites[0].sprite, FULL_SCALE, FULL_SCALE);
    TRANSFORM(scene->zoomSprites[0])->rotation = 0;
    SetScale(&scene->zoomSprites[1].sprite, FULL_SCALE, FULL_SCALE);
    TRANSFORM(scene->zoomSprites[1])->rotation = 0;

    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_LOBBY], 1);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_ZOOM], 1);
    SetControlVisibility(&scene->lobbySprites[2], 0);
    if (save->record.progressFlags[7]) {
      SetControlVisibility(&scene->lobbySprites[COMPANY_LOBBY_EXTRA], 1);
      SetControlVisibility(&scene->lobbySprites[5], 1);
    } else {
      SetControlVisibility(&scene->lobbySprites[COMPANY_LOBBY_EXTRA], 0);
      SetControlVisibility(&scene->lobbySprites[5], 0);
    }
    switch (gCompanyDoor) {
    case COMPANY_DOOR_CLASS:
      ShowButtonStateAndPlaySound(scene, &scene->lobbySprites[COMPANY_LOBBY_CURSOR], 0, 0, 0);
      PlaceDisplayObjectAt(&scene->lobbySprites[COMPANY_LOBBY_CURSOR], &scene->lobbySprites[3]);
      break;
    case COMPANY_DOOR_JOBS:
      ShowButtonStateAndPlaySound(scene, &scene->lobbySprites[COMPANY_LOBBY_CURSOR], 0, 0, 0);
      PlaceDisplayObjectAt(&scene->lobbySprites[COMPANY_LOBBY_CURSOR], &scene->lobbySprites[4]);
      break;
    case COMPANY_DOOR_DOJO:
      ShowButtonStateAndPlaySound(scene, &scene->lobbySprites[COMPANY_LOBBY_CURSOR], 0, 1, 0);
      PlaceDisplayObjectAt(&scene->lobbySprites[COMPANY_LOBBY_CURSOR], &scene->lobbySprites[5]);
      break;
    }
    StartWidgetHop(&scene->lobbySprites[0]);
    LoadMessageWindowThunk(scene->base.messageWindow);
    OpenMessageWindow(scene->base.messageWindow, 24);
    switch (scene->notice) {
    case 1:
      SHOW_MESSAGE(0x16B);
      break;
    case 2:
      SHOW_MESSAGE(0x16A);
      break;
    case 3:
      SHOW_MESSAGE(0x169);
      break;
    default:
      ShowCompanyRoomMessage(scene, room);
      break;
    }
    if (scene->showNotice == 0)
      ZoomLobby(scene, 2);
    break;
  case COMPANY_ROOM_CLASS:
    CheckCompanyNotice(scene, room);
    LoadShopkeeperPicture(&scene->classSprites[2], 1);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_CLASS], 1);
    SetControlVisibility(&scene->classSprites[3], 0);
    StartWidgetHop(&scene->classSprites[2]);
    SetUpClassRoomKinds(scene, gCompanyLessonKind);
    LoadMessageWindowThunk(scene->base.messageWindow);
    OpenMessageWindow(scene->base.messageWindow, 24);
    switch (scene->notice) {
    case 4:
      SHOW_MESSAGE(0x16E);
      break;
    case 6:
      SHOW_MESSAGE(0x171);
      break;
    case 7:
      SHOW_MESSAGE(0x170);
      break;
    case 8:
      SHOW_MESSAGE(0x16D);
      break;
    default:
      ShowCompanyRoomMessage(scene, room);
      break;
    }
    break;
  case COMPANY_ROOM_LESSONS: {
    LoadShopkeeperPicture(&scene->classSprites[2], 1);
    if (scene->unknown2B4A == 0)
      RestoreCompanyListSelection(scene, COMPANY_ROOM_LESSONS);
    scene->unknown2B4A = 0;
    lesson = gCompanyLesson;
    scene->detailPending = 1;
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_LESSONS], 1);
    PlaceDisplayObjectAt(&scene->lessonSprites[9], &scene->lessonSprites[COMPANY_LESSON_SPOT + lesson]);
    scene->widgets[1].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[1].step, ROOM_CB_LESSON_DETAILS);
    PlaceDisplayObject(&scene->widgets[1], 260, 28);
    StartWidgetHop(&scene->lessonSprites[2]);
    SetUpLessonRoom(scene, lesson);
    break;
  }
  case COMPANY_ROOM_JOBS: {
    scene->listCount = COMPANY_JOBS;
    scene->listLastTop = COMPANY_JOBS - 4;
    scene->barAnimation = 0;
    scene->dragging = 0;
    scene->unknown2B5E = 0;
    scene->scrollState = 3;
    scene->scrollSteps = 1;
    scene->scrollPending = 0;
    CheckCompanyNotice(scene, room);
    RestoreCompanyListSelection(scene, COMPANY_ROOM_JOBS);
    scene->detailPending = 1;
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_JOBS], 1);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_JOB_DETAIL], 1);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_JOB_LIST], 1);
    SetControlVisibility(&scene->jobSprites[3], 0);
    SetUpListScrollBar(scene);
    SetSlideInFromBottom(&scene->jobSprites[6], 48);
    SetSlideOutDown(&scene->jobSprites[4], 48);
    /* The list's arrows, scroll position, details panel, cursor and bar. */
    scene->listSprites[11].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[11].hold, ROOM_CB_JOBS_UP);
    scene->listSprites[11].repeatDelay = 15;
    scene->listSprites[11].repeatRate = 10;
    scene->listSprites[12].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[12].hold, ROOM_CB_JOBS_DOWN);
    scene->listSprites[12].repeatDelay = 15;
    scene->listSprites[12].repeatRate = 10;
    scene->widgets[0].receiver = RECEIVER(scene);
    SET_CONTROL_STEP(scene->widgets[0].step, ROOM_CB_JOBS_SCROLL);
    SET_STEP(scene->widgets[0].done, ROOM_CB_JOBS_SCROLLED);
    PlaceDisplayObject(&scene->widgets[0], 0, -4);
    scene->widgets[1].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[1].step, ROOM_CB_JOB_DETAILS);
    PlaceDisplayObject(&scene->widgets[1], 260, 28);
    scene->listSprites[13].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[13].done, ROOM_CB_JOBS_CURSOR);
    int row = GetCompanyListSelection(scene, room) - GetCompanyListTop(scene, room);
    PlaceDisplayObject(&scene->listSprites[13], 120, row * 32 + 48);
    scene->listSprites[1].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[1].step, ROOM_CB_JOBS_HANDLE);
    scene->listSprites[0].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[0].hold, ROOM_CB_JOBS_BAR);
    scene->listSprites[0].repeatDelay = 20;
    scene->listSprites[0].repeatRate = 15;
    PopUpJobSprite(scene, &scene->jobSprites[1]);
    for (int i = 1; i <= 12; i++)
      ShowButtonStateAndPlaySound(scene, &scene->listSprites[i], scene->barAnimation, 0, 0);
    DrawJobListRows(scene, GetCompanyListTop(scene, room));
    if (scene->jobStates[GetCompanyListSelection(scene, room)] == COMPANY_ENTRY_SAVED)
      scene->jobSprites[6].enabled = 1;
    else
      scene->jobSprites[6].enabled = 0;
    LoadMessageWindowThunk(scene->base.messageWindow);
    OpenMessageWindow(scene->base.messageWindow, 24);
    if (scene->notice == 9)
      SHOW_MESSAGE(0x20);
    else
      ShowCompanyRoomMessage(scene, room);
    break;
  }
  case COMPANY_ROOM_STEPS: {
    u8 steps[COMPANY_GAME_LESSONS];
    steps[0] = gLessonStepCounts[0];
    steps[1] = gLessonStepCounts[1];
    steps[2] = gLessonStepCounts[2];
    lesson = gCompanyLesson;
    LoadShopkeeperPicture(&scene->classSprites[2], 1);
    scene->listCount = steps[lesson];
    scene->listLastTop = scene->listCount - 4;
    scene->barAnimation = 1;
    scene->dragging = 0;
    scene->unknown2B5E = 0;
    scene->scrollState = 3;
    scene->scrollSteps = 1;
    scene->scrollPending = 0;
    RestoreCompanyListSelection(scene, COMPANY_ROOM_STEPS);
    scene->detailPending = 0;
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_8], 1);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_STEPS], 1);
    SetUpListScrollBar(scene);
    scene->listSprites[11].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[11].hold, ROOM_CB_STEPS_UP);
    scene->listSprites[11].repeatDelay = 15;
    scene->listSprites[11].repeatRate = 10;
    scene->listSprites[12].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[12].hold, ROOM_CB_STEPS_DOWN);
    scene->listSprites[12].repeatDelay = 15;
    scene->listSprites[12].repeatRate = 10;
    scene->widgets[0].receiver = RECEIVER(scene);
    SET_CONTROL_STEP(scene->widgets[0].step, ROOM_CB_STEPS_SCROLL);
    SET_STEP(scene->widgets[0].done, ROOM_CB_STEPS_SCROLLED);
    PlaceDisplayObject(&scene->widgets[0], 0, -4);
    scene->listSprites[13].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[13].done, ROOM_CB_STEPS_CURSOR);
    int row = GetCompanyListSelection(scene, room) - GetCompanyListTop(scene, room);
    PlaceDisplayObject(&scene->listSprites[13], 120, row * 32 + 48);
    scene->listSprites[1].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[1].step, ROOM_CB_STEPS_HANDLE);
    scene->listSprites[0].receiver = RECEIVER(scene);
    SET_STEP(scene->listSprites[0].hold, ROOM_CB_STEPS_BAR);
    scene->listSprites[0].repeatDelay = 20;
    scene->listSprites[0].repeatRate = 15;
    scene->widgets[1].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[1].step, ROOM_CB_STEP_DETAILS);
    PlaceDisplayObject(&scene->widgets[1], 4, 28);
    StartWidgetHop(&scene->sprites19BC0[2]);
    for (int i = 1; i <= 12; i++)
      ShowButtonStateAndPlaySound(scene, &scene->listSprites[i], scene->barAnimation, 0, 0);
    ShowButtonStateAndPlaySound(scene, &scene->sprites19BC0[4], 0, lesson, 0);
    ShowLessonDetails(scene, lesson);
    DrawStepRows(scene, GetCompanyListTop(scene, room));
    break;
  }
  case COMPANY_ROOM_DOJO:
    ReadTechniqueStates(scene);
    CheckCompanyNotice(scene, room);
    LoadShopkeeperPicture(&scene->dojoSprites[67], 2);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_DOJO], 1);
    SetControlVisibility(&scene->dojoSprites[70], 0);
    SetSlideInFromBottom(&scene->dojoSprites[73], 48);
    scene->widgets[2].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[2].step, ROOM_CB_DOJO_BOARD);
    StartWidgetHop(&scene->dojoSprites[67]);
    SetTechniqueGroupColors(scene, COMPANY_ROOM_DOJO, gCompanyEntry);
    scene->pageFrame = 1;
    PlaceDisplayObjectAt(&scene->dojoSprites[32], &scene->dojoSprites[gCompanyEntry]);
    UpdateTechniqueButtons(scene);
    if (scene->techniqueStates[gCompanyEntry] == COMPANY_STATUS_COMPLETE)
      scene->dojoSprites[73].enabled = 1;
    else
      scene->dojoSprites[73].enabled = 0;
    LoadMessageWindowThunk(scene->base.messageWindow);
    OpenMessageWindow(scene->base.messageWindow, 24);
    if (scene->notice == 10)
      SHOW_MESSAGE(0xE4);
    else if (scene->notice == 11)
      SHOW_MESSAGE(0xE3);
    else
      ShowCompanyRoomMessage(scene, room);
    break;
  case COMPANY_ROOM_PROBLEM:
    save->unknown28b54 = gCompanyEntry;
    scene->pageStartTime = 0;
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_PROBLEM], 1);
    switch (gCompanyEntryMode) {
    case COMPANY_ENTRY_MENU:
      SetControlVisibility(&scene->problemSprites[6], 0);
      break;
    case COMPANY_ENTRY_PROBLEM:
      SetControlVisibility(&scene->problemSprites[5], 0);
      SetControlVisibility(&scene->problemSprites[4], 0);
      break;
    }
    scene->widgets[2].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[2].step, ROOM_CB_PROBLEM_BOARD);
    scene->widgets[3].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[3].step, ROOM_CB_SCROLL_WIDGET_3);
    PlaceDisplayObject(&scene->widgets[3], -256, 0);
    scene->widgets[4].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[4].step, ROOM_CB_SCROLL_WIDGET_4);
    PlaceDisplayObject(&scene->widgets[4], 256, 0);
    ShowTechniqueDetails(scene, COMPANY_ROOM_PROBLEM, gCompanyEntry);
    ShowTechniqueProblem(scene, gCompanyEntry);
    SetTechniqueGroupColors(scene, COMPANY_ROOM_PROBLEM, gCompanyEntry);
    break;
  case COMPANY_ROOM_HINT:
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_12], 1);
    SetUpTechniqueExample(scene, gCompanyEntry);
    break;
  case COMPANY_ROOM_RESULT:
    scene->pageStartTime = FRAME_CLOCK(scene);
    scene->resultTimerDone = 0;
    scene->widgets[2].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[2].step, ROOM_CB_RESULT);
    break;
  case COMPANY_ROOM_EXPLANATION:
    scene->hintPage = 0;
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_HINT], 1);
    SetSlideInFromRight(&scene->hintSprites[COMPANY_HINT_DONE], 48);
    SetSlideOutRight(&scene->hintSprites[COMPANY_HINT_NEXT], 48);
    SetSlideInFromLeft(&scene->hintSprites[COMPANY_HINT_PREVIOUS], 48);
    scene->widgets[2].receiver = RECEIVER(scene);
    SET_STEP(scene->widgets[2].step, ROOM_CB_EXPLANATION_SCROLL);
    SET_STEP(scene->widgets[2].done, ROOM_CB_EXPLANATION_SCROLLED);
    ShowNumberSprites(scene, &scene->hintSprites[2], gTechniquePageCounts[gCompanyEntry], 0, 1);
    DrawHintPage(scene, gCompanyEntry, scene->hintPage);
    ShowExplanationPicture(scene, gCompanyEntry, scene->hintPage);
    if (scene->hintPage >= gTechniquePageCounts[gCompanyEntry] - 1) {
      scene->hintSprites[COMPANY_HINT_DONE].enabled = 1;
      scene->hintSprites[COMPANY_HINT_NEXT].enabled = 0;
    } else {
      scene->hintSprites[COMPANY_HINT_DONE].enabled = 0;
      scene->hintSprites[COMPANY_HINT_NEXT].enabled = 1;
    }
    if (scene->hintPage == 0)
      scene->hintSprites[COMPANY_HINT_PREVIOUS].enabled = 0;
    else
      scene->hintSprites[COMPANY_HINT_PREVIOUS].enabled = 1;
    break;
  }
  SetSpriteAnimParams(scene->promptSprite, scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
  ((MenuSprite *)scene->promptSprite)->x = 128;
  ((MenuSprite *)scene->promptSprite)->y = 116;
  ((MenuSprite *)scene->promptSprite)->receiver = RECEIVER(scene);
  SetControlVisibility(scene->promptSprite, 0);
  scene->fade.receiver = RECEIVER(scene);
  scene->fade.flag21 = 1;
  if (room == COMPANY_ROOM_RESULT)
    StartDisplayFade(&scene->fade, 1, 8, 1, 1);
  else
    StartDisplayFade(&scene->fade, 1, COMPANY_FADE_FRAMES, 1, 1);
  scene->fade.done = gNoCallback;
}
