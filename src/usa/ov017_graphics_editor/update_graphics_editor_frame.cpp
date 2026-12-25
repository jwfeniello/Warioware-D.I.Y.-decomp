#include "wwdiy/canvas.h"
#include "wwdiy/display.h"
#include "wwdiy/graphics_editor.h"
#include "wwdiy/key_input.h"
#include "wwdiy/menu_ui.h"
#include "wwdiy/microgame.h"
#include "wwdiy/save.h"
#include "wwdiy/save_access.h"
#include "wwdiy/scene.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

/* A sample of the touch history. */
struct TouchPoint {
  u16 x, y, touching;
};

/* The parts of the edited game that this file changes: where each object
 * stands on the screen, and how long the game was drawn on. */
struct EditedGameView {
  u8 pad0[GAME_OBJECT_RECORDS];
  SavedObject objects[15];
  u8 padB8FC[GAME_EDIT_STATS - 0xb8fc];
  u32 editFrames[3]; /* [0] art, [1] music, [2] rules */
};

extern "C" {
void DrawEditorGlyphWithSprite(GraphicsEditor *, int target);
int GetSpriteTileNumber(void *image);
void QueueCanvasToVramDmaCopy(GraphicsSurface *, int target, int offset, int vramOffset, int size);
void OnGraphicsCanvasTouchDrag(GraphicsEditor *, GraphicsCanvasControl *);
void UpdateCanvasEdgeScroll(GraphicsEditor *, GraphicsCanvasControl *);
void SetEntryAnimation(GraphicsWidget *, int state, int offset);
void PlaySoundOnce(GraphicsSound *, int sound);
void StopSoundPlayer(GraphicsSound *, int fadeFrames);
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *);
void DrawSelectionFrame(GraphicsEditor *);
void ClampS8_021e4680(s8 *value, int low, int high);
void ClampInt_021e4664(int *value, int low, int high);
void UpdateGraphicsMenuObjects(GraphicsEditor *, int);
void CopyBackgroundUnderObject(GraphicsEditor *);
void SetCanvasScrollButtonsVisible(GraphicsEditor *);
void SprayCanvasBrush(GraphicsCanvas *, int x, int y, int color);
int GetCanvasClearColor(GraphicsEditor *);
void CopyCanvasLayerBuffer(GraphicsCanvas *to, GraphicsCanvas *from);
void BlitCanvasBrush(GraphicsCanvas *, int x, int y);
void SnapSelectionRect(GraphicsEditor *);
/* Dashes of colorA and colorB that move with *phase. */
void DrawDashedCanvasRectangle(GraphicsCanvas *, int left, int top, int right, int bottom, int colorA, int colorB,
                               int *phase);
void DrawDashedCanvasLine(GraphicsCanvas *, int x0, int y0, int x1, int y1, int colorA, int colorB, int *phase);
void DrawDashedCanvasEllipse(GraphicsCanvas *, int left, int top, int right, int bottom, int colorA, int colorB,
                             int *phase);
int GetObjectArtFrameCount(u8 *game, int object, int animation);
void QueueTileLayerUpload(GraphicsTileLayer *);
TouchPoint *GetTouchHistoryEntry(u8 *touch, int age);
void DrawNextMessageGlyph(GraphicsEditor *);
void UpdatePromptPaletteCycle(GraphicsEditor *, int target, int frameTime);
void UpdateCanvasZoom(GraphicsEditor *);
int CountDownIdleTimer(GraphicsEditor *);
void IncrementCounter(GraphicsEditor *, int kind);
extern KeyInput gKeyInput;
extern u8 gTouchInput[];
extern const u16 gTextSizes[]; /* [textSize]: 16, 24, 32 pixels */
extern int gGraphicsEditTarget, gGraphicsEditObject, gGraphicsEditFrame, gGraphicsEditAnimation;
}

#pragma always_inline on

