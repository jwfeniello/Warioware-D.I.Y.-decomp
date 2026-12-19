/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructGraphicsEditorPanel_021f6fd0 ov017_021f6fd0_usa_deleting
#define __cxa_vec_cleanup target_020b6020_a4
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908_a1
#define DestructTilemap target_02008c44_a1
#define DestructSoundPlayer target_02005b70_a1
#define DestructImageBuffer target_01ff81fc_a1
#define gMessageBank target_021a2760
#define DestructSceneBase target_0203553c_a2
#define DestructKeyboard target_0203aa6c_a1
#define FreeHeapLocked target_0200274c_a1
#define DestructMotion target_0200cd04_a1
#define DestructEventProc target_02046c20_a1
#define DestructMask target_02045da8_a1
#define vtable_CGTOEditor_022059f8 target_022059f8
#define vtable_CGTOEditor target_02205a58
#define vtable_CGTOEditor_02205ac8 target_02205ac8
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Member destructors. Those passed to __cxa_vec_cleanup(array, count, size,
 * destructor) are declared a second time under their plain link name. */
extern "C" void *target_02012908(...);        /* DestructDisplayContainer */
extern "C" void *DestructDisplayContainer(GraphicsWidgetList *);
extern "C" s32 **DestructKeyboard(GraphicsTextEditor *);
extern "C" s32 FreeHeapLocked(void *);
extern "C" s32 DestructSoundPlayer(GraphicsSound *);
extern "C" s32 DestructMotion(void *);
extern "C" s32 DestructSprite(...);
extern "C" s32 target_02012898_a1(GraphicsWidget *); /* DestructSprite */
extern "C" u32 *target_01ff81fc(...);          /* DestructImageBuffer */
extern "C" u32 *DestructImageBuffer(GraphicsSurface *);
extern "C" u32 *DestructTilemap(GraphicsImageC *);
extern "C" u32 *DestructEventProc(void *);
extern "C" u8 target_02205888[]; /* passed to DestructSceneBase */
extern "C" u8 vtable_CGTOEditor_022059f8[]; /* vtable at 0 */
extern "C" u8 vtable_CGTOEditor[]; /* vtable of the scene's control at 0x38 */
extern "C" u8 vtable_CGTOEditor_02205ac8[]; /* vtable at 0x1B230 */
extern "C" void *DestructSceneBase(void *, void *);
extern "C" void **DestructMask(void *);
extern "C" void __cxa_vec_cleanup(void *, s32, s32, void *);
/* The same functions under their plain link names. Not used here: the
 * native port build turns each alias (target_..._aN) into its plain name
 * and drops the alias declarations, so the calls need these. */
/* __cxa_vec_cleanup, variadic: the destructors passed to it have different types. */
extern "C" void target_020b6020(...);
extern "C" u32 *target_02008c44(GraphicsImageC *); /* DestructTilemap */
extern "C" s32 target_02005b70(GraphicsSound *); /* DestructSoundPlayer */
extern "C" void *target_0203553c(void *, void *); /* DestructSceneBase */
extern "C" s32 **target_0203aa6c(GraphicsTextEditor *); /* DestructKeyboard */
extern "C" s32 target_0200274c(void *); /* FreeHeapLocked */
extern "C" s32 target_0200cd04(void *); /* DestructMotion */
extern "C" u32 *target_02046c20(void *); /* DestructEventProc */
extern "C" void **target_02045da8(void *); /* DestructMask */
extern "C" void OperatorDelete_02002878(void *);

/* The message bank object (021a2760); method_0200c390 unloads a bank. */
struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 gMessageBank;

/* Frees a heap block and clears the pointer. */
#define FREE_BLOCK(field) \
  if ((field) != 0) { \
    FreeHeapLocked(field); \
    (field) = 0; \
  }

/* Deleting destructor of the object screen: the body of
 * DestructGraphicsEditorPanel_021f6b84 (vtables, heap blocks, message banks
 * 0x10, 0x11, 0xE and 0xF, every member in reverse order, the scene base),
 * then frees the object. */
