/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructGraphicsEditorScene_021f669c ov017_021f669c_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define DestructWidgetList_02012908 target_02012908
#define ConstructSceneBase target_02035084
#define DestructImageBuffer target_01ff81fc
#define ConstructResourceHandle target_0200138c
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define ConstructSceneMenuControls target_0203a888
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define gGraphicsSelectorObject target_021a2ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

/* Constructors of the member types; ConstructArrayElements(array, count,
 * size, constructor, destructor) runs one over an array. Declared without
 * parameters and returning int: declared void, the calls are scheduled
 * differently. */
int ConstructImageBuffer();
int DestructImageBuffer();
int ConstructResourceHandle();
int InitSoundHandle();
int ConstructSceneControlBase();
int ConstructMenuControlBaseB();
int ConstructWidgetList_02011758();
int ConstructListControl();
int DestructWidget_02012898();
int DestructWidgetList_02012908();
int InitWidgetArray();
int ConstructSceneBase();
int ConstructSceneMenuControls();
int ConstructSceneTextWidget();
int InitPromptSprite();
int ConstructArrayElements();
extern u8 target_02205888[]; /* passed to ConstructSceneBase */
extern u8 target_022059f8[]; /* vtable at 0 */
extern u8 target_02205a58[]; /* vtable of the scene's control at 0x38 */
extern u8 target_02205ac8[]; /* vtable at 0x1B230 */
extern s32 gGraphicsSelectorObject; /* object whose animations the object screen lists */

/* Constructor of the object screen: builds the scene base, installs the
 * three vtables, constructs every member in layout order (surfaces, images,
 * sound handles, widget lists each followed by their widgets, the text,
 * prompt and menu controls) and sets the initial state. */
GraphicsObjectMenu *ConstructGraphicsEditorScene_021f669c(GraphicsObjectMenu *menu) {
    ConstructResourceHandle(&menu->vtable1B230);
    ConstructSceneBase(menu, target_02205888);
    menu->vtable = target_022059f8;
    menu->vtable1B230 = target_02205ac8;
    menu->vtable38 = target_02205a58;
    ConstructImageBuffer(&menu->promptImage);
    ConstructArrayElements(menu->animationPreviews, 4, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&menu->images25A0[0]);
    ConstructImageBuffer(&menu->images25A0[1]);
    ConstructSceneControlBase(&menu->tilemaps[0]);
    ConstructSceneControlBase(&menu->tilemaps[1]);
    ConstructSceneControlBase(&menu->tilemaps[2]);
    ConstructSceneControlBase(&menu->tilemaps[3]);
    ConstructSceneControlBase(&menu->tilemaps[4]);
    ConstructSceneControlBase(&menu->tilemaps[5]);
    InitSoundHandle(&menu->soundEffects);
    InitSoundHandle(&menu->dragSound);
    ConstructMenuControlBaseB(&menu->menuList);
    ConstructArrayElements(menu->menuButtons, 0xA, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->animationList);
    ConstructArrayElements(menu->animationWidgets, 0x22, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->objectList);
    ConstructArrayElements(menu->objectWidgets, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->sizePickerList);
    ConstructArrayElements(menu->sizePickerWidgets, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->resizePanel);
    ConstructArrayElements(menu->resizeWidgets, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->slidePanel);
    ConstructArrayElements(menu->slideWidgets, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->modeIconList);
    ConstructArrayElements(&menu->modeIcon, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->sourceNameList);
    ConstructArrayElements(menu->sourceNameWidgets, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->framePanel);
    ConstructArrayElements(menu->framePanelWidgets, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->costList);
    ConstructArrayElements(menu->costWidgets, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->digitList);
    ConstructArrayElements(menu->digits, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->previewList);
    ConstructArrayElements(menu->previewFrames, 4, 0xD8, ConstructMenuControlBaseB, DestructWidgetList_02012908);
    ConstructArrayElements(menu->previewFrameSprites, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(&menu->previewSizeIcon);
    ConstructWidgetList_02011758(&menu->widgetBB18);
    ConstructArrayElements(menu->previewFrameNumbers, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(&menu->previewSpeedIcon);
    ConstructMenuControlBaseB(&menu->listC3B8);
    ConstructArrayElements(menu->listsC490, 4, 0xD8, ConstructMenuControlBaseB, DestructWidgetList_02012908);
    ConstructArrayElements(menu->widgetsC7F0, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(menu->widgetsCDB0, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(menu->animationPreviewSprites, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(menu->frameMarks, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->sizeIconList);
    ConstructArrayElements(&menu->sizeIcon, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(&menu->widgetF278);
    ConstructSceneTextWidget(menu->textWidget);
    ConstructListControl(menu->fadeControl);
    InitPromptSprite(menu->promptSprite);
    ConstructSceneMenuControls(&menu->nameEditor);
    InitWidgetArray(&menu->backgroundLayer);
    menu->heap24C8 = 0;
    menu->heap24CC = 0;
    menu->spriteParams[0] = 0;
    menu->spriteParams[1] = 0;
    menu->objectSize = 0;
    menu->copySourceAnimation = -1;
    menu->previewAnimates = 1;
    menu->frameCost = 1;
    gGraphicsSelectorObject = 0;
    menu->animation = 0;
    menu->selectorObject = 0;
    return menu;
}
