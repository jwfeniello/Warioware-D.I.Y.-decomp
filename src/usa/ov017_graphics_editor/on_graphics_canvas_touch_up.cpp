#include "wwdiy/graphics_editor.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. */
struct SceneHead {
    u8 pad[0x38];
};
struct SceneControlBase {
    u8 entry;
};
struct PaintScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (PaintScene::*PaintStep)();

extern "C" {
int IsGraphicsEditLocked(GraphicsEditor *);
void SnapSelectionRect(GraphicsEditor *);
void SaveCanvasUndoSnapshot(GraphicsEditor *);
void UpdateUndoButton(GraphicsEditor *);
int GetCanvasClearColor(GraphicsEditor *);
void BlitCanvasBrush(GraphicsCanvas *, int x, int y);
void SampleCanvasBrush(GraphicsCanvas *, int x, int y, u8 *to);
/* These set up a drawing effect; its step in updateCallback draws a part of it per frame. */
void InitCanvasBrushLine(GraphicsCanvas *, int x0, int y0, int x1, int y1, int shrink);
void InitCanvasBrushRectangle(GraphicsCanvas *, int left, int top, int right, int bottom);
void InitCanvasPatternRectangle(GraphicsCanvas *, int left, int top, int right, int bottom);
void InitCanvasEllipse(GraphicsCanvas *, int left, int top, int right, int bottom);
void InitCanvasPatternEllipse(GraphicsCanvas *, int left, int top, int right, int bottom);
void FillCanvasRectangle(GraphicsCanvas *, int left, int top, int right, int bottom, int color);
void CopyCanvasLayerBuffer(GraphicsCanvas *to, GraphicsCanvas *from);
void PlaySoundEffect(GraphicsSound *, int sound);
void StopSoundPlayer(GraphicsSound *, int frames);
void PlaySoundOnce(GraphicsSound *, int sound);
void SetControlVisibility(GraphicsWidget *, u8 visible);
void SetSlideInFromTop(GraphicsWidget *, int frames);
void SwapCoordinates(int *, int *);
int abs(int);
void ClearFieldAndResetCastSprite_021ea254(GraphicsEditor *, GraphicsWidget *);
void ClearFieldAndResetCastSprite_021ea334(GraphicsEditor *, GraphicsWidget *);
void ClearFieldAndResetCastSprite_021ea418(GraphicsEditor *, GraphicsWidget *);
void ClearFieldAndResetCastSprite_021ea4f8(GraphicsEditor *, GraphicsWidget *);

extern int gGraphicsEditFrame;
extern u8 gPaintScreenCallbacks[1552]; /* PaintStep[194] */
extern const u8 gRectangleLineWidths[2]; /* {1, 2}: of the steps RECTANGLE_THIN and RECTANGLE_THICK */
}

/* GraphicsEditor.toolStep: what the stylus is doing on the canvas. */
enum ToolStep {
    STEP_BRUSH = 1,
    STEP_STAMP = 2,
    STEP_TOOL_3 = 3,
    STEP_LINE = 8,                       /* 8-10: three brush sizes, probably */
    STEP_RECTANGLE_THIN = 11,
    STEP_RECTANGLE_THICK = 12,
    STEP_RECTANGLE_FILLED = 13,
    STEP_ELLIPSE_THIN = 14,
    STEP_ELLIPSE_THICK = 15,
    STEP_ELLIPSE_FILLED = 16,
    STEP_TEXT = 17,
    STEP_ERASER = 18,
    STEP_ERASER_LOOP = 19
};

/* The entries of gPaintScreenCallbacks that draw the effects. */
enum PaintCallback {
    PAINT_CB_PATTERN_ELLIPSE = 78,
    PAINT_CB_ELLIPSE_THICK = 79,
    PAINT_CB_ELLIPSE_THIN = 80,
    PAINT_CB_PATTERN_RECTANGLE = 81,
    PAINT_CB_RECTANGLE = 82,
    PAINT_CB_LINE = 83
};
#define PAINT_STEP(index) static_cast<ControlStep>(((PaintStep *)gPaintScreenCallbacks)[index])
#define SET_STEP(field, step) (*(ControlStep *)&(field) = (step))

/* The surface being drawn on. */
#define CURRENT_CANVAS (&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer])
#define CORNERS editor->rectX0, editor->rectY0, editor->rectX1, editor->rectY1
#pragma always_inline on
static inline int Square(int x) { return x * x; }

/* Starts the DS's square root unit (32-bit). */
static inline void StartSquareRoot(u32 value) {
    *(volatile u16 *)0x040002b0 = 0;
    *(volatile u32 *)0x040002b8 = value;
}

