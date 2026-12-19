/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnScoreScreen ov026_021eb064_usa_ApplySceneResources
#define PlaySoundIfEnabled target_02005b84
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define SetRomDirectory target_0200136c
#define ShowTvGameOverSet target_021ebe70
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
int IsSaveFlag2ClearOrEditLocked(TvStage *), GetPaletteIndexForTarget(int target);
void LoadPaletteFile(PaletteBuffer *palette, char *file, int),
    SetRomDirectory(char *folder), ShowTvGameOverSet(TvStage *stage),
    PlaySoundIfEnabled(unsigned char *player, int sound);
}

/* onScoreScreen (slot 72): behind the score panel stands the television
 * switched off, in the greyed "Gameover" pictures, with the result music. */
extern "C" void TvStage_OnScoreScreen(TvStage *stage) {
  if (IsSaveFlag2ClearOrEditLocked(stage)) {
    switch (stage->series) {
    case TV_SERIES_DIY: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_RESULT); break;
    case TV_SERIES_DIAMOND: PlaySoundIfEnabled(stage->play.music, TV_MUSIC2_RESULT); break;
    case TV_SERIES_MIX: PlaySoundIfEnabled(stage->play.music, TV_MUSIC3_RESULT); break;
    default: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_RESULT); break;
    }
  }
  SetRomDirectory(gTvFolder);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gTvGameOverPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gTvGameOverPaletteFile, 0);
  ShowTvGameOverSet(stage);
}
