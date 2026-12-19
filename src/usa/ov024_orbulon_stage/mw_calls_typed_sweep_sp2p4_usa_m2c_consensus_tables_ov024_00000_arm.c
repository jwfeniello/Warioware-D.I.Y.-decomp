/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateCommand ov024_021ec474_usa_m2c_consensus_tables_sweep_sp2p4_array5
#define OrbulonStage_UpdateResult ov024_021ec710_usa_m2c_consensus_tables_sweep_sp2p4_array5
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
#define gScreens target_020c94f4
#define gSubBg1 target_021a0b34
#define LoadSceneBackgroundCharData target_02008a28
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

/* The smoke opens the screens to the microgame while the command shows: one
 * picture a tick (GPObOB, GPObOT), in the first ones with the sky of this
 * level; after the last the layer is hidden. */
void OrbulonStage_UpdateCommand(OrbulonStage *stage, int time) {
    int mainSky;
    int subSky;
    int step;

    step = STAGE_TICKS(time);
    if (step < ORBULON_MAIN_OPEN_STEPS) {
        LoadSceneBackgroundCharData(TARGET_MAIN_BG1, gOrbulonMainOpenCharacters[step], 0, 1);
        mainSky = stage->sky;
        if ((mainSky == ORBULON_SKY_BLUE) || (step >= ORBULON_MAIN_OPEN_SKY_STEPS)) {
            LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpen[step]);
        } else {
            switch (mainSky) {
            case ORBULON_SKY_BLUE:
                LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpen[step]);
                break;
            case ORBULON_SKY_RED:
                LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpenRed[step]);
                break;
            default:
                LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpenViolet[step]);
                break;
            }
        }
    } else {
        gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
    }
    if (step < ORBULON_SUB_OPEN_STEPS) {
        LoadSceneBackgroundCharData(TARGET_SUB_BG1, gOrbulonSubOpenCharacters[step], 0, 1);
        subSky = stage->sky;
        if ((subSky == ORBULON_SKY_BLUE) || (step >= ORBULON_SUB_OPEN_SKY_STEPS)) {
            LoadTileResourceAt(&gSubBg1, 0, &stage->subOpen[step]);
        } else {
            switch (subSky) {
            case ORBULON_SKY_BLUE:
                LoadTileResourceAt(&gSubBg1, 0, &stage->subOpen[step]);
                break;
            case ORBULON_SKY_RED:
                LoadTileResourceAt(&gSubBg1, 0, &stage->subOpenRed[step]);
                break;
            default:
                LoadTileResourceAt(&gSubBg1, 0, &stage->subOpenViolet[step]);
                break;
            }
        }
    } else {
        gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
    }
    gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
    gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG2;
}

/* The result: the same pictures backwards, from tick 10 down to 0; the
 * smoke closes over the microgame. */
void OrbulonStage_UpdateResult(OrbulonStage *stage, int time) {
    int mainSky;
    int subSky;
    int step;

    step = PLAY_RESULT_TICKS - STAGE_TICKS(time);
    if (step < ORBULON_MAIN_OPEN_STEPS) {
        LoadSceneBackgroundCharData(TARGET_MAIN_BG1, gOrbulonMainOpenCharacters[step], 0, 1);
        mainSky = stage->sky;
        if ((mainSky == ORBULON_SKY_BLUE) || (step >= ORBULON_MAIN_OPEN_SKY_STEPS)) {
            LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpen[step]);
        } else {
            switch (mainSky) {
            case ORBULON_SKY_BLUE:
                LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpen[step]);
                break;
            case ORBULON_SKY_RED:
                LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpenRed[step]);
                break;
            default:
                LoadTileResourceAt(&gMainBg1, 0, &stage->mainOpenViolet[step]);
                break;
            }
        }
        gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
    } else {
        gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
    }
    if (step < ORBULON_SUB_OPEN_STEPS) {
        LoadSceneBackgroundCharData(TARGET_SUB_BG1, gOrbulonSubOpenCharacters[step], 0, 1);
        subSky = stage->sky;
        if ((subSky == ORBULON_SKY_BLUE) || (step >= ORBULON_SUB_OPEN_SKY_STEPS)) {
            LoadTileResourceAt(&gSubBg1, 0, &stage->subOpen[step]);
        } else {
            switch (subSky) {
            case ORBULON_SKY_BLUE:
                LoadTileResourceAt(&gSubBg1, 0, &stage->subOpen[step]);
                break;
            case ORBULON_SKY_RED:
                LoadTileResourceAt(&gSubBg1, 0, &stage->subOpenRed[step]);
                break;
            default:
                LoadTileResourceAt(&gSubBg1, 0, &stage->subOpenViolet[step]);
                break;
            }
        }
        gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1;
        return;
    }
    gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
}
