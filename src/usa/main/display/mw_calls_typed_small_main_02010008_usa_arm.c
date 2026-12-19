/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChildReverseIteratorPostIncrement main_02010008_usa_call
#define SwapObjectPointers main_02010af4_usa_call
#define IteratorAdd main_02010c90_usa
#define IteratorSubtract main_02010ca0_usa_body
#define ConstructSprite main_02011718_usa_call
#define ConstructSpriteB main_02011758_usa_call
#define ConstructDisplayButton main_02011b58_usa_call
#define OnRadioGroupPressed main_02011f78_usa
#define OnRadioGroupReleased main_02011f84_usa
#define StartDisplayFade main_02012198_usa_call
#define DeleteDisplayObject main_02012378_usa_call
#define DestructDisplayObject main_02012948_usa_call
#define DestructRadioButtonContainer main_02012a18_usa_call
#define DeleteRadioButtonContainer main_02012a2c_usa_call
#define DestructDisplayFade main_02012a48_usa_call
#define DeleteDisplayFade main_02012a68_usa_call
#define ConstructBitmapData main_02012a90_usa_call
#define DestructBitmapData main_02012b0c_usa_call
#define DeleteBitmapData main_02012b90_usa_call
#define InitCanvasBrushRectangle main_020138d0_usa_call
#define InitCanvasPatternRectangle main_02013ae8_usa_call
#define InitCanvasColorRectangle main_02013ba0_usa_call
#define Abs_020a7c54 target_020a7c54
#define OperatorDelete_02002878 target_02002878
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define gBitmapDataVtable target_020c08e0
#define gSpriteVtable target_020c0694
#define DestructImageBufferB target_02008094
#define InitSpriteImage target_02009e34
#define ConstructDisplayObject target_0200dc94
#define DestructDisplayContainerBase target_02011b80
#define gDisplayButtonVtable target_020c0724
#define ConstructImageBufferBase target_01ff818c
#define FreeHeapLocked target_0200274c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/canvas.h"
#include "wwdiy/display.h"

extern const DisplayMethods gSpriteVtable;   /* CSprite's vtable */
extern const DisplayMethods gDisplayButtonVtable;   /* CDisplayButton's vtable */
extern void *const gBitmapDataVtable[];          /* CBitmapData's vtable */

void ConstructImageBufferBase(CanvasSurface *surface);
void FreeHeapLocked(void *block);
void OperatorDelete_02002878(void *object);
void DestructSoundPlayer(unsigned char *sound);
void DestructImageBufferB(CanvasSurface *surface);
void InitSpriteImage(unsigned char *image);
void DestructMotion(unsigned char *motion);   /* the motion's destructor */
void ConstructDisplayObject(DisplayObject *object);
void SetControlVisibility(DisplayObject *object, int visible);
void target_02011718(DisplaySpriteControl *sprite);   /* ConstructSprite, below */
void DestructDisplayContainerBase(DisplayRadioGroup *group);
int Abs_020a7c54(int value);

/* it++ of the child vector's reverse iterator: copies the iterator to
 * `previous` and moves it one child back. (Callers pass a third argument, the
 * dummy int of a C++ postfix operator.) */
void ChildReverseIteratorPostIncrement(DisplayReverseIterator *previous, DisplayReverseIterator *it)
{
    previous->deref = it->deref;
    previous->current = it->current;
    it->current--;
}

/* std::swap of two words; the child sort (QuickSort) swaps pointers with it. */
void SwapObjectPointers(int *a, int *b)
{
    int old = *a;

    *a = *b;
    *b = old;
}

/* it + count and it - count of the child vector's iterator. */
void IteratorAdd(DisplayIterator *out, const DisplayIterator *it, int count)
{
    out->position = it->position + count;
}

void IteratorSubtract(DisplayIterator *out, const DisplayIterator *it, int count)
{
    out->position = it->position + -count;
}

/* CSprite's constructor, in two copies: a display object with an empty sprite
 * image, drawn on the main screen. */