/* The stylus left the canvas: finishes the tool step that the touch began.
 * A stamp or character is put down at the last point; a line, rectangle or
 * ellipse between the two corners starts to be drawn, a part a frame; a
 * dragged selection keeps its pixels; a moved selection stays where it is.
 * Then the undo button is updated and the drawing sounds stop.
 *
 * The length of the drag is given to the square root unit, but nothing reads
 * the result: a leftover in the original. */
extern "C" void OnGraphicsCanvasTouchUp(GraphicsEditor *editor)
{
    if (IsGraphicsEditLocked(editor))
        return;
    editor->canvasTouchEnabled = 1;
    SnapSelectionRect(editor);
    StartSquareRoot(Square(editor->rectX0 - editor->rectX1) + Square(editor->rectY0 - editor->rectY1));

    switch (editor->toolStep) {
    case STEP_STAMP:
    case STEP_LINE:
    case STEP_LINE + 1:
    case STEP_LINE + 2:
    case STEP_RECTANGLE_THIN:
    case STEP_RECTANGLE_THICK:
    case STEP_RECTANGLE_FILLED:
    case STEP_ELLIPSE_THIN:
    case STEP_ELLIPSE_THICK:
    case STEP_ELLIPSE_FILLED:
    case STEP_TEXT:
        SaveCanvasUndoSnapshot(editor);
        break;
    }

    switch (editor->toolStep) {
    case STEP_STAMP:
        BlitCanvasBrush(CURRENT_CANVAS, editor->rectX1, editor->rectY1);
        PlaySoundEffect(&editor->soundEffects, 0x9f);
        /* Shown again for stamps larger than 16x16. */
        SetControlVisibility(&editor->toolPanel[6], (unsigned)editor->stampImage.widthTiles >= 3);
        break;
    case STEP_TEXT:
        BlitCanvasBrush(CURRENT_CANVAS, editor->rectX1, editor->rectY1);
        PlaySoundEffect(&editor->soundEffects, 0x9f);
        break;
    case STEP_LINE:
    case STEP_LINE + 1:
    case STEP_LINE + 2:
        editor->effectRunning = 1;
        InitCanvasBrushLine(CURRENT_CANVAS, CORNERS, editor->toolStep == STEP_LINE ? 0 : 1);
        SET_STEP(editor->updateCallback, PAINT_STEP(PAINT_CB_LINE));
        PlaySoundEffect(&editor->soundEffects, 0x30);
        StopSoundPlayer(&editor->toolSound, 0);
        PlaySoundOnce(&editor->toolSound, editor->toolStep + 0xab);
        break;
    case STEP_RECTANGLE_THIN:
    case STEP_RECTANGLE_THICK: {
        editor->effectRunning = 1;
        /* Moves the corners so that the line stays inside them. */
        u32 width = gRectangleLineWidths[editor->toolStep - STEP_RECTANGLE_THIN];
        int after = -(int)(width - 1) / 2;
        int before = width >> 1;
        int left = before, right = after;
        int top = before, bottom = after;
        if (editor->rectX0 > editor->rectX1) {
            left = after;
            right = before;
        }
        if (editor->rectY0 > editor->rectY1) {
            top = after;
            bottom = before;
        }
        InitCanvasBrushRectangle(CURRENT_CANVAS, editor->rectX0 + left, editor->rectY0 + top,
                                 editor->rectX1 + right, editor->rectY1 + bottom);
        SET_STEP(editor->updateCallback, PAINT_STEP(PAINT_CB_RECTANGLE));
        PlaySoundEffect(&editor->soundEffects, 0x30);
        StopSoundPlayer(&editor->toolSound, 0);
        PlaySoundOnce(&editor->toolSound, editor->toolStep + 0xa8);
        break;
    }
    case STEP_RECTANGLE_FILLED:
        editor->effectRunning = 1;
        InitCanvasPatternRectangle(CURRENT_CANVAS, CORNERS);
        SET_STEP(editor->updateCallback, PAINT_STEP(PAINT_CB_PATTERN_RECTANGLE));
        PlaySoundEffect(&editor->soundEffects, 0x30);
        StopSoundPlayer(&editor->toolSound, 0);
        PlaySoundOnce(&editor->toolSound, 0xa6);
        break;
    case STEP_ELLIPSE_THIN:
    case STEP_ELLIPSE_THICK:
        editor->effectRunning = 1;
        InitCanvasEllipse(CURRENT_CANVAS, CORNERS);
        SET_STEP(editor->updateCallback, editor->toolStep == STEP_ELLIPSE_THIN
                                             ? PAINT_STEP(PAINT_CB_ELLIPSE_THIN)
                                             : PAINT_STEP(PAINT_CB_ELLIPSE_THICK));
        PlaySoundEffect(&editor->soundEffects, 0x30);
        StopSoundPlayer(&editor->toolSound, 0);
        PlaySoundOnce(&editor->toolSound, editor->toolStep + 0xa5);
        break;
    case STEP_ELLIPSE_FILLED:
        editor->effectRunning = 1;
        InitCanvasPatternEllipse(CURRENT_CANVAS, CORNERS);
        SET_STEP(editor->updateCallback, PAINT_STEP(PAINT_CB_PATTERN_ELLIPSE));
        PlaySoundEffect(&editor->soundEffects, 0x30);
        StopSoundPlayer(&editor->toolSound, 0);
        PlaySoundOnce(&editor->toolSound, 0xa6);
        break;
    }

    switch (editor->toolStep) {
    case STEP_BRUSH:
    case STEP_STAMP:
    case STEP_TOOL_3:
    case STEP_TEXT:
    case STEP_ERASER:
    case STEP_ERASER_LOOP:
        UpdateUndoButton(editor);
        break;
    }

    switch (editor->toolStep) {
    case GRAPHICS_STEP_SELECTION_DRAG: {
        if (editor->rectX0 > editor->rectX1)
            SwapCoordinates(&editor->rectX0, &editor->rectX1);
        if (editor->rectY0 > editor->rectY1)
            SwapCoordinates(&editor->rectY0, &editor->rectY1);
        editor->selectionWidth = abs(editor->rectX1 - editor->rectX0) + 1;
        editor->selectionHeight = abs(editor->rectY1 - editor->rectY0) + 1;
        editor->brushMask = 0;
        editor->selectionData = editor->selectionPixels;
        SampleCanvasBrush(CURRENT_CANVAS, editor->rectX0 + editor->selectionWidth / 2,
                          editor->rectY0 + editor->selectionHeight / 2, editor->selectionPixels);
        editor->selectionMoveX = 0;
        editor->selectionMoveY = 0;
        editor->canvasChanged = 1;
        editor->toolStep = GRAPHICS_STEP_SELECTION_MADE;
        PlaySoundEffect(&editor->soundEffects, 0x33);
        SetSlideInFromTop(&editor->buttons[8], 32);
        SetSlideInFromTop(&editor->buttons[9], 32);
        SetSlideInFromTop(&editor->buttons[10], 32);
        editor->buttons[6].active = 1;
        editor->buttons[7].active = 1;
        editor->buttons[8].active = 1;
        editor->buttons[10].active = 1;
        editor->buttons[9].active = 0;
        editor->buttons[1].active = 0;
        editor->buttons[3].active = 0;
        editor->selectionMadeFrame = gGraphicsEditFrame;
        for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++)
            CopyCanvasLayerBuffer(&editor->framesWithoutSelection[i], &editor->canvas[i][editor->canvasBuffer]);
        editor->selectionFrame = gGraphicsEditFrame;
        editor->selectionRect[0] = editor->rectX0;
        editor->selectionRect[1] = editor->rectY0;
        editor->selectionRect[2] = editor->rectX1;
        editor->selectionRect[3] = editor->rectY1;
        if (editor->selectionOptionGroup.selected == 1)
            FillCanvasRectangle(CURRENT_CANVAS, CORNERS, GetCanvasClearColor(editor));
        break;
    }
    case GRAPHICS_STEP_SELECTION_MADE:
        break;
    case GRAPHICS_STEP_SELECTION_GRABBED:
        editor->rectX0 += editor->selectionMoveX;
        editor->rectY0 += editor->selectionMoveY;
        editor->rectX1 += editor->selectionMoveX;
        editor->rectY1 += editor->selectionMoveY;
        editor->selectionMoveX = 0;
        editor->selectionMoveY = 0;
        editor->toolStep = GRAPHICS_STEP_SELECTION_MADE;
        break;
    default:
        editor->toolStep = 0;
        break;
    }

    if (!editor->effectRunning)
        StopSoundPlayer(&editor->toolSound, 0);
    StopSoundPlayer(&editor->strokeSound, 0);
    StopSoundPlayer(&editor->canvasScrollSound, 0);
    ClearFieldAndResetCastSprite_021ea254(editor, &editor->buttons[28]);
    ClearFieldAndResetCastSprite_021ea334(editor, &editor->buttons[29]);
    ClearFieldAndResetCastSprite_021ea418(editor, &editor->buttons[30]);
    ClearFieldAndResetCastSprite_021ea4f8(editor, &editor->buttons[31]);
}
