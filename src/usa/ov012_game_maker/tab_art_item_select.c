typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

 PlaySoundEffect();
 ShowMakerTabPreview();
 DrawCreationModeBackgrounds();
 ChooseMakerItemIcon();
 RefreshMakerPartButtons();
 MoveMakerArtCursor();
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
        ShowMakerTabPreview(scene);
        DrawCreationModeBackgrounds(scene);
        ChooseMakerItemIcon(scene);
        RefreshMakerPartButtons(scene);
        scene->copyCost = 1;
    }
    MoveMakerArtCursor(scene, 0);
    LayoutMakerAnimationPreviews(scene, gMakerArtItem - 1, 0);
    RefreshCreationPreviewWidgets(scene);
    UpdateMakerHelpText(scene);
}
