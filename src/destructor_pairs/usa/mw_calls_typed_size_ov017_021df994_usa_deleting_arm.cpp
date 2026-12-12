/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructGraphicsEditorScene_021df994 ov017_021df994_usa_deleting
#define DestroyArray target_020b6020_a4
#define DestructWidget_02012898 target_02012898
#define DestructImageBufferC target_02008c44_a1
#define DestructWidgetList_02012908 target_02012908_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructWidgetBase_02012a18 target_02012a18_a1
#define DestroySoundHandle target_02005b70_a1
#define DestructWidget_020129c0 target_020129c0
#define FreeImageBufferB target_02012b0c
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c_a1
#define DestroyMemberAt20 target_0200cd04_a1
#define DestructSceneBase target_0203553c_a2
#define DestructTextPanel target_02046c20_a1
#define DestroySceneObject target_02045da8_a1
#define SaveOwnPatternsAndStamps target_021f61d4_a1
#define gGraphicsEditTarget target_021a2c94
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
extern "C" s32 FreeHeapLocked(void *);
extern "C" s32 DestroySoundHandle(GraphicsSound *);
extern "C" s32 DestroyMemberAt20(void *);
extern "C" s32 DestructWidget_02012898(...);
extern "C" s32 target_02012898_a1(GraphicsWidget *); /* DestructWidget_02012898 */
extern "C" s32 DestructWidget_020129c0(...);
extern "C" u32 *target_01ff81fc(...);          /* DestructImageBuffer */
extern "C" u32 *DestructImageBuffer(GraphicsSurface *);
extern "C" u32 *DestructImageBufferC(GraphicsImageC *);
extern "C" u32 *DestructWidgetBase_02012a18(GraphicsButtonGroup *);
extern "C" u32 *FreeImageBufferB(...);
extern "C" u32 *target_02012b0c_a1(GraphicsCanvas *); /* FreeImageBufferB */
extern "C" u32 *DestructTextPanel(void *);
extern "C" s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern "C" u8 target_02202c28[]; /* passed to DestructSceneBase */
extern "C" u8 target_02203358[]; /* vtable at 0 */
extern "C" u8 target_022033b8[]; /* vtable of the scene's control at 0x38 */
extern "C" u8 target_02203428[]; /* vtable at 0x23E5C */
extern "C" void *DestructSceneBase(void *, void *);
extern "C" void **DestroySceneObject(void *);
extern "C" void DestroyArray(void *, s32, s32, void *);
/* The same functions under their plain link names. Not used here: the
 * native port build turns each alias (target_..._aN) into its plain name
 * and drops the alias declarations, so the calls need these. */
/* DestroyArray, variadic: the destructors passed to it have different types. */
extern "C" void target_020b6020(...);
extern "C" u32 *target_02008c44(GraphicsImageC *); /* DestructImageBufferC */
extern "C" u32 *target_02012a18(GraphicsButtonGroup *); /* DestructWidgetBase_02012a18 */
extern "C" s32 target_02005b70(GraphicsSound *); /* DestroySoundHandle */
extern "C" s32 target_0200274c(void *); /* FreeHeapLocked */
extern "C" s32 target_0200cd04(void *); /* DestroyMemberAt20 */
extern "C" void *target_0203553c(void *, void *); /* DestructSceneBase */
extern "C" u32 *target_02046c20(void *); /* DestructTextPanel */
extern "C" void **target_02045da8(void *); /* DestroySceneObject */
extern "C" void target_021f61d4(GraphicsEditor *); /* SaveOwnPatternsAndStamps */
extern "C" void SaveOwnPatternsAndStamps(GraphicsEditor *);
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

/* Deleting destructor of the paint screen: the body of
 * DestructGraphicsEditorScene_021df070, then the object is freed. */
