/* WarioWare D.I.Y. USA ov012 021e545c: redraw after an import (hand written). */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern "C" {
void RestoreMakerPanels(MicrogameMaker *scene);
void DrawWorkCreationTitle(void *label);
void DrawGameStartPictures(MicrogameMaker *scene);
void DrawMakerObjectIcons(MicrogameMaker *scene);
s32 GetFreeObjectTileCount(void *game);
void ShowArtCapacityDigits(MicrogameMaker *scene, s32 points);
void RefreshMakerArtButtons(MicrogameMaker *scene);
void LayoutMakerAnimationPreviews(MicrogameMaker *scene, s32 object, s32 onlyMarked);
void DrawSongOverviewNotes(MicrogameMaker *scene);
void UpdateSongOverviewMarks(MicrogameMaker *scene);
void PositionAssemblyCursor(MicrogameMaker *scene, s32 immediately);
void FreeHeapLocked();
void SetRomDirectory(void *directory);
s32 LoadFile(void *name, s32);
void NNS_G2dFontInitAuto(void *font, s32 file);
s32 GetGameCommand(void *game);
void DrawRemappedSpriteText(void *sprite, void *font, s32 text, s32, s32, s32);
void RefreshCreationModeScreen(MicrogameMaker *scene);
void SetMotionReverse(void *control, s32 active);
void PlaceDisplayObject(void *control, s32 x, s32 y);
void MoveDisplayObjectSidewaysThen(void *control, s32 x, s32 frames, s32, SceneCallback done);
void SetControlVisibility(void *control, s32 visible);
void StartDisplayFade(void *control, s32 direction, s32 frames, s32, s32);
void PlaySoundEffect(void *sound, s32 effect);
s32 GetMessageString(void *bank, s32 message);
void SizePromptToText(void *scene, void *tiles, s32 text, s32 firstTile, s32, s32 openSound, s32 closeSound, s32);
void ShowPromptSingleA(void *scene, SceneCallback onClose, SceneCallback onFirst);
void LoadScreenSoundGroup(void *sound, s32 id);
s32 IsSaveFlag2ClearOrEditLocked();
void PlayMusicOnce(void *sound, s32 id);

extern void *MAKER_GAME_SYMBOL;
extern s32 gMakerArtItem;
extern u8 str_Common_ov012[];        /* "Common" */
extern u8 str_OrderFont16_NFTR_ov012[];        /* "OrderFont16.NFTR" */
extern SceneCallback gMakerCallbacks[];
extern SceneCallback gNoCallback;
extern u8 gMakerImporting;
extern u8 gMessageBank[];
extern u8 gSound[];        /* the sound system, probably */

/* Prompt text: first BG1 character (SizePromptToText). */
#define PROMPT_TEXT_TILE 0x260

/* Run when the screen has faded out after an import (MAKER_CB_BACKGROUND_IMPORTED,
 * MAKER_CB_OBJECT_IMPORTED): redraws the hub from the game being edited
 * (title, start pictures, free capacity, art buttons, the animation
 * previews of the art item, song, command text in the reloaded font),
 * gives the object name and cost lists their redraw callbacks, slides the
 * capacity display in, fades in and opens "You imported a background!" or
 * "You imported an object!" with the import sound. */
void ShowMakerImportedPart(MicrogameMaker *scene)
{
    void **game;
    RestoreMakerPanels(scene);
    DrawWorkCreationTitle(&scene->fadeWidgets[1]);
    DrawGameStartPictures(scene);
    DrawMakerObjectIcons(scene);
    game = &MAKER_GAME_SYMBOL;
    ShowArtCapacityDigits(scene, GetFreeObjectTileCount(*game));
    RefreshMakerArtButtons(scene);
    LayoutMakerAnimationPreviews(scene, gMakerArtItem - 1, 0);
    DrawSongOverviewNotes(scene);
    UpdateSongOverviewMarks(scene);
    PositionAssemblyCursor(scene, 0);
    if (scene->fontFile != 0) {
        FreeHeapLocked();
        scene->fontFile = 0;
    }
    SetRomDirectory(str_Common_ov012);
    scene->fontFile = (void *)LoadFile(str_OrderFont16_NFTR_ov012, 0);
    NNS_G2dFontInitAuto(scene->font, (s32)scene->fontFile);
    DrawRemappedSpriteText(&scene->commandSprite, scene->font, GetGameCommand(*game), 0, 1, 1);
    RefreshCreationModeScreen(scene);

    { SceneCallback done = gMakerCallbacks[MAKER_CB_REDRAW_OBJECT_NAME]; done.adjust -= SCENE_CALLBACK_ADJUST; scene->objectNameList.done = done; }
    { SceneCallback done = gMakerCallbacks[MAKER_CB_REDRAW_COST]; done.adjust -= SCENE_CALLBACK_ADJUST; scene->costList.done = done; }
    SetMotionReverse(&scene->objectNameList, 0);
    SetMotionReverse(&scene->costList, 0);
    PlaceDisplayObject(&scene->capacityList, 0, 0);
    MoveDisplayObjectSidewaysThen(&scene->capacityList, 0x48, 8, 0, gNoCallback);
    SetMotionReverse(&scene->capacityList, 1);
    SetControlVisibility(&scene->fadeWidgets[3], gMakerImporting == 0 ? 1 : 0);
    SetControlVisibility(&scene->fadeWidgets[2], gMakerImporting == 0 ? 1 : 0);
    StartDisplayFade(&scene->fade, MAKER_FADE_IN, MAKER_FADE_FRAMES, 1, 1);
    PlaySoundEffect(scene->sound, MAKER_SOUND_IMPORTED);
    {
        s32 text = GetMessageString(gMessageBank, gMakerArtItem != MAKER_ART_BACKGROUND ? MAKER_MSG_IMPORTED_OBJECT : MAKER_MSG_IMPORTED_BACKGROUND);
        SizePromptToText(scene, &scene->promptTiles, text, PROMPT_TEXT_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 0x14);
    }
    ShowPromptSingleA(scene, gNoCallback, gNoCallback);
    LoadScreenSoundGroup(gSound, 0x16);
    if (IsSaveFlag2ClearOrEditLocked() != 0)
        PlayMusicOnce(gSound, 0x161);
}
}