/* D-pad and buttons: each direction works on both sides of the stylus. */
#define KEY_A 0x001
#define KEY_B 0x002
#define KEY_RIGHT 0x010
#define KEY_LEFT 0x020
#define KEY_UP 0x040
#define KEY_DOWN 0x080
#define KEY_X 0x400
#define KEY_Y 0x800

/* GraphicsEditor.toolStep: what the stylus is doing on the canvas (as in
 * on_graphics_canvas_touch_up.cpp). */
#define STEP_STAMP 2
#define STEP_SPRAY 3
#define STEP_TEXT 17
#define STEP_ERASER_SPRAY 19
#define CASE_SELECTION_DRAG case 4
#define CASE_SELECTION_MADE case 5
#define CASE_SELECTION_GRABBED case 6
#define CASE_LINE case 8: case 9: case 10          /* three brush sizes, probably */
#define CASE_RECTANGLE case 11: case 12: case 13   /* thin, thick, filled */
#define CASE_ELLIPSE case 14: case 15: case 16
/* A drag that the edge of the view scrolls, and that the d-pad moves. */
#define CASE_DRAGGING CASE_SELECTION_DRAG: CASE_SELECTION_GRABBED: CASE_LINE: CASE_RECTANGLE: CASE_ELLIPSE

/* A member of the scene's virtual base, found through the vtable. */
#define FRAME_TIME (*(int *)((u8 *)editor + *(int *)(*(u8 **)editor - 0xC) + 0x1C)) /* 20.12 */
#define EDITED_GAME ((EditedGameView *)gSaveManager.EditedGameSlot())
#define ANIMATION_FRAMES GetObjectArtFrameCount(gSaveManager.EditedGame(), gGraphicsEditObject, gGraphicsEditAnimation)
#define ART_FRAMES_MAX 648000 /* 3 hours */

#define SHOWN_CANVAS (&editor->mainCanvas[gGraphicsEditFrame])
#define SUB_SCREEN_CANVAS (&editor->subCanvas[gGraphicsEditFrame])
/* The surface being drawn on. */
#define CURRENT_CANVAS (&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer])
#define CORNERS editor->rectX0, editor->rectY0, editor->rectX1, editor->rectY1
#define CANVAS_TOUCHED (DISPLAY_VIRTUAL(&editor->canvasControl)->Touched())

#define SCROLL_UP editor->buttons[BUTTON_SCROLL_UP]
#define SCROLL_DOWN editor->buttons[BUTTON_SCROLL_DOWN]
#define SCROLL_LEFT editor->buttons[BUTTON_SCROLL_LEFT]
#define SCROLL_RIGHT editor->buttons[BUTTON_SCROLL_RIGHT]
/* The arrows that move the object on the microgame's screen. */
#define OBJECT_UP editor->frameWidgets[FRAME_OBJECT_UP]
#define OBJECT_DOWN editor->frameWidgets[FRAME_OBJECT_DOWN]
#define OBJECT_LEFT editor->frameWidgets[FRAME_OBJECT_LEFT]
#define OBJECT_RIGHT editor->frameWidgets[FRAME_OBJECT_RIGHT]
#define OBJECT_X_MAX 96
#define OBJECT_Y_MAX 64

#define SOUND_SCROLL 0xa7
#define SOUND_SPRAY 0xb6

/* The keys work, and the arrows stop at the edges, unless a panel is moving. */
#define FLAG_BITS(flags) ((MenuControlBits *)&(flags))
#define KEYS_WORK (!FLAG_BITS(editor->controlFlags)->locked && !FLAG_BITS(editor->buttonList.flags20)->locked)

static inline int Min(int a, int b) {
  if (a > b)
    a = b;
  return a;
}
static inline int Max(int a, int b) {
  if (a < b)
    a = b;
  return a;
}
static inline bool IsVisible(const GraphicsWidget &widget) { return widget.visible ? true : false; }
static inline bool IsComicPanel() {
  return gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART;
}

