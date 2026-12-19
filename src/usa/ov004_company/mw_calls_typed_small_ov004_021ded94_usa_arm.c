/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSpriteSwing ov004_021ded94_usa_body
#define ConstructSwingSpriteList ov004_021df3fc_usa_call
#define DestructSwingSpriteList ov004_021df41c_usa_call
#define DestructSwingSprite ov004_021df430_usa_call
#define SetUpCompanyScene ov004_021dfe7c_usa_call
#define SwitchCompanyRoom ov004_021dff38_usa_call
#define ShowCompanyRoomSprites ov004_021e0d4c_usa_call
#define PopUpJobSprite ov004_021e4c34_usa_call
#define ZoomLobby ov004_021e612c_usa_call
#define PressGameLesson1 ov004_021e7614_usa_call
#define PressGameLesson2 ov004_021e7674_usa_call
#define PressGameLesson3 ov004_021e76d4_usa_call
#define GetCurrentTouchY ov004_021e7c00_usa_call
#define ShowHintNumber ov004_021e8808_usa_call
#define SetWidgetListVisibility target_020116a4
#define gCompanyLesson target_021a2b71
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define PushShownMotionKeyframe target_0200d75c
#define MoveDisplayObjectToObject target_0200f144
#define AnimateLessonButtons target_021e4f64
#define LoadCompanyRoomGraphics target_021dff88
#define EnterCompanyRoom target_021e0e38
#define SetUpCompanyRoomDisplay target_021e20bc
#define gSwingSpriteListVtable target_021ed20c
#define gMessageBank target_021a2760
#define GetTouchHistoryEntry target_02005950
#define InitCanvasSurface target_01ff82f0
#define DestructSoundPlayer target_02005b70
#define AllocPalette target_02007994
#define DestructSpriteImage target_02009ec8
#define LoadMessageBank target_0200c2e0
#define DestructMotion target_0200cd04
#define PlaceDisplayObject target_0200ef44
#define ConstructDisplayContainer target_0200fe84
#define DestructDisplayContainerBase target_02011b80
#define InitializeScenePromptControls target_02035678
#define InitCompanyLabels target_021de5bc
#define ResetMenuModeWidgets target_021e2640
#define BuildCompanyWidgetTree target_021e2938
#define LoadCompanySpriteFiles target_021e2fcc
#define LoadCompanyTilemaps target_021e30c0
#define LoadCompanyMessages target_021e33e0
#define ReadJobStates target_021e375c
#define ReleaseCompanySceneResources target_021e3f28
#define StartLobbyZoom target_021ea290
/* NAMES END */
#include "wwdiy/company.h"
#include "wwdiy/system.h"
#include "wwdiy/widget.h"

extern int gSwingSpriteListVtable;        /* the vtable of CSpriteAffineContainer */
extern unsigned char target_021a2b5d, gCompanyLesson, gMessageBank[];

TouchSample *GetTouchHistoryEntry(TouchInput *input, int age);
void InitCanvasSurface(CanvasSurface *image, int width, int height);
void DestructSoundPlayer(void *player);
void PlaySoundEffect(void *player, int sound);
void AllocPalette(void *palette, int colors);
void DestructSpriteImage(void *image);
void LoadMessageBank(void *bank, int number);
void DestructMotion(void *motion);
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve);
void SetControlVisibility(void *control, int visible);
void PlaceDisplayObject(CompanySprite *sprite, int x, int y);
void MoveDisplayObjectToObject(CompanySprite *sprite, CompanySprite *target, int frames, int curve);
void ConstructDisplayContainer(SceneList *list);
void SetWidgetListVisibility(SceneList *list, int visible);
void DestructDisplayContainerBase(SceneList *list);
void InitializeScenePromptControls(CompanyScene *scene);
void InitCompanyLabels(CompanyLabels *labels);
void LoadCompanyRoomGraphics(CompanyScene *scene, int room);
void EnterCompanyRoom(CompanyScene *scene, int room);
void SetUpCompanyRoomDisplay(CompanyScene *scene, int room);
void ResetMenuModeWidgets(CompanyScene *scene, int room);
void BuildCompanyWidgetTree(CompanyScene *scene);
void LoadCompanySpriteFiles(CompanyScene *scene);
void LoadCompanyTilemaps(CompanyScene *scene);
void LoadCompanyMessages(CompanyScene *scene);
void ReadJobStates(CompanyScene *scene);
void ReleaseCompanySceneResources(CompanyScene *scene);
void AnimateLessonButtons(CompanyScene *scene, int lesson);
void StartLobbyZoom(CompanyScene *scene, int direction, int frames);