DisplaySpriteControl *ConstructSprite(DisplaySpriteControl *sprite)
{
    ConstructDisplayObject(&sprite->object);
    sprite->object.methods = &gSpriteVtable;
    InitSpriteImage(sprite->image);
    sprite->target = DISPLAY_SPRITE_DEFAULT_TARGET;
    sprite->object.id = 0;
    sprite->animationBase = 0;
    return sprite;
}

DisplaySpriteControl *ConstructSpriteB(DisplaySpriteControl *sprite)
{
    ConstructDisplayObject(&sprite->object);
    sprite->object.methods = &gSpriteVtable;
    InitSpriteImage(sprite->image);
    sprite->target = DISPLAY_SPRITE_DEFAULT_TARGET;
    sprite->object.id = 0;
    sprite->animationBase = 0;
    return sprite;
}

/* CDisplayButton's constructor: a sprite with one more word. */
DisplayButton *ConstructDisplayButton(DisplayButton *button)
{
    target_02011718(&button->sprite);
    button->sprite.object.methods = &gDisplayButtonVtable;
    button->unknown170 = 0;
    return button;
}

/* The radio group's own press and release callbacks (the second also runs when
 * the touch slides off): they note whether the group is being touched, which
 * OnRadioButtonPressed asks for when `needsPress` is set. */
void OnRadioGroupPressed(DisplayRadioGroup *group)
{
    group->pressed = 1;
}

void OnRadioGroupReleased(DisplayRadioGroup *group)
{
    group->pressed = 0;
}

/* Starts a screen fade (enum DisplayFadeMode) of `duration` frames to or from
 * black, else white, followed by `hold` frames; UpdateDisplayFade runs it. */
void StartDisplayFade(DisplayFade *fade, int mode, int duration, int hold, unsigned char toBlack)
{
    fade->mode = mode;
    fade->duration = duration;
    fade->hold = hold;
    fade->toBlack = toBlack;
    SetControlVisibility(&fade->object, 1);
    fade->object.timer = 0;
}

/* CDisplayObject's deleting destructor and destructor: the sound handle and
 * the motion's keyframes are freed. */
DisplayObject *DeleteDisplayObject(DisplayObject *object)
{
    DestructSoundPlayer(object->sound);
    DestructMotion(object->motion);
    OperatorDelete_02002878(object);
    return object;
}

DisplayObject *DestructDisplayObject(DisplayObject *object)
{
    DestructSoundPlayer(object->sound);
    DestructMotion(object->motion);
    return object;
}

/* CRadioButtonContainer's destructor and deleting destructor: those of a plain
 * container. */
DisplayRadioGroup *DestructRadioButtonContainer(DisplayRadioGroup *group)
{
    DestructDisplayContainerBase(group);
    return group;
}

DisplayRadioGroup *DeleteRadioButtonContainer(DisplayRadioGroup *group)
{
    DestructDisplayContainerBase(group);
    OperatorDelete_02002878(group);
    return group;
}

/* CDisplayObjectFade's destructor and deleting destructor (slots 0 and 1 of
 * its vtable, gDisplayFadeVtable). */
DisplayFade *DestructDisplayFade(DisplayFade *fade)
{
    DestructSoundPlayer(fade->object.sound);
    DestructMotion(fade->object.motion);
    return fade;
}

DisplayFade *DeleteDisplayFade(DisplayFade *fade)
{
    DestructSoundPlayer(fade->object.sound);
    DestructMotion(fade->object.motion);
    OperatorDelete_02002878(fade);
    return fade;
}

/* The CanvasBitmap before anything is set up. Its tool state is a union of
 * the shapes and effects, so the constructor clears it as plain words. */
typedef struct EmptyCanvasBitmap {
    CanvasSurface surface;
    CanvasBrush *brush;
    int tool[14];                  /* 0x2C CanvasToolState */
    void *buffers[4];
    int unknown74;
    int fillColor;
    unsigned char unknown7C;
} EmptyCanvasBitmap;
CANVAS_CHECK(sizeof(EmptyCanvasBitmap) == sizeof(CanvasBitmap));

