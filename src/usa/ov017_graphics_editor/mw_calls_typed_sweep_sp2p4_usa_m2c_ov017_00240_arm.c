/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructGraphicsEditorScene_021f669c ov017_021f669c_usa_m2c_sweep_sp2p4_byte
#define __cxa_vec_ctor target_020b5f70
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define ConstructDisplayContainerB target_0200feb4
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructSoundPlayer target_02005b54
#define DestructDisplayContainer target_02012908
#define ConstructSceneBase target_02035084
#define DestructImageBuffer target_01ff81fc
#define ConstructTask target_0200138c
#define ConstructDisplayFade target_02011f90
#define InitTileLayer target_0201683c
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define vtable_CGTOEditor_022059f8 target_022059f8
#define vtable_CGTOEditor target_02205a58
#define vtable_CGTOEditor_02205ac8 target_02205ac8
#define gGraphicsSelectorObject target_021a2ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

/* Constructors of the member types; __cxa_vec_ctor(array, count,
 * size, constructor, destructor) runs one over an array. Declared without
 * parameters and returning int: declared void, the calls are scheduled
 * differently. */
int ConstructImageBuffer();
int DestructImageBuffer();
int ConstructTask();
int ConstructSoundPlayer();
int ConstructTilemap();
int ConstructDisplayContainerB();
int ConstructSpriteB();
int ConstructDisplayFade();
int DestructSprite();
int DestructDisplayContainer();
int InitTileLayer();
int ConstructSceneBase();
int ConstructKeyboard();
int ConstructMask();
int ConstructEventProc();
int __cxa_vec_ctor();
extern u8 target_02205888[]; /* passed to ConstructSceneBase */
extern u8 vtable_CGTOEditor_022059f8[]; /* vtable at 0 */
extern u8 vtable_CGTOEditor[]; /* vtable of the scene's control at 0x38 */
extern u8 vtable_CGTOEditor_02205ac8[]; /* vtable at 0x1B230 */
extern s32 gGraphicsSelectorObject; /* object whose animations the object screen lists */

/* Constructor of the object screen: builds the scene base, installs the
 * three vtables, constructs every member in layout order (surfaces, images,
 * sound handles, widget lists each followed by their widgets, the text,
 * prompt and menu controls) and sets the initial state. */
GraphicsObjectMenu *ConstructGraphicsEditorScene_021f669c(GraphicsObjectMenu *menu) {
    ConstructTask(&menu->vtable1B230);
    ConstructSceneBase(menu, target_02205888);
    menu->vtable = vtable_CGTOEditor_022059f8;
    menu->vtable1B230 = vtable_CGTOEditor_02205ac8;
    menu->vtable38 = vtable_CGTOEditor;
    ConstructImageBuffer(&menu->promptImage);
    __cxa_vec_ctor(menu->animationPreviews, 4, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&menu->images25A0[0]);
    ConstructImageBuffer(&menu->images25A0[1]);
    ConstructTilemap(&menu->tilemaps[0]);
    ConstructTilemap(&menu->tilemaps[1]);
    ConstructTilemap(&menu->tilemaps[2]);
    ConstructTilemap(&menu->tilemaps[3]);
    ConstructTilemap(&menu->tilemaps[4]);
    ConstructTilemap(&menu->tilemaps[5]);
    ConstructSoundPlayer(&menu->soundEffects);
    ConstructSoundPlayer(&menu->dragSound);
    ConstructDisplayContainerB(&menu->menuList);
    __cxa_vec_ctor(menu->menuButtons, 0xA, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->animationList);
    __cxa_vec_ctor(menu->animationWidgets, 0x22, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->objectList);
    __cxa_vec_ctor(menu->objectWidgets, 0x10, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->sizePickerList);
    __cxa_vec_ctor(menu->sizePickerWidgets, 7, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->resizePanel);
    __cxa_vec_ctor(menu->resizeWidgets, 3, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->slidePanel);
    __cxa_vec_ctor(menu->slideWidgets, 6, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->modeIconList);
    __cxa_vec_ctor(&menu->modeIcon, 1, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->sourceNameList);
    __cxa_vec_ctor(menu->sourceNameWidgets, 2, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->framePanel);
    __cxa_vec_ctor(menu->framePanelWidgets, 2, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->costList);
    __cxa_vec_ctor(menu->costWidgets, 4, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->digitList);
    __cxa_vec_ctor(menu->digits, 4, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->previewList);
    __cxa_vec_ctor(menu->previewFrames, 4, 0xD8, ConstructDisplayContainerB, DestructDisplayContainer);
    __cxa_vec_ctor(menu->previewFrameSprites, 4, 0x170, ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&menu->previewSizeIcon);
    ConstructSpriteB(&menu->widgetBB18);
    __cxa_vec_ctor(menu->previewFrameNumbers, 4, 0x170, ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&menu->previewSpeedIcon);
    ConstructDisplayContainerB(&menu->listC3B8);
    __cxa_vec_ctor(menu->listsC490, 4, 0xD8, ConstructDisplayContainerB, DestructDisplayContainer);
    __cxa_vec_ctor(menu->widgetsC7F0, 4, 0x170, ConstructSpriteB, DestructSprite);
    __cxa_vec_ctor(menu->widgetsCDB0, 4, 0x170, ConstructSpriteB, DestructSprite);
    __cxa_vec_ctor(menu->animationPreviewSprites, 4, 0x170, ConstructSpriteB, DestructSprite);
    __cxa_vec_ctor(menu->frameMarks, 0x10, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->sizeIconList);
    __cxa_vec_ctor(&menu->sizeIcon, 1, 0x170, ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&menu->widgetF278);
    ConstructMask(menu->textWidget);
    ConstructDisplayFade(menu->fadeControl);
    ConstructEventProc(menu->promptSprite);
    ConstructKeyboard(&menu->nameEditor);
    InitTileLayer(&menu->backgroundLayer);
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
