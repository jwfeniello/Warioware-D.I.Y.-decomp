/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMakerTabContent ov012_021e5c40_usa_m2c_sweep_dsi12_byte
#define gSaveManagerHigh target_021cad24
#define ClearMicrogameScriptData target_020302c0
#define InitGameSongPatterns target_020304f0
#define ClearRecordFlags25 target_020307c4
#define DrawGameStartPictures target_021e7014
#define RefreshMakerArtButtons target_021e8460
#define QueueCanvasToVram target_01ff87cc
#define PlaySoundEffect target_02005ba4
#define ResetAllMicrogameObjects target_02030688
#define ResetAllMicrogameSlots target_0203075c
#define StopSongPreview target_021e2acc
#define LoadCreationObjectPreview target_021e7150
#define DrawCommandText target_021e74ec
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshMakerPartButtons target_021e7c8c
#define ShowCreationModeEntryControl target_021e8370
#define DrawSongOverviewNotes target_021e8c5c
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_maker.h"

 QueueCanvasToVram();
 PlaySoundEffect();
 ClearMicrogameScriptData();
 InitGameSongPatterns();
 ResetAllMicrogameObjects();
 ResetAllMicrogameSlots();
 ClearRecordFlags25();
 StopSongPreview();
 DrawGameStartPictures();
 LoadCreationObjectPreview();
 DrawCommandText();
 DrawCreationModeBackgrounds();
 RefreshMakerPartButtons();
 ShowCreationModeEntryControl();
 RefreshMakerArtButtons();
 DrawSongOverviewNotes();
 target_021e914c();
extern M2C_UNK *MAKER_GAME_SYMBOL;
extern M2C_UNK gSaveManagerHigh;
extern s32 gMakerAssemblyItem;
extern s32 gMakerArtItem;
s32 GetSpriteTileNumber();

/* Resets the part of the game the tab shows, then redraws the screen:
 * art tab with the background chosen: ClearMicrogameScriptData and the
 * start pictures; music tab: stops the preview and resets the song
 * (InitGameSongPatterns); assembly tab, item 0: every object and slot,
 * the start pictures and the preview; item 1: ClearRecordFlags25 and the
 * command text. Plays MAKER_SOUND_CLEARED. */
void ResetMakerTabContent(MicrogameMaker *scene) {
    s16 tab;

    tab = scene->tabGroup.selected;
    switch (tab) {
    case MAKER_TAB_ART:
        if (gMakerArtItem == MAKER_ART_BACKGROUND) {
            ClearMicrogameScriptData(M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET));
            DrawGameStartPictures(scene);
            RefreshMakerArtButtons(scene);
            ShowCreationModeEntryControl(scene, 0);
        }
        break;
    case MAKER_TAB_MUSIC:
        StopSongPreview(scene, 0);
        InitGameSongPatterns(M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET));
        DrawSongOverviewNotes(scene);
        target_021e914c(scene);
        break;
    case MAKER_TAB_ASSEMBLY:
        if (gMakerAssemblyItem == 0) {
            ResetAllMicrogameObjects(MAKER_GAME_SYMBOL);
            ResetAllMicrogameSlots(MAKER_GAME_SYMBOL);
            DrawGameStartPictures(scene);
            QueueCanvasToVram(&scene->smallScenePicture, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, GetSpriteTileNumber(scene->assemblyItems[0].image) << 7);
            LoadCreationObjectPreview(scene);
            RefreshMakerArtButtons(scene);
        } else {
            ClearRecordFlags25(M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET));
            DrawCommandText(scene);
        }
        break;
    }
    DrawCreationModeBackgrounds(scene);
    RefreshMakerPartButtons(scene);
    PlaySoundEffect(scene->sound, MAKER_SOUND_CLEARED);
}
