/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructGraphicsEditorPanel_021f6fd0 ov017_021f6fd0_usa_deleting
#define DestroyArray target_020b6020_a4
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908_a1
#define DestructImageBufferC target_02008c44_a1
#define DestroySoundHandle target_02005b70_a1
#define DestructImageBuffer target_01ff81fc_a1
#define gMessageBank target_021a2760
#define DestructSceneBase target_0203553c_a2
#define DestructMenuWidget target_0203aa6c_a1
#define FreeHeapLocked target_0200274c_a1
#define DestroyMemberAt20 target_0200cd04_a1
#define DestructTextPanel target_02046c20_a1
#define DestroySceneObject target_02045da8_a1
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Member destructors. Those passed to DestroyArray(array, count, size,
 * destructor) are declared a second time under their plain link name. */
extern "C" void *target_02012908(...);        /* DestructWidgetList_02012908 */
extern "C" void *DestructWidgetList_02012908(GraphicsWidgetList *);
extern "C" s32 **DestructMenuWidget(GraphicsTextEditor *);
extern "C" s32 FreeHeapLocked(void *);
extern "C" s32 DestroySoundHandle(GraphicsSound *);
extern "C" s32 DestroyMemberAt20(void *);
extern "C" s32 DestructWidget_02012898(...);
extern "C" s32 target_02012898_a1(GraphicsWidget *); /* DestructWidget_02012898 */
extern "C" u32 *target_01ff81fc(...);          /* DestructImageBuffer */
extern "C" u32 *DestructImageBuffer(GraphicsSurface *);
extern "C" u32 *DestructImageBufferC(GraphicsImageC *);
extern "C" u32 *DestructTextPanel(void *);
extern "C" u8 target_02205888[]; /* passed to DestructSceneBase */
extern "C" u8 target_022059f8[]; /* vtable at 0 */
extern "C" u8 target_02205a58[]; /* vtable of the scene's control at 0x38 */
extern "C" u8 target_02205ac8[]; /* vtable at 0x1B230 */
extern "C" void *DestructSceneBase(void *, void *);
extern "C" void **DestroySceneObject(void *);
extern "C" void DestroyArray(void *, s32, s32, void *);
/* The same functions under their plain link names. Not used here: the
 * native port build turns each alias (target_..._aN) into its plain name
 * and drops the alias declarations, so the calls need these. */
/* DestroyArray, variadic: the destructors passed to it have different types. */
extern "C" void target_020b6020(...);
extern "C" u32 *target_02008c44(GraphicsImageC *); /* DestructImageBufferC */
extern "C" s32 target_02005b70(GraphicsSound *); /* DestroySoundHandle */
extern "C" void *target_0203553c(void *, void *); /* DestructSceneBase */
extern "C" s32 **target_0203aa6c(GraphicsTextEditor *); /* DestructMenuWidget */
extern "C" s32 target_0200274c(void *); /* FreeHeapLocked */
extern "C" s32 target_0200cd04(void *); /* DestroyMemberAt20 */
extern "C" u32 *target_02046c20(void *); /* DestructTextPanel */
extern "C" void **target_02045da8(void *); /* DestroySceneObject */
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
  menu->vtable = target_022059f8;
  menu->vtable1B230 = target_02205ac8;
  menu->vtable38 = target_02205a58;
  FREE_BLOCK(menu->heap24C8);
  FREE_BLOCK(menu->heap24CC);
  gMessageBank.method_0200c390((s32)(0x10));
  gMessageBank.method_0200c390((s32)(0x11));
  gMessageBank.method_0200c390((s32)(0xe));
  gMessageBank.method_0200c390((s32)(0xf));
  DestructMenuWidget(&menu->nameEditor);
  DestructTextPanel(menu->promptSprite);
  DestroySoundHandle(&menu->fadeSound);
  DestroyMemberAt20(menu->fadeControl + 0x24);
  DestroySceneObject(menu->textWidget);
  target_02012898_a1(&menu->widgetF278);
  DestroyArray(&menu->sizeIcon, 1, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->sizeIconList);
  DestroyArray(menu->frameMarks, 0x10, 0x170, DestructWidget_02012898);
  DestroyArray(menu->animationPreviewSprites, 4, 0x170, DestructWidget_02012898);
  DestroyArray(menu->widgetsCDB0, 4, 0x170, DestructWidget_02012898);
  DestroyArray(menu->widgetsC7F0, 4, 0x170, DestructWidget_02012898);
  DestroyArray(menu->listsC490, 4, 0xd8, target_02012908);
  DestructWidgetList_02012908(&menu->listC3B8);
  target_02012898_a1(&menu->previewSpeedIcon);
  DestroyArray(menu->previewFrameNumbers, 4, 0x170, DestructWidget_02012898);
  target_02012898_a1(&menu->widgetBB18);
  target_02012898_a1(&menu->previewSizeIcon);
  DestroyArray(menu->previewFrameSprites, 4, 0x170, DestructWidget_02012898);
  DestroyArray(menu->previewFrames, 4, 0xd8, target_02012908);
  DestructWidgetList_02012908(&menu->previewList);
  DestroyArray(menu->digits, 4, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->digitList);
  DestroyArray(menu->costWidgets, 4, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->costList);
  DestroyArray(menu->framePanelWidgets, 2, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->framePanel);
  DestroyArray(menu->sourceNameWidgets, 2, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->sourceNameList);
  DestroyArray(&menu->modeIcon, 1, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->modeIconList);
  DestroyArray(menu->slideWidgets, 6, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->slidePanel);
  DestroyArray(menu->resizeWidgets, 3, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->resizePanel);
  DestroyArray(menu->sizePickerWidgets, 7, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->sizePickerList);
  DestroyArray(menu->objectWidgets, 0x10, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->objectList);
  DestroyArray(menu->animationWidgets, 0x22, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->animationList);
  DestroyArray(menu->menuButtons, 10, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&menu->menuList);
  DestroySoundHandle(&menu->dragSound);
  DestroySoundHandle(&menu->soundEffects);
  DestructImageBufferC(&menu->tilemaps[5]);
  DestructImageBufferC(&menu->tilemaps[4]);
  DestructImageBufferC(&menu->tilemaps[3]);
  DestructImageBufferC(&menu->tilemaps[2]);
  DestructImageBufferC(&menu->tilemaps[1]);
  DestructImageBufferC(&menu->tilemaps[0]);
  DestructImageBuffer(&menu->images25A0[1]);
  DestructImageBuffer(&menu->images25A0[0]);
  DestroyArray(menu->animationPreviews, 4, 0x28, target_01ff81fc);
  DestructImageBuffer(&menu->promptImage);
  DestructSceneBase(menu, target_02205888);
  OperatorDelete_02002878(menu);
  return menu;
}
