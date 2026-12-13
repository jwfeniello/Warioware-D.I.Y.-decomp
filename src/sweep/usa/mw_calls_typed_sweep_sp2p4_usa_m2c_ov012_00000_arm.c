/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMakerTab ov012_021e1a78_usa_m2c_sweep_sp2p4_byte
#define SelectArtItem ov012_021e2a04_usa_m2c_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
#define LoadCreationObjectPreview target_021e7150
#define DrawCreationModeBackgrounds target_021e787c
#define ChooseMakerItemIcon target_021e7b80
#define RefreshMakerPartButtons target_021e7c8c
#define ShowCreationModeEntryControl target_021e8370
#define RefreshCreationPreviewWidgets target_021e8574
#define LayoutMakerAnimationPreviews target_021e896c
#define RefreshCreationModeScreen target_021e9884
#define UpdateMakerHelpText target_021e9b10
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

 PlaySoundEffect();
 LoadCreationObjectPreview();
 DrawCreationModeBackgrounds();
 ChooseMakerItemIcon();
 RefreshMakerPartButtons();
 ShowCreationModeEntryControl();
 RefreshCreationPreviewWidgets();
 LayoutMakerAnimationPreviews();
 RefreshCreationModeScreen();
 UpdateMakerHelpText();
extern s32 gMakerObject;
extern s32 gMakerArtItem;
extern s32 gMakerTab;

/* Tab group callback: plays the tab sound and, when another tab was
 * chosen, makes it gMakerTab and redraws the screen for it. */
void SelectMakerTab(MicrogameMaker *scene) {
    s16 tab;

    PlaySoundEffect(scene->sound, MAKER_SOUND_TAB);
    tab = scene->tabGroup.selected;
    if (gMakerTab == tab) {
        return;
    }
    gMakerTab = (s32) tab;
    RefreshCreationModeScreen(scene);
}

/* Art button press handler: makes the pressed button's item (its id) the
 * art item, remembering the previous one, and moves the cursor and the
 * previews to it. Outside a copy the preview, backgrounds, icon and status
 * are redrawn too. */
void SelectArtItem(MicrogameMaker *scene, MakerWidget *button) {
    u8 item;

    if (gMakerArtItem == button->id) {
        return;
    }
    scene->previousArtItem = (s32) gMakerArtItem;
    item = button->id;
    gMakerArtItem = (s32) item;
    gMakerObject = item - 1;
    PlaySoundEffect(scene->sound, MAKER_SOUND_SELECT);
    if (scene->copySourceItem == MAKER_NO_ITEM) {
        LoadCreationObjectPreview(scene);
        DrawCreationModeBackgrounds(scene);
        ChooseMakerItemIcon(scene);
        RefreshMakerPartButtons(scene);
        scene->copyCost = 1;
    }
    ShowCreationModeEntryControl(scene, 0);
    LayoutMakerAnimationPreviews(scene, gMakerArtItem - 1, 0);
    RefreshCreationPreviewWidgets(scene);
    UpdateMakerHelpText(scene);
}