/* ---- The swinging sprites (classes CCompany::CSpriteAffine and
 * CSpriteAffineContainer) -------------------------------------------------- */

/* Makes a lobby door's sprite swing: UpdateSwingSprite turns it by a sine
 * that fades out while swingTime runs down from `time`, faster with a larger
 * `decay`. */
void StartSpriteSwing(CompanySwingSprite *sprite, int time, int decay)
{
    sprite->swingTime = time * 0xFFFF;
    sprite->swingLength = time * 0xFFFF;
    sprite->swingDecay = decay * 0xFF;
}

/* Constructor of the list that holds the two swinging sprites. */
SceneList *ConstructSwingSpriteList(SceneList *list)
{
    ConstructDisplayContainer(list);
    list->vtable = &gSwingSpriteListVtable;
    return list;
}

/* Its destructor. */
SceneList *DestructSwingSpriteList(SceneList *list)
{
    DestructDisplayContainerBase(list);
    return list;
}

/* Destructor of a swinging sprite. */
CompanySwingSprite *DestructSwingSprite(CompanySwingSprite *swing)
{
    DestructSpriteImage(swing->sprite.image);
    DestructSoundPlayer(swing->sprite.sound);
    DestructMotion(swing->sprite.motion);
    return swing;
}

/* ---- The scene ----------------------------------------------------------- */

/* Loads everything the company screen needs and enters the room kept in
 * gCompanyRoom. Runs when the screen opens and when it is resumed. */
void SetUpCompanyScene(CompanyScene *scene)
{
    int room = target_021a2b5d;

    ReleaseCompanySceneResources(scene);
    InitializeScenePromptControls(scene);
    LoadMessageBank(gMessageBank, COMPANY_MESSAGE_BANK);
    LoadCompanyMessages(scene);
    ReadJobStates(scene);
    LoadCompanyTilemaps(scene);
    InitCompanyLabels(&scene->labels);
    InitCanvasSurface(&scene->jobThumbnail, 12, 8);
    AllocPalette(scene->palettes[2], 256);
    SetUpCompanyRoomDisplay(scene, room);
    LoadCompanySpriteFiles(scene);
    LoadCompanyRoomGraphics(scene, room);
    BuildCompanyWidgetTree(scene);
    EnterCompanyRoom(scene, room);
    scene->showNotice = 0;
}

/* End of the fade between two rooms (and 15 other callbacks): puts the old
 * room away and enters the one in the control's id (nextRoom for the
 * fade). */
void SwitchCompanyRoom(CompanyScene *scene, CompanySprite *control)
{
    int room;

    ResetMenuModeWidgets(scene, target_021a2b5d);
    room = control->id;
    target_021a2b5d = room;
    SetUpCompanyRoomDisplay(scene, room);
    LoadCompanyRoomGraphics(scene, room);
    EnterCompanyRoom(scene, room);
}

/* Shows or hides the sprites of all rooms. */
void ShowCompanyRoomSprites(CompanyScene *scene, int visible)
{
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_LOBBY], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_ZOOM], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_JOBS], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_JOB_DETAIL], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_JOB_LIST], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_CLASS], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_LESSONS], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_LIST], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_8], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_STEPS], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_DOJO], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_PROBLEM], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_12], visible);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_HINT], visible);
}

/* Jobs room, on entering: jobSprites[1] pops up from below the screen to
 * its place, with a wobble. */
