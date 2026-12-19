/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupGraphicsCanvasView ov017_021e495c_usa_field_method_indexed_raw
#define FillCanvas target_01ff8398
#define WritePackedTileRegion target_01ff8bc4
#define GetCanvasClearColor target_021f5de8
#define InitCanvasSurface target_01ff82f0
#define gGraphicsPartY target_021a2b8c
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsPartX target_021a2bc4
#define gGraphicsPartWidth target_021a2c84
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define CopySurfacePixelRegion target_01ff84c8
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSelectionFrame target_021f2d0c
#define gGraphicsEditTarget target_021a2c94
#define gPaintScreenCallbacks target_02202600
#define DrawScaledTileMask target_01ff8f88
#define MapTileLayerToBg target_020169b0
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define SetZoomLevelIcon target_021f3518
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* A canvas as the parameter type of CopyCanvasLayerBuffer (02012c1c), which
 * is called here as a C++ method. The names Obj and Object_02012c1c are part
 * of the callee's mangled link name, so they stay. The fields are those of
 * GraphicsCanvas.surface. */
struct Obj {
    u8 pad0[0x14];
    s16 active;
    u8 pad16[2];
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    u8 pad28[0x80 - 0x28];
};

struct Object_02012c1c {
    u8 storage[0x80];
    void method_02012c1c(Obj *obj); /* copies obj into this canvas */
};

/* The scene seen as a class whose second base (the control at 0x38)
 * receives the canvas control's callbacks: converting a pointer to the
 * scene into a pointer to that base adds 0x38. */
struct SceneBase0 { u8 pad[0x38]; };
struct SceneBase1 { u8 pad[4]; };
struct Scene : SceneBase0, SceneBase1 {};

/* The zoom buttons' sprites, seen as C++ objects; method 3 sets the
 * animation speed. */
struct Fader {
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void SetSpeed(s32 v);
};

extern "C" {
s32 GetCanvasClearColor(GraphicsEditor *editor); /* canvas clear colour */
void DrawSelectionFrame(GraphicsEditor *editor);
extern u8 target_021a2b63;  /* when set, a part edit starts empty */
extern s32 gGraphicsPartY; /* part edits: source y in tiles */
extern s32 gGraphicsPartHeight; /* part edits: height in tiles */
extern s32 gGraphicsPartX; /* part edits: source x in tiles */
extern s32 gGraphicsPartWidth; /* part edits: width in tiles */
extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern u8 gPaintScreenCallbacks[]; /* member function pointer table */
void DestructImageBuffer(void *p);
void ConstructImageBuffer(void *p);
void InitCanvasSurface(void *p, s32 w, s32 h);
void FillCanvas(void *p, s32 v);
void CopySurfacePixelRegion(void *p, s32 a, s32 b, s32 c, s32 d, void *e, s32 f, s32 g);
void WritePackedTileRegion(void *p, s32 v);
void DrawScaledTileMask(void *p, s32 a, s32 b, s32 c, s32 d);
void SetSpriteAnimationIndex(void *p, s16 v);
void MapTileLayerToBg(void *p, s32 x, s32 y, s32 a, s32 b, s32 c, s32 d);
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *editor);
void target_021f311c(GraphicsEditor *editor); /* ShowEditedImageOnSubScreen in the differential sources */
void SetZoomLevelIcon(GraphicsEditor *editor);
}

/* Entry `offset` of the member function pointer table, with the this
 * adjustment lowered by 0x70. */
#define TABLE_WORD(offset) (*(s32 *)(gPaintScreenCallbacks + (offset)))
/* Copied as a two-word array: copying a GraphicsCallback makes the C++
 * compiler emit an assignment operator. */
struct CallbackWords { s32 word[2]; };
#define SET_CALLBACK(slot, offset)                     \
    do {                                               \
        CallbackWords callback;                        \
        callback.word[0] = TABLE_WORD(offset);         \
        callback.word[1] = TABLE_WORD((offset) + 4) - 0x70; \
        *(CallbackWords *)&editor->canvasControl.callbacks[slot] = callback; \
    } while (0)

/* The surface of `frame` being drawn on. */
#define CURRENT_CANVAS ((Obj *)&editor->canvas[frame][editor->canvasBuffer])

/* Sets up the canvas of `frame`: the surface and image sizes (the image is
 * centred in the surface), the scroll position at the centre, both
 * surfaces of the frame (8 bits per pixel, clipped to the image), their
 * content from `data` by edit target (or the clear colour without data),
 * the main and sub engine copies, the canvas touch control and its
 * callbacks, the tile layer, and the zoom buttons (zoom in shows 0xCE at
 * zoomMax, zoom out 0xD2 at zoomMin). Marks the canvas changed. */
