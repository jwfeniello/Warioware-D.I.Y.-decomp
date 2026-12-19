/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructGraphicsEditorScene_021df994 ov017_021df994_usa_deleting
#define __cxa_vec_cleanup target_020b6020_a4
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44_a1
#define DestructDisplayContainer target_02012908_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructRadioButtonContainer target_02012a18_a1
#define DestructSoundPlayer target_02005b70_a1
#define DestructDisplayButton target_020129c0
#define DestructBitmapData target_02012b0c
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c_a1
#define DestructMotion target_0200cd04_a1
#define DestructSceneBase target_0203553c_a2
#define DestructEventProc target_02046c20_a1
#define DestructMask target_02045da8_a1
#define SaveOwnPatternsAndStamps target_021f61d4_a1
#define gGraphicsEditTarget target_021a2c94
#define vtable_CGTGEditor_02203358 target_02203358
#define vtable_CGTGEditor target_022033b8
#define vtable_CGTGEditor_02203428 target_02203428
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
extern "C" s32 FreeHeapLocked(void *);
extern "C" s32 DestructSoundPlayer(GraphicsSound *);
extern "C" s32 DestructMotion(void *);
extern "C" s32 DestructSprite(...);
extern "C" s32 target_02012898_a1(GraphicsWidget *); /* DestructSprite */
extern "C" s32 DestructDisplayButton(...);
extern "C" u32 *target_01ff81fc(...);          /* DestructImageBuffer */
extern "C" u32 *DestructImageBuffer(GraphicsSurface *);
extern "C" u32 *DestructTilemap(GraphicsImageC *);
extern "C" u32 *DestructRadioButtonContainer(GraphicsButtonGroup *);
extern "C" u32 *DestructBitmapData(...);
extern "C" u32 *target_02012b0c_a1(GraphicsCanvas *); /* DestructBitmapData */
extern "C" u32 *DestructEventProc(void *);
extern "C" s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern "C" u8 target_02202c28[]; /* passed to DestructSceneBase */
extern "C" u8 vtable_CGTGEditor_02203358[]; /* vtable at 0 */
extern "C" u8 vtable_CGTGEditor[]; /* vtable of the scene's control at 0x38 */
extern "C" u8 vtable_CGTGEditor_02203428[]; /* vtable at 0x23E5C */
extern "C" void *DestructSceneBase(void *, void *);
extern "C" void **DestructMask(void *);
extern "C" void __cxa_vec_cleanup(void *, s32, s32, void *);
/* The same functions under their plain link names. Not used here: the
 * native port build turns each alias (target_..._aN) into its plain name
 * and drops the alias declarations, so the calls need these. */