/* The moving pattern behind the transparent pixels of an object: 16
 * pictures of 0x800 bytes in objectBackdrop, one every 4 frames, sent in
 * two rows to the sprite tiles of both screens. */
#define BACKDROP_ROW 0x400
#define BACKDROP_FRAME ((*(u32 *)((u8 *)&editor->vtable38 + 0xC) >> 14) & 0xf)
#define BACKDROP_TILES (GetSpriteTileNumber(editor->backdropSprites[0].image) << 7)
#define UPLOAD_BACKDROP(from, to)                                                                       \
  QueueCanvasToVramDmaCopy(&editor->objectBackdrop, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, from, to,      \
                           BACKDROP_ROW);                                                               \
  QueueCanvasToVramDmaCopy(&editor->objectBackdrop, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, from,          \
                           to + BACKDROP_ROW, BACKDROP_ROW);                                            \
  QueueCanvasToVramDmaCopy(&editor->objectBackdrop, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, from, to,       \
                           BACKDROP_ROW);                                                               \
  QueueCanvasToVramDmaCopy(&editor->objectBackdrop, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, from,           \
                           to + BACKDROP_ROW, BACKDROP_ROW)

/* Draws the lifted selection where it was moved to. */
#define BLIT_SELECTION()                                                                 \
  {                                                                                      \
    int top = Min(editor->rectY0, editor->rectY1);                                       \
    int left = Min(editor->rectX0, editor->rectX1);                                      \
    BlitCanvasBrush(SHOWN_CANVAS, editor->selectionMoveX + left + editor->selectionWidth / 2, \
                    editor->selectionMoveY + top + editor->selectionHeight / 2);         \
  }

/* Puts a second picture under the drawing: `color`, an expression of
 * *from, goes into the high nibbles of the shown image. */
#define SHOW_UNDER_DRAWING(picture, color)                                                 \
  {                                                                                        \
    u8 *from = (picture).surface.pixels;                                                   \
    u8 *to = editor->mainCanvas[gGraphicsEditFrame].surface.pixels;                        \
    if (from && to) {                                                                      \
      for (u32 i = 0; i < editor->mainCanvas[gGraphicsEditFrame].surface.size; i++) {      \
        *to = (*to & 0xf) | (color);                                                       \
        from++;                                                                            \
        to++;                                                                              \
      }                                                                                    \
    }                                                                                      \
  }

/* One frame of the paint screen.
 *
 * The buttons and the d-pad move the view like the scroll buttons do. While
 * the stylus drags a shape or a selection they move its second corner too,
 * and a drag past the edge of the view scrolls it, faster the closer the
 * zoom. For an object, held arrows move its place on the microgame's screen.
 *
 * Then the picture is built again: the drawing goes to the shown canvas,
 * with the stamp, the letter or the dashed outline of the current step on
 * top, and with the guide, the frame before or the background in the high
 * nibbles below it. The other screen gets the same picture with a frame
 * around the part in view. */
