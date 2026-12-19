/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMakerTabContent ov012_021e5c40_usa_m2c_sweep_dsi12_byte
#define gSaveManagerHigh target_021cad24
#define ClearGameBackground target_020302c0
#define InitGameSongPatterns target_020304f0
#define ClearGameCommand target_020307c4
#define DrawGameStartPictures target_021e7014
#define RefreshMakerArtButtons target_021e8460
#define QueueCanvasToVram target_01ff87cc
#define PlaySoundEffect target_02005ba4
#define ResetAllMicrogameObjects target_02030688
#define ClearAllWinConditions target_0203075c
#define StopSongPreview target_021e2acc
#define ShowMakerTabPreview target_021e7150
#define DrawCommandText target_021e74ec
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshMakerPartButtons target_021e7c8c
#define MoveMakerArtCursor target_021e8370
#define DrawSongOverviewNotes target_021e8c5c
#define UpdateSongOverviewMarks target_021e914c
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef int s32;
typedef short s16;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"

s32 QueueCanvasToVram();
s32 PlaySoundEffect();
s32 ClearGameBackground();
s32 InitGameSongPatterns();
s32 ResetAllMicrogameObjects();
s32 ClearAllWinConditions();
s32 ClearGameCommand();
s32 StopSongPreview();
s32 DrawGameStartPictures();
s32 ShowMakerTabPreview();
s32 DrawCommandText();
s32 DrawCreationModeBackgrounds();
s32 RefreshMakerPartButtons();
s32 MoveMakerArtCursor();
s32 RefreshMakerArtButtons();
s32 DrawSongOverviewNotes();
s32 UpdateSongOverviewMarks();
extern s32 *MAKER_GAME_SYMBOL;
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gMakerAssemblyItem;
extern s32 gMakerArtItem;
s32 GetSpriteTileNumber();

/* Resets the part of the game the tab shows, then redraws the screen:
 * art tab with the background chosen: ClearGameBackground and the
 * start pictures; music tab: stops the preview and resets the song
 * (InitGameSongPatterns); assembly tab, item 0: every object and slot,
 * the start pictures and the preview; item 1: ClearGameCommand and the
 * command text. Plays MAKER_SOUND_CLEARED. */
void ResetMakerTabContent(MicrogameMaker *scene) {
    s16 tab;

    tab = scene->tabGroup.selected;
    switch (tab) {
    case MAKER_TAB_ART:
        if (gMakerArtItem == MAKER_ART_BACKGROUND) {
            ClearGameBackground(gSaveManagerHigh.writeRecord);
            DrawGameStartPictures(scene);
            RefreshMakerArtButtons(scene);
            MoveMakerArtCursor(scene, 0);
        }
        break;
    case MAKER_TAB_MUSIC:
        StopSongPreview(scene, 0);
        InitGameSongPatterns(gSaveManagerHigh.writeRecord);
        DrawSongOverviewNotes(scene);
        UpdateSongOverviewMarks(scene);
        break;
    case MAKER_TAB_ASSEMBLY:
        if (gMakerAssemblyItem == 0) {
            ResetAllMicrogameObjects(MAKER_GAME_SYMBOL);
            ClearAllWinConditions(MAKER_GAME_SYMBOL);
            DrawGameStartPictures(scene);
            QueueCanvasToVram(&scene->smallScenePicture, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, GetSpriteTileNumber(scene->assemblyItems[0].image) << 7);
            ShowMakerTabPreview(scene);
            RefreshMakerArtButtons(scene);
        } else {
            ClearGameCommand(gSaveManagerHigh.writeRecord);
            DrawCommandText(scene);
        }
        break;
    }
    DrawCreationModeBackgrounds(scene);
    RefreshMakerPartButtons(scene);
    PlaySoundEffect(scene->sound, MAKER_SOUND_CLEARED);
}