/* __cxa_vec_cleanup, variadic: the destructors passed to it have different types. */
extern "C" void target_020b6020(...);
extern "C" u32 *target_02008c44(GraphicsImageC *); /* DestructTilemap */
extern "C" u32 *target_02012a18(GraphicsButtonGroup *); /* DestructRadioButtonContainer */
extern "C" s32 target_02005b70(GraphicsSound *); /* DestructSoundPlayer */
extern "C" s32 target_0200274c(void *); /* FreeHeapLocked */
extern "C" s32 target_0200cd04(void *); /* DestructMotion */
extern "C" void *target_0203553c(void *, void *); /* DestructSceneBase */
extern "C" u32 *target_02046c20(void *); /* DestructEventProc */
extern "C" void **target_02045da8(void *); /* DestructMask */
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

  editor->vtable = vtable_CGTGEditor_02203358;
  editor->vtable23E5C = vtable_CGTGEditor_02203428;
  editor->vtable38 = vtable_CGTGEditor;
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
  __cxa_vec_cleanup(editor->frameBackups, 4, 0x80, DestructBitmapData);
  __cxa_vec_cleanup(editor->loadedFrames, 4, 0x80, DestructBitmapData);
  target_02012b0c_a1(&editor->backgroundUnderObject);
  __cxa_vec_cleanup(editor->framesWithoutSelection, 4, 0x80, DestructBitmapData);
  target_02012b0c_a1(&editor->backgroundCanvas);
  __cxa_vec_cleanup(editor->subCanvas, 4, 0x80, DestructBitmapData);
  __cxa_vec_cleanup(editor->mainCanvas, 4, 0x80, DestructBitmapData);
  __cxa_vec_cleanup(editor->canvas, 8, 0x80, DestructBitmapData);
  __cxa_vec_cleanup(editor->sweepWidgets, 2, 0x170, DestructSprite);
  target_02012898_a1(&editor->toolCursors[4]);
  target_02012898_a1(&editor->toolCursors[3]);
  target_02012898_a1(&editor->toolCursors[2]);
  target_02012898_a1(&editor->toolCursors[1]);
  target_02012898_a1(&editor->toolCursors[0]);
  DestructEventProc(editor->textPanel);
  target_02012898_a1(&editor->widget1BF04);
  DestructSoundPlayer(&editor->gridControlSound);
  DestructMotion(editor->gridControlMotion);
  DestructMask(editor->canvasControl.object);
  DestructSoundPlayer(&editor->canvasControl.sound);
  DestructMotion(editor->canvasControl.motion);
  target_02012898_a1(&editor->widget1B800);
  __cxa_vec_cleanup(editor->widgets1B240, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->widgets1AC80, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->pickerFrames, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->widgets1A100, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->pickerFrameSlots, 4, 0xd8, target_02012908);
  DestructDisplayContainer(&editor->pickerFramePanel);
  target_02012898_a1(&editor->widget19B58);
  __cxa_vec_cleanup(editor->widgets19598, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->widgets18FD8, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->framePreviewSprites, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->widgets18458, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->lists180F8, 4, 0xd8, target_02012908);
  DestructDisplayContainer(&editor->pickerAnimationPanel);
  __cxa_vec_cleanup(editor->pickerWidgets, 0x25, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->pickerList);
  __cxa_vec_cleanup(editor->speedWidgets, 7, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->speedList);
  __cxa_vec_cleanup(editor->fontWidgets, 9, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->fontList);
  __cxa_vec_cleanup(editor->textColorWidgets, 0xf, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->textColorList);
  __cxa_vec_cleanup(editor->subPanelWidgets, 3, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->subPanelList);
  target_02012898_a1(&editor->widgets11018[3]);
  target_02012898_a1(&editor->widgets11018[2]);
  target_02012898_a1(&editor->widgets11018[1]);
  target_02012898_a1(&editor->widgets11018[0]);
  __cxa_vec_cleanup(editor->widgets10A58, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->widgets10498, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->widgetsFED8, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->objectFrameSprites, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->widgetsF358, 4, 0x170, DestructSprite);
  __cxa_vec_cleanup(editor->playerFrames, 4, 0xd8, target_02012908);
  DestructDisplayContainer(&editor->playerList);
  __cxa_vec_cleanup(editor->slideWidgets, 6, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->slidePanel);
  __cxa_vec_cleanup(editor->toolPanel, 9, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->toolPanelList);
  __cxa_vec_cleanup(editor->frameWidgets, 0x12, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->frameList);
  __cxa_vec_cleanup(editor->buttons, 0x20, 0x170, DestructSprite);
  DestructDisplayContainer(&editor->buttonList);
  target_02012898_a1(&editor->pageItemMark);
  __cxa_vec_cleanup(editor->pageItemButtons, 0xb, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->pageItemGroup);
  target_02012898_a1(&editor->colorMark);
  __cxa_vec_cleanup(editor->colorButtons, 0xe, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->colorGroup);
  __cxa_vec_cleanup(editor->tool9OptionButtons, 5, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->tool9OptionGroup);
  __cxa_vec_cleanup(editor->selectionOptionButtons, 2, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->selectionOptionGroup);
  __cxa_vec_cleanup(editor->textOptionButtons, 5, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->textOptionGroup);
  __cxa_vec_cleanup(editor->stampCategoryButtons, 5, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->stampCategoryGroup);
  __cxa_vec_cleanup(editor->shapeButtons, 9, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->shapeGroup);
  __cxa_vec_cleanup(editor->toolButtons, 10, 0x174, DestructDisplayButton);
  DestructRadioButtonContainer(&editor->toolGroup);
  DestructSoundPlayer(&editor->arrowScrollSound);
  DestructSoundPlayer(&editor->canvasScrollSound);
  DestructSoundPlayer(&editor->strokeSound);
  DestructSoundPlayer(&editor->toolSound);
  DestructSoundPlayer(&editor->soundEffects);
  DestructTilemap(&editor->tilemaps[13]);
  DestructTilemap(&editor->tilemaps[12]);
  DestructTilemap(&editor->tilemaps[11]);
  DestructTilemap(&editor->tilemaps[10]);
  DestructTilemap(&editor->tilemaps[9]);
  DestructTilemap(&editor->tilemaps[8]);
  DestructTilemap(&editor->tilemaps[7]);
  DestructTilemap(&editor->tilemaps[6]);
  DestructTilemap(&editor->tilemaps[5]);
  DestructTilemap(&editor->tilemaps[4]);
  DestructTilemap(&editor->tilemaps[3]);
  DestructTilemap(&editor->tilemaps[2]);
  DestructTilemap(&editor->tilemaps[1]);
  DestructTilemap(&editor->tilemaps[0]);
  __cxa_vec_cleanup(editor->pageItemIcons, 0xb, 0x28, target_01ff81fc);
  __cxa_vec_cleanup(editor->colorIcons, 0xe, 0x28, target_01ff81fc);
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
