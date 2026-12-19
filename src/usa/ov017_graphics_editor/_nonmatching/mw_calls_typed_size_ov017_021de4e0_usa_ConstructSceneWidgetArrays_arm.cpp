/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructGraphicsEditorPaintScene ov017_021de4e0_usa_ConstructSceneWidgetArrays
#define ConstructArrayElements target_020b5f70
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define ConstructDisplayContainerB target_0200feb4
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructDisplayButton target_02011b58
#define ConstructRadioButtonContainer target_02011bc0
#define DestructDisplayButton target_020129c0
#define ConstructBitmapData target_02012a90
#define DestructBitmapData target_02012b0c
#define ConstructSoundPlayer target_02005b54
#define DestructDisplayContainer target_02012908
#define InitTileLayer target_0201683c
#define DestructImageBuffer target_01ff81fc
#define vtable_CGTGEditor_02203358 target_02203358
#define vtable_CGTGEditor target_022033b8
#define vtable_CGTGEditor_02203428 target_02203428
#define ConstructSceneBase target_02035084
#define ConstructTask target_0200138c
#define ConstructDisplayObjectB target_0200dcd0
#define ConstructDisplayFade target_02011f90
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define LoadOwnPatternsAndStamps target_021f605c
/* NAMES END */
#include "wwdiy/graphics_editor.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_02202c28[];
extern u8 vtable_CGTGEditor_02203358[];  /* the scene's vtable */
extern u8 vtable_CGTGEditor[];  /* its control's, at 0x38 */
extern u8 vtable_CGTGEditor_02203428[];  /* its task's, at 0x23E5C */
void ConstructSceneBase(void *, void *);
void ConstructArrayElements(void *, int, int, void (*)(void *), void (*)(void *));
void ConstructImageBuffer(void *);
void DestructImageBuffer(void *);
void ConstructTask(void *);
void ConstructSoundPlayer(void *);
void ConstructTilemap(void *);
void ConstructDisplayObjectB(void *);
void ConstructDisplayContainerB(void *);
void ConstructSpriteB(void *);
void ConstructDisplayButton(void *);
void ConstructRadioButtonContainer(void *);
void ConstructDisplayFade(void *);
void DestructSprite(void *);
void DestructDisplayContainer(void *);
void DestructDisplayButton(void *);
void ConstructBitmapData(void *);
void DestructBitmapData(void *);
void InitTileLayer(void *);
void ConstructMask(void *);
void ConstructEventProc(void *);
void LoadOwnPatternsAndStamps(void *);
}

/* Constructor of the paint screen: builds every member in order (this is the
 * layout GraphicsEditor gives), then clears the state. Start values other
 * than 0: the canvas takes touches, the view is centred on a 192 x 128
 * picture at zoom 1 (at most 16), the text colour is 1. At the end it loads
 * the player's own patterns and stamps. */
