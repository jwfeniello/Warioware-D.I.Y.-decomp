/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameEditorScene_021de4e0 ov019_021de4e0_usa_m2c_sweep_sp2p4_natural
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructDisplaySprite target_020322c4
#define InitSoundHandle target_02005b54
#define InitWidgetArray target_0201683c
#define ConstructPaletteResource target_02007930
#define ConstructMenuWidget target_02012a90
#define ConstructMicrogameDisplay target_02033220
#define MI_CpuFill8 target_0209561c
#define DestructImageBuffer target_01ff81fc
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ConstructResourceHandle target_0200138c
#define ClearFiveWords target_02001c34
#define InitTextStringBuffer target_0200c034
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructListControl target_02011f90
#define DestructWidgetParts_0203237c target_0203237c
#define ConstructSceneBase target_02035084
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
/* NAMES END */
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 ConstructImageBuffer();
 DestructImageBuffer();
 ConstructMicrogameRuntime_01ff9bc0();
 ConstructResourceHandle();
 ClearFiveWords();
 InitSoundHandle();
 ConstructPaletteResource();
 ConstructSceneControlBase();
 InitTextStringBuffer();
 ConstructWidget_0200dcd0();
 ConstructMenuControlBaseB();
 ConstructWidgetList_02011758();
 ConstructListControl();
 DestructWidget_02012898();
 ConstructMenuWidget();
 InitWidgetArray();
 ConstructDisplaySprite();
 DestructWidgetParts_0203237c();
 ConstructMicrogameDisplay();
 ConstructSceneBase();
 ConstructSceneTextWidget();
 InitPromptSprite();
 MI_CpuFill8();
 ConstructArrayElements();
extern M2C_UNK target_0220be54;
/* The editor's three vtables: the scene, its resource base (0x5FEDC) and
 * its control (0x38). */
extern M2C_UNK target_0220c104;
extern M2C_UNK target_0220c164;
extern M2C_UNK target_0220c1d4;

/* Constructs the editor scene: every panel (0xD8 bytes) followed by its
 * array of 0x170-byte controls, the sprites, the preview runtime and its two
 * displays, then sets the starting values of the editing state. This layout
 * is the source of MicrogameEditor in wwdiy/microgame_editor.h. */