extern "C" void UpdateGraphicsEditorFrame(GraphicsEditor *editor) {
  if (*(u8 *)&editor->glyphReady) {
    editor->glyphReady = 0;
    DrawEditorGlyphWithSprite(editor, editor->glyphVramTarget);
  }
  DISPLAY_VIRTUAL(&editor->vtable38)->RunFrame(FRAME_TIME);
  editor->frameCounter++;

  if (FLAG_BITS(editor->pickerList.flags20)->visible) {
    int page, tiles;
    tiles = BACKDROP_TILES;
    int frame = BACKDROP_FRAME;
    if (frame != editor->backdropFrame) {
      editor->backdropFrame = frame;
      page = frame << 10;
      UPLOAD_BACKDROP(page, tiles);
    }
    return;
  }

  int dx = 0;
  int dy = 0;
  if (editor->fadeMode == 0) {
    int keys = gKeyInput.enabled ? gKeyInput.held : 0;
    if (KEYS_WORK) {
      if ((keys & KEY_UP) || (keys & KEY_X))
        dy--;
      if ((keys & KEY_DOWN) || (keys & KEY_B))
        dy++;
      if ((keys & KEY_RIGHT) || (keys & KEY_A))
        dx++;
      if ((keys & KEY_LEFT) || (keys & KEY_Y))
        dx--;
    }

    /* The drag scrolls this way: its button lights up as well. */
    bool up = false, noKeyY = dy == 0;
    if (noKeyY && editor->edgeScrollY == -1)
      up = true;
    bool down = noKeyY && editor->edgeScrollY == 1;
    bool right = false, noKeyX = dx == 0;
    if (noKeyX && editor->edgeScrollX == 1)
      right = true;
    bool left = noKeyX && editor->edgeScrollX == -1;

    switch (editor->toolStep) {
    CASE_DRAGGING:
      if (editor->edgeScrollX != 0 || editor->edgeScrollY != 0) {
        /* One canvas pixel every zoom / 2 frames: two screen pixels a frame. */
        if (editor->frameCounter % (u32)(editor->zoom / 2) == 0) {
          if (editor->scrollX != editor->targetScrollX) {
            editor->edgeScrollX = 0;
            editor->targetScrollX = editor->scrollX;
          }
          if (editor->scrollY != editor->targetScrollY) {
            editor->edgeScrollY = 0;
            editor->targetScrollY = editor->scrollY;
          }
          if (dx == 0)
            dx += editor->edgeScrollX;
          if (dy == 0)
            dy += editor->edgeScrollY;
        }
      }
      break;
    default:
      editor->edgeScrollX = 0;
      editor->edgeScrollY = 0;
      break;
    }

    /* A scroll button that is hidden: the view is at that edge. */
    if (KEYS_WORK) {
      if (!SCROLL_UP.visible && dy < 0)
        dy = 0;
      if (!SCROLL_DOWN.visible && dy > 0)
        dy = 0;
      if (!SCROLL_RIGHT.visible && dx > 0)
        dx = 0;
      if (!SCROLL_LEFT.visible && dx < 0)
        dx = 0;
    }
    if (dx != 0 || dy != 0) {
      if (CANVAS_TOUCHED)
        OnGraphicsCanvasTouchDrag(editor, &editor->canvasControl);
      UpdateCanvasEdgeScroll(editor, &editor->canvasControl);
    }

    SetEntryAnimation(&SCROLL_UP, 0, 0);
    SetEntryAnimation(&SCROLL_DOWN, 0, 0);
    SetEntryAnimation(&SCROLL_RIGHT, 0, 0);
    SetEntryAnimation(&SCROLL_LEFT, 0, 0);
    dx += editor->scrollDirX;
    dy += editor->scrollDirY;
    if (dy < 0 || up)
      SetEntryAnimation(&SCROLL_UP, 0, 1);
    if (dy > 0 || down)
      SetEntryAnimation(&SCROLL_DOWN, 0, 1);
    if (dx > 0 || right)
      SetEntryAnimation(&SCROLL_RIGHT, 0, 1);
    if (dx < 0 || left)
      SetEntryAnimation(&SCROLL_LEFT, 0, 1);
    if (editor->edgeScrollX != 0 || editor->edgeScrollY != 0 || dx != 0 || dy != 0)
      PlaySoundOnce(&editor->canvasScrollSound, SOUND_SCROLL);

    int oldScrollX = editor->scrollX;
    int oldScrollY = editor->scrollY;
    editor->targetScrollX += dx;
    editor->targetScrollY += dy;
    bool upShown = IsVisible(SCROLL_UP);
    bool downShown = IsVisible(SCROLL_DOWN);
    bool rightShown = IsVisible(SCROLL_RIGHT);
    bool leftShown = IsVisible(SCROLL_LEFT);
    ClampCanvasScrollAndUpdateArrows(editor);
    if (upShown != IsVisible(SCROLL_UP) || downShown != IsVisible(SCROLL_DOWN) ||
        rightShown != IsVisible(SCROLL_RIGHT) || leftShown != IsVisible(SCROLL_LEFT))
      DrawSelectionFrame(editor);
    if (oldScrollX == editor->scrollX && oldScrollY == editor->scrollY)
      StopSoundPlayer(&editor->canvasScrollSound, 0);

    if (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT) {
      if (editor->arrowDirX != 0) {
        SavedObject *object = &EDITED_GAME->objects[gGraphicsEditObject];
        s8 x = editor->arrowDirX + (s8)object->stageOffsetX;
        ClampS8_021e4680(&x, -OBJECT_X_MAX, OBJECT_X_MAX);
        object->stageOffsetX = x;
        UpdateGraphicsMenuObjects(editor, 0);
        if (x == -OBJECT_X_MAX)
          SetEntryAnimation(&OBJECT_LEFT, 0, 2);
        if (x == OBJECT_X_MAX)
          SetEntryAnimation(&OBJECT_RIGHT, 0, 2);
        if (x == -OBJECT_X_MAX || x == OBJECT_X_MAX)
          StopSoundPlayer(&editor->arrowScrollSound, 0);
      }
      if (editor->arrowDirY != 0) {
        SavedObject *object = &EDITED_GAME->objects[gGraphicsEditObject];
        s8 y = editor->arrowDirY + (s8)object->stageOffsetY;
        object->stageOffsetY = editor->arrowDirY + (s8)object->stageOffsetY;
        ClampS8_021e4680(&y, -OBJECT_Y_MAX, OBJECT_Y_MAX);
        object->stageOffsetY = y;
        UpdateGraphicsMenuObjects(editor, 0);
        if (y == -OBJECT_Y_MAX)
          SetEntryAnimation(&OBJECT_UP, 0, 2);
        if (y == OBJECT_Y_MAX)
          SetEntryAnimation(&OBJECT_DOWN, 0, 2);
        if (y == -OBJECT_Y_MAX || y == OBJECT_Y_MAX)
          StopSoundPlayer(&editor->arrowScrollSound, 0);
      }
      if (editor->arrowDirX != 0 || editor->arrowDirY != 0)
        CopyBackgroundUnderObject(editor);
      SetCanvasScrollButtonsVisible(editor);
    }

    switch (editor->toolStep) {
    case STEP_SPRAY:
      if (CANVAS_TOUCHED) {
        PlaySoundOnce(&editor->toolSound, SOUND_SPRAY);
        SprayCanvasBrush(CURRENT_CANVAS, editor->rectX1, editor->rectY1, 0);
      } else {
        StopSoundPlayer(&editor->toolSound, 0);
      }
      break;
    case STEP_ERASER_SPRAY:
      if (CANVAS_TOUCHED) {
        PlaySoundOnce(&editor->toolSound, SOUND_SPRAY);
        int color = GetCanvasClearColor(editor);
        SprayCanvasBrush(CURRENT_CANVAS, editor->rectX1, editor->rectY1, color);
      } else {
        StopSoundPlayer(&editor->toolSound, 0);
      }
      break;
    }
  }

  switch (editor->toolStep) {
  CASE_SELECTION_MADE:
  CASE_SELECTION_GRABBED:
    if (*(u8 *)&editor->canvasChanged || gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT || editor->guideShown) {
      editor->canvasChanged = 0;
      CopyCanvasLayerBuffer(SHOWN_CANVAS, CURRENT_CANVAS);
      BLIT_SELECTION();
    }
    break;
  default:
    CopyCanvasLayerBuffer(SHOWN_CANVAS, CURRENT_CANVAS);
    break;
  }

  switch (editor->toolStep) {
  CASE_DRAGGING: {
    int width, height; /* of the part in view, in canvas pixels */
    int step = editor->toolStep;
    width = editor->zoom * editor->imageWidth;
    height = editor->zoom * editor->imageHeight;
    if (width > editor->viewMaxWidth)
      width = editor->viewMaxWidth;
    if (height > editor->viewMaxHeight)
      height = editor->viewMaxHeight;
    width /= editor->zoom;
    height /= editor->zoom;
    if (step == GRAPHICS_STEP_SELECTION_GRABBED) {
      editor->selectionMoveX += dx;
      editor->selectionMoveY += dy;
      if (dx != 0 || dy != 0) {
        CopyCanvasLayerBuffer(SHOWN_CANVAS, CURRENT_CANVAS);
        BLIT_SELECTION();
      }
    } else {
      editor->rectX1 += dx;
      editor->rectY1 += dy;
      ClampInt_021e4664(&editor->rectX1, editor->scrollX - width / 2, editor->scrollX + width / 2 - 1);
      ClampInt_021e4664(&editor->rectY1, editor->scrollY - height / 2, editor->scrollY + height / 2 - 1);
    }
    break;
  }
  }

  /* What the step shows on top of the drawing. */
  SnapSelectionRect(editor);
  int phase = editor->frameCounter;
  switch (editor->toolStep) {
  case STEP_STAMP: {
    BlitCanvasBrush(SHOWN_CANVAS, editor->rectX1, editor->rectY1);
    int halfHeight = editor->selectionHeight / 2, halfWidth = editor->selectionWidth / 2;
    int y = editor->rectY1, x = editor->rectX1;
    DrawDashedCanvasRectangle(SHOWN_CANVAS, x - halfWidth - 1, y - halfHeight - 1, x + halfWidth, y + halfHeight, 1, 12,
                              &phase);
    break;
  }
  case STEP_TEXT: {
    BlitCanvasBrush(SHOWN_CANVAS, editor->rectX1, editor->rectY1);
    int half = gTextSizes[editor->textSize] / 2;
    int y = editor->rectY1, x = editor->rectX1;
    DrawDashedCanvasRectangle(SHOWN_CANVAS, x - half - 1, y - half - 1, x + half, y + half, 1, 12, &phase);
    break;
  }
  CASE_LINE:
    DrawDashedCanvasLine(SHOWN_CANVAS, CORNERS, 1, 12, &phase);
    break;
  CASE_SELECTION_MADE:
  CASE_SELECTION_GRABBED:
    DrawDashedCanvasRectangle(SHOWN_CANVAS, editor->rectX0 + editor->selectionMoveX,
                              editor->rectY0 + editor->selectionMoveY, editor->rectX1 + editor->selectionMoveX,
                              editor->rectY1 + editor->selectionMoveY, 5, 14, &phase);
    break;
  CASE_SELECTION_DRAG:
  CASE_RECTANGLE:
    DrawDashedCanvasRectangle(SHOWN_CANVAS, CORNERS, 1, 12, &phase);
    break;
  CASE_ELLIPSE:
    DrawDashedCanvasEllipse(SHOWN_CANVAS, CORNERS, 1, 12, &phase);
    break;
  }

  if (!editor->animationPlayingCopy) {
    CopyCanvasLayerBuffer(SUB_SCREEN_CANVAS, SHOWN_CANVAS);
    /* Zoomed in further than the whole image: frame the part in view. */
    int wholeScale = (Max(editor->viewMaxHeight, editor->viewMaxWidth) << 12) /
                     Max(editor->imageHeight, editor->imageWidth);
    if (editor->zoomScale > wholeScale) {
      if (!editor->subEdit || editor->subEditLarge || !editor->patternTiled) {
        phase = editor->frameCounter / 2;
        int scale = editor->zoomScale;
        int halfHeight = ((editor->viewMaxHeight / 2) << 12) / scale;
        int y = editor->scrollY;
        int halfWidth = ((editor->viewMaxWidth / 2) << 12) / scale;
        int x = editor->scrollX;
        DrawDashedCanvasRectangle(SUB_SCREEN_CANVAS, x - halfWidth, y - halfHeight, x + halfWidth - 1,
                                  y + halfHeight - 1, 5, 3, &phase);
      }
    }
  }

  if (!editor->subEdit && editor->guideShown) {
    SHOW_UNDER_DRAWING(editor->loadedFrames[0], *from << 4)
  } else if (editor->subEdit && editor->subEditGuideShown) {
    SHOW_UNDER_DRAWING(editor->loadedFrames[0], *from << 4)
  } else if (editor->onionSkinShown && !editor->subEdit && gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT &&
             ANIMATION_FRAMES >= 2) {
    int previous = gGraphicsEditFrame - 1;
    if (previous < 0)
      previous = ANIMATION_FRAMES - 1;
    SHOW_UNDER_DRAWING(editor->canvas[previous][editor->canvasBuffer], *from << 4)
  } else if (editor->backgroundShown && !editor->subEdit) {
    SHOW_UNDER_DRAWING(editor->backgroundUnderObject, *from & 0xf0)
  }
  QueueTileLayerUpload(&editor->mainLayers[gGraphicsEditFrame]);
  QueueTileLayerUpload(&editor->subLayers[gGraphicsEditFrame]);

  /* The pen makes no sound while the stylus rests. */
  {
    u8 *touch = gTouchInput;
    u16 oldX = GetTouchHistoryEntry(touch, 12)->x;
    u16 x = GetTouchHistoryEntry(touch, 0)->x;
    if (x == oldX) {
      u16 oldY = GetTouchHistoryEntry(touch, 12)->y;
      u16 y = GetTouchHistoryEntry(touch, 0)->y;
      if (y == oldY)
        StopSoundPlayer(&editor->strokeSound, 0);
    }
  }
  if (!CANVAS_TOUCHED)
    StopSoundPlayer(&editor->strokeSound, 0);

  DrawNextMessageGlyph(editor);
  UpdatePromptPaletteCycle(editor, GRAPHICS_SUB_ENGINE, FRAME_TIME);
  UpdateCanvasZoom(editor);

  if (editor->brushPanelShown) {
    gScreens[SCREEN_MAIN].bgPriority[1] = 2;
    gScreens[SCREEN_MAIN].bgScroll[1][0] = editor->scrollX * editor->zoom - editor->viewX;
    gScreens[SCREEN_MAIN].bgScroll[1][1] = editor->scrollY * editor->zoom - editor->viewY;
  } else {
    gScreens[SCREEN_MAIN].bgPriority[1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][1] = 0;
  }

  if (editor->subEdit || gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT ||
      gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT_PART) {
    int frame = BACKDROP_FRAME;
    if (frame != editor->backdropFrame) {
      editor->backdropFrame = frame;
      int page, tiles;
      tiles = BACKDROP_TILES;
      page = frame << 10;
      UPLOAD_BACKDROP(page, tiles);
    }
  }

  /* The time spent drawing, for the ratings in the shop. */
  switch (gGraphicsEditTarget) {
  case GRAPHICS_EDIT_BACKGROUND:
  case GRAPHICS_EDIT_OBJECT:
  case GRAPHICS_EDIT_BACKGROUND_PART:
  case GRAPHICS_EDIT_OBJECT_PART:
    if (CountDownIdleTimer(editor)) {
      u32 *artFrames = &EDITED_GAME->editFrames[0];
      if (*artFrames < ART_FRAMES_MAX)
        ++*artFrames;
    }
    break;
  }
  IncrementCounter(editor, IsComicPanel() ? SAVE_KIND_COMIC : SAVE_KIND_GAME);
}