extern "C" GraphicsEditor *ConstructGraphicsEditorPaintScene(GraphicsEditor *editor) {
  GraphicsTileLayer *background, *layer, *subLayer;

  ConstructTask(&editor->vtable23E5C);
  ConstructSceneBase(editor, target_02202c28);
  editor->vtable = vtable_CGTGEditor_02203358;
  editor->vtable23E5C = vtable_CGTGEditor_02203428;
  editor->vtable38 = vtable_CGTGEditor;

  /* pictures and tilemaps */
  ConstructImageBuffer(editor->images2524);
  ConstructImageBuffer(&editor->images2524[1]);
  ConstructImageBuffer(&editor->glyphSurface);
  ConstructImageBuffer(&editor->onionSkin);
  ConstructImageBuffer(editor->promptImages);
  ConstructImageBuffer(&editor->promptImages[1]);
  ConstructImageBuffer(&editor->stampSheet);
  ConstructImageBuffer(&editor->stampImage);
  ConstructArrayElements(editor->colorIcons, 14, sizeof(GraphicsSurface), ConstructImageBuffer, DestructImageBuffer);
  ConstructArrayElements(editor->pageItemIcons, 11, sizeof(GraphicsSurface), ConstructImageBuffer, DestructImageBuffer);
  ConstructTilemap(editor->tilemaps);
  ConstructTilemap(&editor->tilemaps[1]);
  ConstructTilemap(&editor->tilemaps[2]);
  ConstructTilemap(&editor->tilemaps[3]);
  ConstructTilemap(&editor->tilemaps[4]);
  ConstructTilemap(&editor->tilemaps[5]);
  ConstructTilemap(&editor->tilemaps[6]);
  ConstructTilemap(&editor->tilemaps[7]);
  ConstructTilemap(&editor->tilemaps[8]);
  ConstructTilemap(&editor->tilemaps[9]);
  ConstructTilemap(&editor->tilemaps[10]);
  ConstructTilemap(&editor->tilemaps[11]);
  ConstructTilemap(&editor->tilemaps[12]);
  ConstructTilemap(&editor->tilemaps[13]);

  ConstructSoundPlayer(&editor->soundEffects);
  ConstructSoundPlayer(&editor->toolSound);
  ConstructSoundPlayer(&editor->strokeSound);
  ConstructSoundPlayer(&editor->canvasScrollSound);
  ConstructSoundPlayer(&editor->arrowScrollSound);

  /* the button groups and the widgets */
  ConstructRadioButtonContainer(&editor->toolGroup);
  ConstructArrayElements(editor->toolButtons, 10, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructRadioButtonContainer(&editor->shapeGroup);
  ConstructArrayElements(editor->shapeButtons, 9, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructRadioButtonContainer(&editor->stampCategoryGroup);
  ConstructArrayElements(editor->stampCategoryButtons, 5, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructRadioButtonContainer(&editor->textOptionGroup);
  ConstructArrayElements(editor->textOptionButtons, 5, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructRadioButtonContainer(&editor->selectionOptionGroup);
  ConstructArrayElements(editor->selectionOptionButtons, 2, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructRadioButtonContainer(&editor->tool9OptionGroup);
  ConstructArrayElements(editor->tool9OptionButtons, 5, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructRadioButtonContainer(&editor->colorGroup);
  ConstructArrayElements(editor->colorButtons, 14, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructSpriteB(&editor->colorMark);
  ConstructRadioButtonContainer(&editor->pageItemGroup);
  ConstructArrayElements(editor->pageItemButtons, 11, sizeof(GraphicsButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructSpriteB(&editor->pageItemMark);
  ConstructDisplayContainerB(&editor->buttonList);
  ConstructArrayElements(editor->buttons, 32, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->frameList);
  ConstructArrayElements(editor->frameWidgets, 18, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->toolPanelList);
  ConstructArrayElements(editor->toolPanel, 9, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->slidePanel);
  ConstructArrayElements(editor->slideWidgets, 6, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->playerList);
  ConstructArrayElements(editor->playerFrames, 4, sizeof(GraphicsWidgetList), ConstructDisplayContainerB, DestructDisplayContainer);
  ConstructArrayElements(editor->widgetsF358, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->objectFrameSprites, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->widgetsFED8, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->widgets10498, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->widgets10A58, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructSpriteB(editor->widgets11018);
  ConstructSpriteB(&editor->widgets11018[1]);
  ConstructSpriteB(&editor->widgets11018[2]);
  ConstructSpriteB(&editor->widgets11018[3]);
  ConstructDisplayContainerB(&editor->subPanelList);
  ConstructArrayElements(editor->subPanelWidgets, 3, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->textColorList);
  ConstructArrayElements(editor->textColorWidgets, 15, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->fontList);
  ConstructArrayElements(editor->fontWidgets, 9, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->speedList);
  ConstructArrayElements(editor->speedWidgets, 7, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->pickerList);
  ConstructArrayElements(editor->pickerWidgets, 37, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->pickerAnimationPanel);
  ConstructArrayElements(editor->lists180F8, 4, sizeof(GraphicsWidgetList), ConstructDisplayContainerB, DestructDisplayContainer);
  ConstructArrayElements(editor->widgets18458, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->framePreviewSprites, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->widgets18FD8, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->widgets19598, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructSpriteB(&editor->widget19B58);
  ConstructDisplayContainerB(&editor->pickerFramePanel);
  ConstructArrayElements(editor->pickerFrameSlots, 4, sizeof(GraphicsWidgetList), ConstructDisplayContainerB, DestructDisplayContainer);
  ConstructArrayElements(editor->widgets1A100, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->pickerFrames, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->widgets1AC80, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(editor->widgets1B240, 4, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);
  ConstructSpriteB(&editor->widget1B800);
  ConstructDisplayObjectB(&editor->canvasControl);
  ConstructMask(editor->canvasControl.object);
  ConstructDisplayFade(editor->gridControl);
  ConstructSpriteB(&editor->widget1BF04);
  ConstructEventProc(editor->textPanel);
  ConstructSpriteB(editor->toolCursors);
  ConstructSpriteB(&editor->toolCursors[1]);
  ConstructSpriteB(&editor->toolCursors[2]);
  ConstructSpriteB(&editor->toolCursors[3]);
  ConstructSpriteB(&editor->toolCursors[4]);
  ConstructArrayElements(editor->sweepWidgets, 2, sizeof(GraphicsWidget), ConstructSpriteB, DestructSprite);

  /* the canvases and the layers that show them */
  layer = editor->mainLayers;
  subLayer = editor->subLayers;
  do {
    InitTileLayer(layer);
    layer++;
  } while (layer < subLayer);
  background = &editor->backgroundLayer;
  do {
    InitTileLayer(subLayer);
    subLayer++;
  } while (subLayer < background);
  InitTileLayer(background);
  ConstructArrayElements(editor->canvas, 8, sizeof(GraphicsCanvas), ConstructBitmapData, DestructBitmapData);
  ConstructArrayElements(editor->mainCanvas, 4, sizeof(GraphicsCanvas), ConstructBitmapData, DestructBitmapData);
  ConstructArrayElements(editor->subCanvas, 4, sizeof(GraphicsCanvas), ConstructBitmapData, DestructBitmapData);
  ConstructBitmapData(&editor->backgroundCanvas);
  ConstructArrayElements(editor->framesWithoutSelection, 4, sizeof(GraphicsCanvas), ConstructBitmapData, DestructBitmapData);
  ConstructBitmapData(&editor->backgroundUnderObject);
  ConstructArrayElements(editor->loadedFrames, 4, sizeof(GraphicsCanvas), ConstructBitmapData, DestructBitmapData);
  ConstructArrayElements(editor->frameBackups, 4, sizeof(GraphicsCanvas), ConstructBitmapData, DestructBitmapData);

  editor->heap24C8 = 0;
  editor->heap24CC = 0;
  editor->spriteParams[0] = 0;
  editor->spriteParams[1] = 0;
  editor->heap24D8 = 0;
  editor->heap24DC = 0;
  *(int *)editor->pad24E0 = 0;
  *(int *)&editor->pad24E0[4] = 0;
  editor->heap24E8 = 0;
  editor->heap24EC = 0;
  *(int *)editor->pad24F0 = 0;
  *(int *)&editor->pad24F0[4] = 0;
  editor->fontFiles[0] = 0;
  editor->fontFiles[1] = 0;
  editor->fontFiles[2] = 0;
  editor->patternData = 0;
  editor->stampData = 0;

  /* tool state */
  editor->objectSize = 0;
  editor->toolStep = 0;
  editor->previousTool = 0;
  editor->savedTool = 0;
  editor->subEdit = 0;
  editor->subEditLarge = 0;
  editor->canvasChanged = 0;
  editor->undoAvailable = 0;
  editor->canvasTouchEnabled = 1;
  editor->effectRunning = 0;
  editor->undoSaved = 0;
  editor->touchSeen = 0;
  editor->undoDone = 0;
  editor->brushPanelShown = 0;
  editor->brushPanelSetting = 0;
  editor->patternTiled = 0;
  editor->animationPlaying = 0;
  editor->backgroundShown = 0;
  editor->onionSkinShown = 0;
  editor->selectionLifted = 0;
  *(int *)editor->pad1CDAC = 0;
  *(int *)&editor->pad1CDAC[4] = 0;
  editor->subPanelToggle = 0;
  editor->subPanelValue = 0;
  editor->pickerAnimation = 0;
  editor->pickerFrame = 0;
  editor->isMarioPaint = 0;
  *(int *)&editor->pad1CDC5[3] = 0;
  editor->patternsChanged = 0;
  editor->stampsChanged = 0;
  editor->zoomChanged = 0;
  editor->flag1CDCF = 0;
  *(int *)editor->pad1CDD0 = -1;

  /* the view: a whole background at zoom 1 until a picture is loaded */
  editor->canvasBuffer = 0;
  editor->viewX = 0;
  editor->viewY = 0;
  editor->targetScrollX = 96;
  editor->targetScrollY = 64;
  editor->canvasWidth = 192;
  editor->canvasHeight = 128;
  editor->scrollX = editor->targetScrollX;
  editor->scrollY = editor->targetScrollY;
  editor->imageWidth = editor->canvasWidth;
  editor->imageHeight = editor->canvasHeight;
  editor->savedTargetScrollX = editor->targetScrollX;
  editor->savedTargetScrollY = editor->targetScrollY;
  editor->scrollDirX = 0;
  editor->scrollDirY = 0;
  editor->edgeScrollX = 0;
  editor->edgeScrollY = 0;
  editor->zoom = 1;
  editor->savedZoom = 1;
  editor->fitZoom = 1;
  editor->zoomMax = 16;
  editor->zoomMin = 1;
  editor->zoomScale = (editor->zoom << 0xC);
  editor->zoomStep = 0;
  editor->rectX0 = 0;
  editor->rectY0 = 0;
  editor->rectX1 = 0;
  editor->rectY1 = 0;
  editor->selectionFrame = 0;
  editor->selectionRect[0] = 0;
  editor->selectionRect[1] = 0;
  editor->selectionRect[2] = 0;
  editor->selectionRect[3] = 0;
  editor->grabX = 0;
  editor->grabY = 0;
  editor->selectionMoveX = 0;
  editor->selectionMoveY = 0;
  *(int *)editor->pad1DDD4 = 0;
  *(int *)&editor->pad1DDD4[4] = 0;
  editor->viewMaxWidth = 0;
  editor->viewMaxHeight = 0;
  editor->arrowDirX = 0;
  editor->arrowDirY = 0;

  /* stamps and text */
  editor->glyphReady = 0;
  editor->glyphVramTarget = 0;
  editor->optionPage = 0;
  editor->savedOptionPage = 0;
  editor->optionToggle = 0;
  editor->optionValue = 0;
  editor->subEditItem = 0;
  editor->stampItem = 0;
  editor->stampItemPage = 0;
  editor->stampPage = 0;
  editor->savedStampPage = 0;
  editor->stampFlip = 0;
  editor->stampRotation = 0;
  editor->textItem = 0;
  editor->textItemPage = 0;
  editor->textPage = 0;
  editor->textToggle = 0;
  editor->textValue = 0;
  editor->fontSet = 0;
  editor->textCharSet = 0;
  editor->textColor = 1;
  editor->hintText = 0;
  editor->hintTextX = 0;
  editor->brushMask = 0;
  editor->selectionData = 0;
  editor->selectionWidth = 0;
  editor->selectionHeight = 0;
  editor->animationPlayingCopy = 0;
  editor->guideShown = 0;
  editor->subEditGuideShown = 0;
  editor->loadedRecord = 0;
  LoadOwnPatternsAndStamps(editor);
  return editor;
}