extern "C" void * DeletingDestructGraphicsEditorScene_021df994(GraphicsEditor *editor)
{
  void *block;
  int i;

  editor->vtable = target_02203358;
  editor->vtable23E5C = target_02203428;
  editor->vtable38 = target_022033b8;
  SaveOwnPatternsAndStamps(editor);
  FREE_BLOCK(editor->heap24C8);
  FREE_BLOCK(editor->heap24CC);
  FREE_BLOCK(editor->heap24D8);
  FREE_BLOCK(editor->heap24DC);
  FREE_BLOCK(editor->heap24E8);
  FREE_BLOCK(editor->heap24EC);
  i = 0;
  do {
    block = editor->fontFiles[i];
    if (block != 0) {
      FreeHeapLocked(block);
      editor->fontFiles[i] = 0;
    }
    i = i + 1;
  } while (i < 3);
  FREE_BLOCK(editor->loadedRecord);
  FREE_BLOCK(editor->patternData);
  FREE_BLOCK(editor->stampData);
  gMessageBank.method_0200c390((s32)(0xe));
  gMessageBank.method_0200c390((s32)(0xf));
  /* Edit targets 3-5 (IsSceneModeInRange3To5) also loaded banks 0x34 and 0x35. */
  if (gGraphicsEditTarget - 3U <= 2) {
    gMessageBank.method_0200c390((s32)(0x34));
    gMessageBank.method_0200c390((s32)(0x35));
  }
  DestroyArray(editor->frameBackups, 4, 0x80, FreeImageBufferB);
  DestroyArray(editor->loadedFrames, 4, 0x80, FreeImageBufferB);
  target_02012b0c_a1(&editor->backgroundUnderObject);
  DestroyArray(editor->framesWithoutSelection, 4, 0x80, FreeImageBufferB);
  target_02012b0c_a1(&editor->backgroundCanvas);
  DestroyArray(editor->subCanvas, 4, 0x80, FreeImageBufferB);
  DestroyArray(editor->mainCanvas, 4, 0x80, FreeImageBufferB);
  DestroyArray(editor->canvas, 8, 0x80, FreeImageBufferB);
  DestroyArray(editor->sweepWidgets, 2, 0x170, DestructWidget_02012898);
  target_02012898_a1(&editor->toolCursors[4]);
  target_02012898_a1(&editor->toolCursors[3]);
  target_02012898_a1(&editor->toolCursors[2]);
  target_02012898_a1(&editor->toolCursors[1]);
  target_02012898_a1(&editor->toolCursors[0]);
  DestructTextPanel(editor->textPanel);
  target_02012898_a1(&editor->widget1BF04);
  DestroySoundHandle(&editor->gridControlSound);
  DestroyMemberAt20(editor->gridControlMotion);
  DestroySceneObject(editor->canvasControl.object);
  DestroySoundHandle(&editor->canvasControl.sound);
  DestroyMemberAt20(editor->canvasControl.motion);
  target_02012898_a1(&editor->widget1B800);
  DestroyArray(editor->widgets1B240, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->widgets1AC80, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->pickerFrames, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->widgets1A100, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->pickerFrameSlots, 4, 0xd8, target_02012908);
  DestructWidgetList_02012908(&editor->pickerFramePanel);
  target_02012898_a1(&editor->widget19B58);
  DestroyArray(editor->widgets19598, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->widgets18FD8, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->framePreviewSprites, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->widgets18458, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->lists180F8, 4, 0xd8, target_02012908);
  DestructWidgetList_02012908(&editor->pickerAnimationPanel);
  DestroyArray(editor->pickerWidgets, 0x25, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->pickerList);
  DestroyArray(editor->speedWidgets, 7, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->speedList);
  DestroyArray(editor->fontWidgets, 9, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->fontList);
  DestroyArray(editor->textColorWidgets, 0xf, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->textColorList);
  DestroyArray(editor->subPanelWidgets, 3, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->subPanelList);
  target_02012898_a1(&editor->widgets11018[3]);
  target_02012898_a1(&editor->widgets11018[2]);
  target_02012898_a1(&editor->widgets11018[1]);
  target_02012898_a1(&editor->widgets11018[0]);
  DestroyArray(editor->widgets10A58, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->widgets10498, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->widgetsFED8, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->objectFrameSprites, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->widgetsF358, 4, 0x170, DestructWidget_02012898);
  DestroyArray(editor->playerFrames, 4, 0xd8, target_02012908);
  DestructWidgetList_02012908(&editor->playerList);
  DestroyArray(editor->slideWidgets, 6, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->slidePanel);
  DestroyArray(editor->toolPanel, 9, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->toolPanelList);
  DestroyArray(editor->frameWidgets, 0x12, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->frameList);
  DestroyArray(editor->buttons, 0x20, 0x170, DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->buttonList);
  target_02012898_a1(&editor->pageItemMark);
  DestroyArray(editor->pageItemButtons, 0xb, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->pageItemGroup);
  target_02012898_a1(&editor->colorMark);
  DestroyArray(editor->colorButtons, 0xe, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->colorGroup);
  DestroyArray(editor->tool9OptionButtons, 5, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->tool9OptionGroup);
  DestroyArray(editor->selectionOptionButtons, 2, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->selectionOptionGroup);
  DestroyArray(editor->textOptionButtons, 5, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->textOptionGroup);
  DestroyArray(editor->stampCategoryButtons, 5, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->stampCategoryGroup);
  DestroyArray(editor->shapeButtons, 9, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->shapeGroup);
  DestroyArray(editor->toolButtons, 10, 0x174, DestructWidget_020129c0);
  DestructWidgetBase_02012a18(&editor->toolGroup);
  DestroySoundHandle(&editor->arrowScrollSound);
  DestroySoundHandle(&editor->canvasScrollSound);
  DestroySoundHandle(&editor->strokeSound);
  DestroySoundHandle(&editor->toolSound);
  DestroySoundHandle(&editor->soundEffects);
  DestructImageBufferC(&editor->tilemaps[13]);
  DestructImageBufferC(&editor->tilemaps[12]);
  DestructImageBufferC(&editor->tilemaps[11]);
  DestructImageBufferC(&editor->tilemaps[10]);
  DestructImageBufferC(&editor->tilemaps[9]);
  DestructImageBufferC(&editor->tilemaps[8]);
  DestructImageBufferC(&editor->tilemaps[7]);
  DestructImageBufferC(&editor->tilemaps[6]);
  DestructImageBufferC(&editor->tilemaps[5]);
  DestructImageBufferC(&editor->tilemaps[4]);
  DestructImageBufferC(&editor->tilemaps[3]);
  DestructImageBufferC(&editor->tilemaps[2]);
  DestructImageBufferC(&editor->tilemaps[1]);
  DestructImageBufferC(&editor->tilemaps[0]);
  DestroyArray(editor->pageItemIcons, 0xb, 0x28, target_01ff81fc);
  DestroyArray(editor->colorIcons, 0xe, 0x28, target_01ff81fc);
  DestructImageBuffer(&editor->stampImage);
  DestructImageBuffer(&editor->stampSheet);
  DestructImageBuffer(&editor->promptImages[1]);
  DestructImageBuffer(&editor->promptImages[0]);
  DestructImageBuffer(&editor->onionSkin);
  DestructImageBuffer(&editor->glyphSurface);
  DestructImageBuffer(&editor->images2524[1]);
  DestructImageBuffer(&editor->images2524[0]);
  DestructSceneBase(editor, target_02202c28);
  OperatorDelete_02002878(editor);
  return editor;
}