MicrogameEditor * ConstructMicrogameEditorScene_021de4e0(MicrogameEditor *editor) {
    s32 i;

    ConstructResourceHandle(&editor->resourceVtable);
    ConstructSceneBase(editor, &target_0220be54);
    editor->vtable = &target_0220c104;
    editor->resourceVtable = &target_0220c1d4;
    editor->control.vtable = &target_0220c164;
    ConstructPaletteResource(editor->palettes[0]);
    ConstructPaletteResource(editor->palettes[1]);
    ConstructImageBuffer(editor->images[0]);
    ConstructImageBuffer(editor->images[1]);
    ConstructImageBuffer(editor->images[2]);
    ConstructImageBuffer(editor->images[3]);
    ConstructImageBuffer(editor->images[4]);
    ConstructImageBuffer(editor->images[5]);
    ConstructArrayElements(editor->objectImages, EDITOR_OBJECTS, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(editor->images2848[0]);
    ConstructImageBuffer(editor->images2848[1]);
    ConstructImageBuffer(editor->images2848[2]);
    ConstructImageBuffer(editor->images2848[3]);
    ConstructSceneControlBase(editor->tilemaps[0]);
    ConstructSceneControlBase(editor->tilemaps[1]);
    ConstructSceneControlBase(editor->tilemaps[2]);
    ConstructSceneControlBase(editor->tilemaps[3]);
    ConstructSceneControlBase(editor->tilemaps[4]);
    ConstructSceneControlBase(editor->tilemaps[5]);
    ConstructSceneControlBase(editor->tilemaps[6]);
    ConstructSceneControlBase(editor->tilemaps[7]);
    ConstructSceneControlBase(editor->tilemaps[8]);
    ConstructSceneControlBase(editor->tilemaps[9]);
    ConstructSceneControlBase(editor->tilemaps[10]);
    ConstructSceneControlBase(editor->tilemaps[11]);
    InitSoundHandle(editor->soundEffects);
    InitSoundHandle(editor->sound29E0);
    InitSoundHandle(editor->sound29E8);
    ConstructMenuControlBaseB(&editor->panel29F0);
    ConstructArrayElements(editor->controls2AC8, 30, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panel55E8);
    ConstructArrayElements(editor->controls56C0, 9, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panel63B0);
    ConstructArrayElements(editor->controls6488, 7, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->topBar);
    ConstructArrayElements(editor->topBarButtons, 6, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panel7810);
    ConstructArrayElements(editor->controls78E8, 2, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->firstTabPanel);
    ConstructWidget_0200dcd0(editor->widget7CA0);
    ConstructWidgetList_02011758(&editor->control7D68);
    ConstructArrayElements(editor->controls7ED8, EDITOR_OBJECTS, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(editor->controls9468, EDITOR_OBJECTS, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->objectPanel);
    ConstructArrayElements(editor->objectButtons, 32, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->objectInfoPanel);
    ConstructArrayElements(editor->objectInfoControls, 12, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructDisplaySprite(&editor->artPreview);
    ConstructMenuControlBaseB(&editor->previewPanel);
    ConstructMenuControlBaseB(&editor->panelECD8);
    ConstructArrayElements(editor->controlsEDB0, 4, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panelF370);
    ConstructArrayElements(&editor->controlF448, 1, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructDisplaySprite(&editor->spriteF5B8);
    ConstructDisplaySprite(&editor->spriteF6D0);
    ConstructMenuControlBaseB(&editor->panelF7E8);
    ConstructArrayElements(editor->controlsF8C0, 3, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructDisplaySprite(&editor->spriteFD10);
    ConstructMenuControlBaseB(&editor->panelFE28);
    ConstructArrayElements(editor->controlsFF00, 11, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructDisplaySprite(&editor->sprite10ED0);
    ConstructMenuControlBaseB(&editor->examplePanel);
    ConstructArrayElements(editor->exampleControls, 5, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panel117F0);
    ConstructArrayElements(&editor->control118C8, 1, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panel11A38);
    ConstructArrayElements(&editor->control11B10, 1, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->listPanelA);
    ConstructArrayElements(editor->listControlsA, 7, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->listPanelB);
    ConstructArrayElements(editor->listControlsB, 22, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->rulePanel);
    ConstructArrayElements(editor->ruleButtons, 8, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->ruleItemPanel);
    ConstructArrayElements(editor->ruleItemButtons, 13, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->optionPanel);
    ConstructArrayElements(editor->optionButtons, 11, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->rowPanel);
    ConstructArrayElements(editor->rowButtons, 5, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->artPanel);
    ConstructArrayElements(editor->artSlotPreviews, 4, sizeof(EditorSprite), ConstructDisplaySprite, DestructWidgetParts_0203237c);
    ConstructArrayElements(editor->artButtons, 33, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->artPlaybackPanel);
    ConstructArrayElements(editor->artPlaybackButtons, 10, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->timePanel);
    ConstructArrayElements(editor->timeControls, 5, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->timeCounter);
    ConstructArrayElements(editor->timeCounterControls, 5, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->timeRangePanel);
    ConstructArrayElements(editor->timeRangeControls, 6, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->rangeStartCounter);
    ConstructArrayElements(editor->rangeStartCounterControls, 5, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->rangeEndCounter);
    ConstructArrayElements(editor->rangeEndCounterControls, 5, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->positionPanel);
    ConstructArrayElements(editor->positionControls, 3, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructDisplaySprite(&editor->positionSprite);
    ConstructDisplaySprite(&editor->referenceSprite);
    ConstructMenuControlBaseB(&editor->areaPanel);
    ConstructArrayElements(&editor->areaControl, 1, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->directionPanel);
    ConstructDisplaySprite(&editor->sprite1F860);
    ConstructArrayElements(editor->directionButtons, 11, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->speedPanel);
    ConstructArrayElements(editor->speedButtons, 6, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(editor->confirmRowMarkers, 2, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->confirmPanel);
    ConstructMenuControlBaseB(&editor->panel21678);
    ConstructMenuControlBaseB(&editor->panel21750);
    ConstructArrayElements(editor->controls21828, EDITOR_OBJECTS, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(&editor->control22DB8, 1, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panel22F28);
    ConstructArrayElements(editor->controls23000, 2, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(editor->controls232E0, EDITOR_OBJECTS, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(editor->controls24870, EDITOR_OBJECTS, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(editor->controls25E00, EDITOR_OBJECTS, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->panel27390);
    ConstructArrayElements(editor->controls27468, 40, sizeof(EditorControl), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructSceneTextWidget(editor->textWidget);
    ConstructListControl(editor->listControl);
    ConstructWidgetList_02011758(&editor->control2B2B4);
    InitPromptSprite(editor->promptSprite);
    ClearFiveWords(&editor->state);
    ConstructMenuWidget(editor->canvas2B878);
    ConstructMenuWidget(editor->canvas2B8F8);
    InitWidgetArray(editor->tileGraphics[0]);
    InitWidgetArray(editor->tileGraphics[1]);
    InitWidgetArray(editor->tileGraphics[2]);
    ConstructMicrogameRuntime_01ff9bc0(&editor->runtime);
    ConstructMicrogameDisplay(&editor->stageDisplay);
    ConstructMicrogameDisplay(&editor->ruleDisplay);
    InitTextStringBuffer(editor->textBuffer);
    i = 0;
    editor->words24C8[0] = 0;
    editor->words24C8[1] = 0;
    editor->words24C8[4] = 0;
    editor->words24C8[5] = 0;
    editor->words24C8[2] = 0;
    editor->words24C8[3] = 0;
    editor->words24C8[6] = 0;
    editor->words24C8[7] = 0;
    editor->tab = 0;
    editor->playbackSpeed = 1;
    editor->toggle2B74C = 0;
    do {
        editor->objectOrder[i] = 0;
        i += 1;
    } while (i < EDITOR_OBJECTS);
    editor->example = 0;
    editor->musicVolume = 0x7F;
    editor->pad2B764 = 0;
    editor->cursorShown = 1;
    editor->object = -1;
    editor->rule = 0;
    MI_CpuFill8(&editor->editingRule, 0, sizeof(SavedRule));
    MI_CpuFill8(&editor->editingWinGroup, 0, sizeof(SavedWinConditionGroup));
    editor->conditionIndex = 0;
    editor->actionIndex = 0;
    editor->newRule = 0;
    editor->newItem = 0;
    editor->actionChanged = 0;
    editor->editingCondition = 0;
    editor->previewArt = 4;
    editor->option = 2;
    editor->artSpeed = 2;
    editor->savedArea[0] = 0x60;
    editor->savedArea[1] = 0x40;
    editor->savedArea[2] = 0x60;
    editor->savedArea[3] = 0x40;
    editor->item = 0;
    editor->pickedOption = 0;
    editor->pickedValue = 0;
    editor->chosenObject = -1;
    editor->chosenArt = 0;
    editor->angle = 0;
    editor->chosenSpeed = 0;
    editor->pad2B828 = 0;
    editor->motionPreview = 0;
    editor->areaLeft = 0;
    editor->areaTop = 0;
    editor->areaRight = 0;
    editor->areaBottom = 0;
    editor->areaMoveStart[0] = 0;
    editor->areaMoveStart[1] = 0;
    editor->areaMoveStart[2] = 0;
    editor->areaMoveStart[3] = 0;
    editor->areaMoving = 0;
    editor->savedListScroll = 0;
    editor->pad2B854 = 0;
    editor->listScroll = 0;
    editor->listScrollTarget = 0;
    editor->listRows = 0;
    editor->listRowOffset = 0;
    editor->listVisibleRows = 0;
    editor->scrollDragStart = 0;
    editor->scrollTrackLength = 0;
    editor->scrollLightTimer = 0;
    return editor;
}

