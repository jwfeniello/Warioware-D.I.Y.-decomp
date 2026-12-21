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