/* CBitmapData's constructor: a drawing canvas without pixels, brush or tool. */
EmptyCanvasBitmap *ConstructBitmapData(EmptyCanvasBitmap *canvas)
{
    ConstructImageBufferBase(&canvas->surface);
    canvas->surface.vtable = (void *)gBitmapDataVtable;
    canvas->brush = 0;
    canvas->tool[13] = 0;
    canvas->tool[0] = 0;
    canvas->tool[1] = 0;
    canvas->tool[2] = 0;
    canvas->tool[3] = 0;
    canvas->tool[4] = 0;
    canvas->tool[5] = 0;
    canvas->tool[6] = 0;
    canvas->tool[7] = 0;
    canvas->tool[8] = 0;
    canvas->tool[9] = 0;
    canvas->tool[10] = 0;
    canvas->tool[11] = 0;
    canvas->tool[12] = 0;
    canvas->buffers[0] = 0;
    canvas->buffers[1] = 0;
    canvas->buffers[2] = 0;
    canvas->buffers[3] = 0;
    canvas->unknown74 = 0;
    canvas->fillColor = 0;
    canvas->unknown7C = 0;
    return canvas;
}

#define FREE_BUFFER(canvas, i) \
    if ((canvas)->buffers[i] != 0) { \
        FreeHeapLocked((canvas)->buffers[i]); \
        (canvas)->buffers[i] = 0; \
    }

/* CBitmapData's destructor and deleting destructor: they free the buffers of
 * the canvas effects, then the pixels. */
CanvasBitmap *DestructBitmapData(CanvasBitmap *canvas)
{
    canvas->surface.vtable = (void *)gBitmapDataVtable;
    FREE_BUFFER(canvas, 2)
    FREE_BUFFER(canvas, 3)
    FREE_BUFFER(canvas, 0)
    FREE_BUFFER(canvas, 1)
    DestructImageBufferB(&canvas->surface);
    return canvas;
}

CanvasBitmap *DeleteBitmapData(CanvasBitmap *canvas)
{
    canvas->surface.vtable = (void *)gBitmapDataVtable;
    FREE_BUFFER(canvas, 2)
    FREE_BUFFER(canvas, 3)
    FREE_BUFFER(canvas, 0)
    FREE_BUFFER(canvas, 1)
    DestructImageBufferB(&canvas->surface);
    OperatorDelete_02002878(canvas);
    return canvas;
}

/* The graphics editor's rectangles, which are drawn a little each frame: these
 * store the two corners, and a step function draws the rectangle. First an
 * outline in the brush (StepCanvasBrushOutline). */
void InitCanvasBrushRectangle(CanvasBitmap *canvas, int x, int y, int endX, int endY)
{
    CanvasShapeState *rect = &canvas->tool.shape;

    rect->x = x;
    rect->y = y;
    rect->endX = endX;
    rect->endY = endY;
    rect->width = Abs_020a7c54(endX - x);
    rect->height = Abs_020a7c54(endY - y);
    rect->step = 0;
}

/* The same for a rectangle filled with the brush's pattern
 * (StepCanvasPatternLineRow). */
void InitCanvasPatternRectangle(CanvasBitmap *canvas, int x, int y, int endX, int endY)
{
    CanvasShapeState *rect = &canvas->tool.shape;

    rect->x = x;
    rect->y = y;
    rect->endX = endX;
    rect->endY = endY;
    rect->width = Abs_020a7c54(endX - x);
    rect->height = Abs_020a7c54(endY - y);
    rect->step = 0;
}

/* The same for a rectangle filled with one colour (StepCanvasLineFillRow). */
void InitCanvasColorRectangle(CanvasBitmap *canvas, int x, int y, int endX, int endY, int color)
{
    CanvasShapeState *rect = &canvas->tool.shape;

    rect->x = x;
    rect->y = y;
    rect->endX = endX;
    rect->endY = endY;
    rect->width = Abs_020a7c54(endX - x);
    rect->height = Abs_020a7c54(endY - y);
    rect->step = 0;
    rect->color = color;
}
