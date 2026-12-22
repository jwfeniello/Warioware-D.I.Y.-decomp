typedef int s32;
typedef short s16;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

s32 ClearGameBackground();
s32 InitGameSongPatterns();
s32 ClearAllObjectsRules();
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
            ClearAllObjectsRules(MAKER_GAME_SYMBOL);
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