extern "C" void * DeletingDestructGraphicsEditorPanel_021f6fd0(GraphicsObjectMenu *menu)
{
  menu->vtable = vtable_CGTOEditor_022059f8;
  menu->vtable1B230 = vtable_CGTOEditor_02205ac8;
  menu->vtable38 = vtable_CGTOEditor;
  FREE_BLOCK(menu->heap24C8);
  FREE_BLOCK(menu->heap24CC);
  gMessageBank.method_0200c390((s32)(0x10));
  gMessageBank.method_0200c390((s32)(0x11));
  gMessageBank.method_0200c390((s32)(0xe));
  gMessageBank.method_0200c390((s32)(0xf));
  DestructKeyboard(&menu->nameEditor);
  DestructEventProc(menu->promptSprite);
  DestructSoundPlayer(&menu->fadeSound);
  DestructMotion(menu->fadeControl + 0x24);
  DestructMask(menu->textWidget);
  target_02012898_a1(&menu->widgetF278);
  __cxa_vec_cleanup(&menu->sizeIcon, 1, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->sizeIconList);
  __cxa_vec_cleanup(menu->frameMarks, 0x10, 0x170, DestructSprite);
  __cxa_vec_cleanup(menu->animationPreviewSprites, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(menu->widgetsCDB0, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(menu->widgetsC7F0, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(menu->listsC490, 4, 0xd8, target_02012908);
  DestructDisplayContainer(&menu->listC3B8);
  target_02012898_a1(&menu->previewSpeedIcon);
  __cxa_vec_cleanup(menu->previewFrameNumbers, 4, 0x170, DestructSprite);
  target_02012898_a1(&menu->widgetBB18);
  target_02012898_a1(&menu->previewSizeIcon);
  __cxa_vec_cleanup(menu->previewFrameSprites, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(menu->previewFrames, 4, 0xd8, target_02012908);
  DestructDisplayContainer(&menu->previewList);
  __cxa_vec_cleanup(menu->digits, 4, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->digitList);
  __cxa_vec_cleanup(menu->costWidgets, 4, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->costList);
  __cxa_vec_cleanup(menu->framePanelWidgets, 2, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->framePanel);
  __cxa_vec_cleanup(menu->sourceNameWidgets, 2, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->sourceNameList);
  __cxa_vec_cleanup(&menu->modeIcon, 1, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->modeIconList);
  __cxa_vec_cleanup(menu->slideWidgets, 6, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->slidePanel);
  __cxa_vec_cleanup(menu->resizeWidgets, 3, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->resizePanel);
  __cxa_vec_cleanup(menu->sizePickerWidgets, 7, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->sizePickerList);
  __cxa_vec_cleanup(menu->objectWidgets, 0x10, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->objectList);
  __cxa_vec_cleanup(menu->animationWidgets, 0x22, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->animationList);
  __cxa_vec_cleanup(menu->menuButtons, 10, 0x170, DestructSprite);
  DestructDisplayContainer(&menu->menuList);
  DestructSoundPlayer(&menu->dragSound);
  DestructSoundPlayer(&menu->soundEffects);
  DestructTilemap(&menu->tilemaps[5]);
  DestructTilemap(&menu->tilemaps[4]);
  DestructTilemap(&menu->tilemaps[3]);
  DestructTilemap(&menu->tilemaps[2]);
  DestructTilemap(&menu->tilemaps[1]);
  DestructTilemap(&menu->tilemaps[0]);
  DestructImageBuffer(&menu->images25A0[1]);
  DestructImageBuffer(&menu->images25A0[0]);
  __cxa_vec_cleanup(menu->animationPreviews, 4, 0x28, target_01ff81fc);
  DestructImageBuffer(&menu->promptImage);
  DestructSceneBase(menu, target_02205888);
  OperatorDelete_02002878(menu);
  return menu;
}
