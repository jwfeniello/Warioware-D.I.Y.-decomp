/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnCommand ov024_021ec2e0_usa_layout
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
#define SetControlVisibility target_0200ea20
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define ShowOrbulonOverlay target_021ef674
#define gScreens target_020c94f4
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int LoadSceneBackgroundCharData();
int LoadTileResourceAt();
int SetControlVisibility();
int ShowOrbulonOverlay();

/* gOrbulonMainOpenCharacters[0] and gOrbulonSubOpenCharacters[0]: the
 * compiler reached both from one address, that of a table before them. */
#define FIRST_MAIN_OPEN_CHARACTERS gOrbulonMainOpenRedFiles[(0x021f0500 - 0x021f04a8) / 4]
#define FIRST_SUB_OPEN_CHARACTERS gOrbulonMainOpenRedFiles[(0x021f0560 - 0x021f04a8) / 4]

/* The command text comes: hides the rocket, the height and the sky and
 * shows the first picture of the smoke that will part before the microgame
 * (OrbulonStage_UpdateCommand). */
void OrbulonStage_OnCommand(OrbulonStage *stage) {
    int mainSky;
    int subSky;
    int i;

    gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG2;
    gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG2;
    for (i = 0; i < STAGE_SCORE_DIGITS; i++)
        SetControlVisibility(&stage->heightDigits[i], 0);
    SetControlVisibility(&stage->rocket, 0);
    LoadSceneBackgroundCharData(TARGET_MAIN_BG1, FIRST_MAIN_OPEN_CHARACTERS, 0, 1);
    mainSky = stage->sky;
    switch (mainSky) {
    case ORBULON_SKY_BLUE:
        LoadTileResourceAt(&gMainBg1, 0, stage->mainOpen);
        break;
    case ORBULON_SKY_RED:
        LoadTileResourceAt(&gMainBg1, 0, stage->mainOpenRed);
        break;
    default:
        LoadTileResourceAt(&gMainBg1, 0, stage->mainOpenViolet);
        break;
    }
    LoadSceneBackgroundCharData(TARGET_SUB_BG1, FIRST_SUB_OPEN_CHARACTERS, 0, 1);
    subSky = stage->sky;
    switch (subSky) {
    case ORBULON_SKY_BLUE:
        LoadTileResourceAt(&gSubBg1, 0, stage->subOpen);
        break;
    case ORBULON_SKY_RED:
        LoadTileResourceAt(&gSubBg1, 0, stage->subOpenRed);
        break;
    default:
        LoadTileResourceAt(&gSubBg1, 0, stage->subOpenViolet);
        break;
    }
    stage->shownMainBg2 = ORBULON_NO_PICTURE;
    stage->shownSubBg2 = ORBULON_NO_PICTURE;
    ShowOrbulonOverlay(stage, 0);
}