extern "C" void SetupGraphicsCanvasView(GraphicsEditor *editor, int frame, int canvasWidth, int canvasHeight, int imageWidth, int imageHeight, int fitZoom, int data)
{
    u8 region[0x28];
    u8 objectFrame[0x28];
    s32 i;

    editor->canvasWidth = canvasWidth;
    editor->canvasHeight = canvasHeight;
    editor->imageWidth = imageWidth;
    editor->imageHeight = imageHeight;
    editor->scrollX = editor->canvasWidth / 2;
    editor->scrollY = editor->canvasHeight / 2;
    editor->fitZoom = fitZoom;
    editor->zoomScale = editor->zoom << 12;
    /* Indexed in every statement: a pointer to the surface compiles
     * differently. */
    for (i = 0; i < 2; i++) {
        editor->canvas[frame][i].surface.format = CANVAS_8BPP;
        InitCanvasSurface(&editor->canvas[frame][i], editor->canvasWidth / 8, editor->canvasHeight / 8);
        editor->canvas[frame][i].surface.clipLeft = (canvasWidth - imageWidth) / 2;
        editor->canvas[frame][i].surface.clipTop = (canvasHeight - imageHeight) / 2;
        editor->canvas[frame][i].surface.clipRight = (canvasWidth + imageWidth) / 2;
        editor->canvas[frame][i].surface.clipBottom = (canvasHeight + imageHeight) / 2;
    }
    if (data != 0) {
        if (editor->subEdit != 0) {
            FillCanvas(CURRENT_CANVAS, 0);
            WritePackedTileRegion(CURRENT_CANVAS, data);
        } else {
            switch (gGraphicsEditTarget) {
            case GRAPHICS_EDIT_COMIC_PANEL:
                FillCanvas(CURRENT_CANVAS, 0);
                DrawScaledTileMask(CURRENT_CANVAS, data, 0xe, 1, 1);
                break;
            case GRAPHICS_EDIT_BACKGROUND_PART:
                /* Copies the part out of the 192x128 background. */
                FillCanvas(CURRENT_CANVAS, GetCanvasClearColor(editor));
                if (target_021a2b63 == 0) {
                    ConstructImageBuffer(region);
                    InitCanvasSurface(region, 0x18, 0x10);
                    WritePackedTileRegion(region, data);
                    CopySurfacePixelRegion(CURRENT_CANVAS, 0, 0, gGraphicsPartWidth << 3, gGraphicsPartHeight << 3, region,
                                    gGraphicsPartX << 3, gGraphicsPartY << 3);
                    DestructImageBuffer(region);
                }
                break;
            case GRAPHICS_EDIT_OBJECT_PART:
                /* Copies the part out of an object frame, (objectSize + 1) * 2
                 * tiles square. */
                FillCanvas(CURRENT_CANVAS, GetCanvasClearColor(editor));
                if (target_021a2b63 == 0) {
                    s32 tiles;
                    ConstructImageBuffer(objectFrame);
                    tiles = (editor->objectSize + 1) * 2;
                    InitCanvasSurface(objectFrame, tiles, tiles);
                    WritePackedTileRegion(objectFrame, data);
                    CopySurfacePixelRegion(CURRENT_CANVAS, 0, 0, gGraphicsPartWidth << 3, gGraphicsPartHeight << 3, objectFrame,
                                    gGraphicsPartX << 3, gGraphicsPartY << 3);
                    DestructImageBuffer(objectFrame);
                }
                break;
            case GRAPHICS_EDIT_COMIC_PANEL_PART:
                break;
            case GRAPHICS_EDIT_BACKGROUND:
            case GRAPHICS_EDIT_OBJECT:
            default:
                FillCanvas(CURRENT_CANVAS, 0);
                WritePackedTileRegion(CURRENT_CANVAS, data);
                break;
            }
        }
    } else {
        FillCanvas(CURRENT_CANVAS, GetCanvasClearColor(editor));
    }
    ((Object_02012c1c *)editor->mainCanvas)[frame].method_02012c1c(CURRENT_CANVAS);
    ((Object_02012c1c *)editor->subCanvas)[frame].method_02012c1c(CURRENT_CANVAS);
    {
        s32 zoom = editor->zoom;
        s32 width = zoom * editor->imageWidth;
        s32 height = zoom * editor->imageHeight;
        if (width > editor->viewMaxWidth)
            width = editor->viewMaxWidth;
        if (height > editor->viewMaxHeight)
            height = editor->viewMaxHeight;
        s32 viewX = editor->viewX;
        s32 viewY = editor->viewY;
        editor->canvasControl.x = viewX + 0x80;
        editor->canvasControl.y = viewY + 0x60;
        editor->canvasControl.halfWidth = width / 2;
        editor->canvasControl.halfHeight = height / 2;
    }
    *(SceneBase1 **)&editor->canvasControl.receiver = (Scene *)editor;
    SET_CALLBACK(0, 0x2d8);
    SET_CALLBACK(3, 0x2d0);
    SET_CALLBACK(1, 0x2c8);
    SET_CALLBACK(4, 0x2c0);
    SET_CALLBACK(5, 0x2b8);
    SET_CALLBACK(2, 0x598);
    editor->canvasControl.flags21 |= 8;
    MapTileLayerToBg(&editor->mainLayers[frame],
                    (0x100 - editor->canvasWidth) / 8 / 2 + editor->viewX / 8,
                    (0xc0 - editor->canvasHeight) / 8 / 2 + editor->viewY / 8, 0, 1, 0, 0);
    ClampCanvasScrollAndUpdateArrows(editor);
    DrawSelectionFrame(editor);
    target_021f311c(editor);
    SetZoomLevelIcon(editor);
    {
        s16 zoomIn = editor->zoom == editor->zoomMax ? 0xce : 0xcb;
        s16 zoomOut = editor->zoom == editor->zoomMin ? 0xd2 : 0xcf;
        SetSpriteAnimationIndex(editor->buttons[26].image, zoomIn);
        SetSpriteAnimationIndex(editor->buttons[27].image, zoomOut);
    }
    ((Fader *)&editor->buttons[26])->SetSpeed(0x4000);
    ((Fader *)&editor->buttons[27])->SetSpeed(0x4000);
    editor->canvasChanged = 1;
}