void PopUpJobSprite(CompanyScene *scene, CompanySprite *sprite)
{
    PlaceDisplayObject(sprite, 30, 192);
    PushShownMotionKeyframe(sprite->motion, 0, -1, 0, 78, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(sprite->motion, 12, -1, 0, 78, MOTION_CURVE_WOBBLE_FAST);
    PushShownMotionKeyframe(sprite->motion, 24, -1, 0, 19, MOTION_CURVE_HOLD);
}

/* Lobby: zooms the picture in (1, through a door) or out (2, back from a
 * room) over 16 frames; the swinging sprites and the cursor are hidden
 * meanwhile. */
void ZoomLobby(CompanyScene *scene, int direction)
{
    StartLobbyZoom(scene, direction, 16);
    SetWidgetListVisibility(&scene->lists[COMPANY_GROUP_ZOOM], 0);
    SetControlVisibility(&scene->lobbySprites[COMPANY_LOBBY_CURSOR], 0);
    SetControlVisibility(&scene->lobbySprites[COMPANY_LOBBY_EXTRA], 0);
}

/* ---- The lessons room ----------------------------------------------------- */

/* lessonSprites[9]: the cursor on the selected lesson. */
#define LESSON_SELECTION 9

/* The three lesson buttons, here lesson 1, Ladybug: unless the lesson is
 * selected already, moves the cursor to the pressed button in 8 frames,
 * animates it, and has the details panel slide in with the lesson's text. */
void PressGameLesson1(CompanyScene *scene, CompanySprite *button)
{
    if (gCompanyLesson != 0) {
        MoveDisplayObjectToObject(&scene->lessonSprites[LESSON_SELECTION], button, 8, MOTION_CURVE_EASE_OUT);
        gCompanyLesson = 0;
        AnimateLessonButtons(scene, 0);
        scene->detailPending = 1;
        PlaySoundEffect(scene->base.sounds[0], COMPANY_SOUND_SELECT);
    }
}

/* Lesson 2, Balloon POP! */
void PressGameLesson2(CompanyScene *scene, CompanySprite *button)
{
    if (gCompanyLesson != 1) {
        MoveDisplayObjectToObject(&scene->lessonSprites[LESSON_SELECTION], button, 8, MOTION_CURVE_EASE_OUT);
        gCompanyLesson = 1;
        AnimateLessonButtons(scene, 1);
        scene->detailPending = 1;
        PlaySoundEffect(scene->base.sounds[0], COMPANY_SOUND_SELECT);
    }
}

/* Lesson 3, Butterflies. */
void PressGameLesson3(CompanyScene *scene, CompanySprite *button)
{
    if (gCompanyLesson != 2) {
        MoveDisplayObjectToObject(&scene->lessonSprites[LESSON_SELECTION], button, 8, MOTION_CURVE_EASE_OUT);
        gCompanyLesson = 2;
        AnimateLessonButtons(scene, 2);
        scene->detailPending = 1;
        PlaySoundEffect(scene->base.sounds[0], COMPANY_SOUND_SELECT);
    }
}

/* ---- Other ---------------------------------------------------------------- */

/* The sample of this frame, or of the recording while one is played;
 * wwdiy/system.h does not name the field yet (TouchInput + 0x808). */
#define TOUCH_CURRENT(input) ((TouchSample *)(input)->pad808)

/* The y of the touch now: the list's scroll handle follows it. */
int GetCurrentTouchY(TouchInput *input)
{
    TouchSample *sample;

    if (input->playing == 1)
        sample = GetTouchHistoryEntry(input, 0);
    else
        sample = TOUCH_CURRENT(input);
    return sample->y;
}

/* Explanation room: shows the technique's number (hintSprites[1] and [2])
 * and the sprite after it. */
void ShowHintNumber(CompanyScene *scene)
{
    SetControlVisibility(&scene->hintSprites[COMPANY_HINT_NUMBER], 1);
    SetControlVisibility(&scene->hintSprites[COMPANY_HINT_NUMBER + 1], 1);
    SetControlVisibility(&scene->hintSprites[COMPANY_HINT_NUMBER + 2], 1);
}
