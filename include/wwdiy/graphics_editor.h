/* The two scene objects of the graphics editor (ov017):
 *
 * - GraphicsEditor, the paint screen: canvas, tools, colours, zoom, frames
 *   (functions 021de4e0-021f662c; built by ConstructSceneWidgetArrays).
 * - GraphicsObjectMenu, the object screen in front of it: pick an object and
 *   one of its animations, set the object size and frame count, copy, rename
 *   (functions 021f669c-021ff8b8; built by ConstructGraphicsEditorScene_021f669c).
 *
 * Field notes: docs/graphics_editor.md.
 *
 * The member layout comes from the two scene destructors
 * (DestructGraphicsEditorScene_021df070, DestructGraphicsEditorPanel_021f6b84),
 * which free every member array in reverse order. Members are named after
 * their start offset until a function shows what they are. Only scalar
 * fields that matched code uses are named; the gaps are padding named after
 * their start offset. GRAPHICS_EDITOR_FIELD checks each named field's offset
 * when a source includes this header, so a wrong pad size fails to compile
 * instead of shifting every field after it.
 *
 * To add a field: split the pad that covers its offset and add a check.
 * Plain C types only: the sources define their own u8/s32 typedefs. */
#ifndef WWDIY_GRAPHICS_EDITOR_H
#define WWDIY_GRAPHICS_EDITOR_H

#include "wwdiy/canvas.h"

#define GRAPHICS_EDITOR_CAT2(a, b) a##b
#define GRAPHICS_EDITOR_CAT(a, b) GRAPHICS_EDITOR_CAT2(a, b)
#define GRAPHICS_EDITOR_FIELD(type, field, offset) typedef char GRAPHICS_EDITOR_CAT(graphics_editor_offset_check_, __LINE__)[((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define GRAPHICS_EDITOR_SIZE(type, size) typedef char GRAPHICS_EDITOR_CAT(graphics_editor_size_check_, __LINE__)[(sizeof(type) == (size)) ? 1 : -1]

/* ---- Member types ---------------------------------------------------- */

/* A CodeWarrior pointer to member function: two words, copied as a whole.
 * target_020bfc00 holds the empty one, stored to clear a callback. */
typedef struct GraphicsCallback {
    int function;
    int thisAdjust;
} GraphicsCallback;

/* VRAM target 0x28 (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ in
 * wwdiy/microgame_engine.h): sprite tiles of the sub engine. */
#define GRAPHICS_SPRITE_VRAM 0x28

/* An 8-byte sound handle (DestroySoundHandle). PlaySoundEffect plays a
 * one-shot effect on it; ApplySpriteOnce (02005bbc) starts a sound unless one
 * is already playing on the handle; StopSoundHandle_02005be0 stops it. */
typedef struct GraphicsSound {
    unsigned char bytes[8];
} GraphicsSound;

/* A 0x28-byte canvas surface (DestructImageBuffer, or the ITCM destructor
 * 01ff81fc): CanvasSurface of wwdiy/canvas.h. FillBufferRange clears one,
 * WritePackedTileRegion unpacks tiles into one, CopyTilesWithDefault and
 * DrawGlyphWithDefault copy between one and VRAM. */
typedef CanvasSurface GraphicsSurface;
GRAPHICS_EDITOR_SIZE(GraphicsSurface, 0x28);

/* An 8-byte NNS font object (NNS_G2dFontInitAuto). */
typedef struct GraphicsFont {
    unsigned char bytes[8];
} GraphicsFont;
GRAPHICS_EDITOR_SIZE(GraphicsFont, 8);

/* A 0x14-byte image holder (DestructImageBufferC). */
typedef struct GraphicsImageC {
    unsigned char bytes[0x14];
} GraphicsImageC;

/* A 0x80-byte canvas (freed with FreeImageBufferB) that starts with a
 * GraphicsSurface: SetupGraphicsCanvasView calls InitCanvasSurface on it and
 * sets the clip rectangle at 0x18-0x24. The ITCM canvas code draws into it
 * (GetCanvasPixel, FillBufferRange, the tool steps); CopyCanvasLayerBuffer
 * copies one into another. */
typedef struct GraphicsCanvas {
    GraphicsSurface surface;
    unsigned char pad28[0x80 - 0x28];
} GraphicsCanvas;
GRAPHICS_EDITOR_SIZE(GraphicsCanvas, 0x80);

/* A 0xC-byte tile layer that shows a canvas on screen (InitPreviewDescriptor,
 * GetSpriteTileOffsetForEngine, DrawTileGraphicToLayers). */
typedef struct GraphicsTileLayer {
    unsigned char bytes[0xC];
} GraphicsTileLayer;

/* What a widget's +0x04 points to. */
typedef struct GraphicsWidgetInfo {
    unsigned char pad0[0x14];
    short pressSound;                  /* 0x14 played on press (SelectAnimationFrameButton) */
} GraphicsWidgetInfo;

/* The 0x170-byte control used for buttons, sprites and labels (freed with
 * DestructWidget_02012898). Press handlers get the touched widget as their
 * second argument. */
typedef struct GraphicsWidget {
    void *vtable;
    const GraphicsWidgetInfo *info;    /* 0x04 */
    unsigned char pad8[0x14 - 0x8];
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags0 : 3;          /* 0x20 */
    unsigned char visible : 1;         /*      bit 3 (SetControlVisibility) */
    unsigned char flags4 : 3;
    unsigned char flag7 : 1;           /*      bit 7 written by SetGraphicsEditorControlsFlag */
    unsigned char state : 6;           /* 0x21 bits 4-6 cleared when the widget is hidden */
    unsigned char held : 1;            /*      bit 6: press handlers act only while set */
    unsigned char state7 : 1;
    unsigned char pad22[2];
    unsigned char motion[8];           /* 0x24 animation (UpdateAnimationTimer, DestroyMemberAt20) */
    unsigned char active : 1;          /* 0x2C bit 0, written by SetAnimationActive; probably enables the control */
    unsigned char motionFlags : 7;
    unsigned char pad2D[0x38 - 0x2D];
    short originX;                     /* 0x38 added to x, y for the position on screen */
    short originY;                     /* 0x3A (MoveGraphicsToolHighlight) */
    unsigned char pad3C[0xA4 - 0x3C];
    GraphicsCallback callbackA4;       /* 0xA4 set on a pressed button by SwitchGraphicsSelectionSlot;
                                        *      the callbacks clear it when they run */
    unsigned char padAC[0xB4 - 0xAC];
    GraphicsCallback callback;         /* 0xB4 called when its animation ends */
    unsigned char id;                  /* 0xBC button number: the index of a frame or animation button */
    unsigned char padBD[0xC0 - 0xBD];
    GraphicsSound sound;               /* 0xC0 DestroySoundHandle */
    /* 0xC8 sprite image (GetSpriteTileNumber, SetSpriteAnimationIndex). The
     * sprite object runs to the end of the widget; imageFrameTime and
     * imageAnimation are members of it. */
    unsigned char image[0xFC - 0xC8];
    int imageFrameTime;                /* 0xFC probably the time per sprite frame: SetAnimationSpeedIcon
                                        *      stores 0xF000000 / speed table entry */
    unsigned char pad100[0x140 - 0x100];
    short imageAnimation;              /* 0x140 probably the sprite animation index: MoveGraphicsToolHighlight
                                        *       copies a colour button's to the highlight */
    unsigned char pad142[0x170 - 0x142];
} GraphicsWidget;
GRAPHICS_EDITOR_FIELD(GraphicsWidget, info, 0x04);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, x, 0x14);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, pad22, 0x22);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, motion, 0x24);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, callbackA4, 0xA4);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, callback, 0xB4);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, id, 0xBC);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, sound, 0xC0);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, originX, 0x38);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, image, 0xC8);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, imageAnimation, 0x140);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, imageFrameTime, 0xFC);
GRAPHICS_EDITOR_SIZE(GraphicsWidget, 0x170);

/* Sets `active` (bit 0 at 0x2C) of any control to bit 0 of value, written
 * on the byte with masks. A bitfield store compiles the same for constants
 * and byte fields, but for some int values it adds an "and 0xFF" or moves
 * instructions, so functions that need the retail order use this. */
#define GRAPHICS_WIDGET_ACTIVE_BYTE(widget) (((unsigned char *)(widget))[0x2C])
#define GRAPHICS_SET_ACTIVE(widget, value) (GRAPHICS_WIDGET_ACTIVE_BYTE(widget) = (unsigned char) ((GRAPHICS_WIDGET_ACTIVE_BYTE(widget) & ~1) | ((value) & 1)))

/* The 0xD8-byte list object in front of each widget array (freed with
 * DestructWidgetList_02012908). Moving it (MoveWidgetToAbsolutePositionAlt)
 * moves the whole array. */
typedef struct GraphicsWidgetList {
    unsigned char head[0x14];
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[0x2C - 0x18];
    unsigned char active : 1;          /* 0x2C bit 0 (SetAnimationActive) */
    unsigned char motionFlags : 7;
    unsigned char pad2D[0xD8 - 0x2D];
} GraphicsWidgetList;
GRAPHICS_EDITOR_SIZE(GraphicsWidgetList, 0xD8);

/* A 0x174-byte menu button (DestructWidget_020129c0): a widget with four
 * more bytes. */
typedef struct GraphicsButton {
    GraphicsWidget widget;
    unsigned char tail[4];
} GraphicsButton;
GRAPHICS_EDITOR_SIZE(GraphicsButton, 0x174);

/* The 0xE8-byte group in front of an array of buttons
 * (DestructWidgetBase_02012a18). It keeps the index of the chosen button
 * (SelectNodeEntry sets it). */
typedef struct GraphicsButtonGroup {
    unsigned char head[0x2C];
    unsigned char active : 1;          /* 0x2C bit 0 (SetAnimationActive) */
    unsigned char motionFlags : 7;
    unsigned char pad2D[0xD6 - 0x2D];
    short selected;                    /* 0xD6 */
    unsigned char pad[0xE8 - 0xD8];
} GraphicsButtonGroup;
GRAPHICS_EDITOR_FIELD(GraphicsButtonGroup, selected, 0xD6);
GRAPHICS_EDITOR_SIZE(GraphicsButtonGroup, 0xE8);

/* ---- Globals --------------------------------------------------------- */

/* What the paint screen edits (target_021a2c94). GetGraphicsEditTargetData
 * picks the data by it; ResetGraphicsCanvasForAssetType picks the canvas size. */
enum GraphicsEditTarget {
    GRAPHICS_EDIT_BACKGROUND = 0,      /* 192x128 background of the microgame */
    GRAPHICS_EDIT_OBJECT = 1,          /* a frame of an object animation, 16-64 px square */
    GRAPHICS_EDIT_RECORD_SLOT = 2,     /* GetRecordSlotData(game, target_021a2c88); 192x128 */
    /* 3-5 edit the same kinds of data with a size taken from target_021a2c84
     * and target_021a2bc0 (in 8 px units); they also load message banks
     * 0x34 and 0x35 (IsSceneModeInRange3To5). */
    GRAPHICS_EDIT_BACKGROUND_PART = 3,
    GRAPHICS_EDIT_OBJECT_PART = 4,
    GRAPHICS_EDIT_RECORD_SLOT_PART = 5 /* named by analogy; SetupGraphicsCanvasView loads nothing for it */
};

/* The app state global target_021cad24. */
typedef struct GraphicsAppState {
    unsigned char pad0[0xB2C];
    unsigned char *game;               /* 0xB2C the microgame being edited (021cb850) */
} GraphicsAppState;
GRAPHICS_EDITOR_FIELD(GraphicsAppState, game, 0xB2C);

/* ---- Paint screen ---------------------------------------------------- */

/* Paint tools: GraphicsEditor.toolGroup.selected. Only these two are
 * confirmed (ApplyGraphicsEditorToolMode loads the stamp sheet for 6 and the
 * font glyphs for 7; the prompt and page counter differ for both). */
enum GraphicsTool {
    GRAPHICS_TOOL_STAMP = 6,
    GRAPHICS_TOOL_TEXT = 7
};

/* GraphicsEditor.controlFlags bit 7: set when a panel animation starts and
 * cleared by its end callback. Probably blocks input meanwhile. */
#define GRAPHICS_SCENE_BUSY 0x80

#define GRAPHICS_CANVAS_FRAMES 4    /* canvas surfaces kept per animation frame */
#define GRAPHICS_SELECTION_BYTES (192 * 128) /* one byte per pixel of the largest canvas */

/* Indexes into GraphicsEditor.frameWidgets. */
#define FRAME_NAME_LABEL 1          /* animation name (DrawSelectedObjectName_021f29d0) */
#define FRAME_NUMBER 2              /* current frame, animation = frame */
#define FRAME_MARKER 3              /* moved to x = 0xB2 + frame * 12 */
#define FRAME_COUNT 4               /* animation = frame count - 1 */
#define FRAME_STEP_BUTTONS 12       /* [12] and [13], shown when there are 2+ frames */

/* Indexes into GraphicsEditor.pickerWidgets (the frame picker). */
#define PICKER_CURSOR 32            /* moved onto the touched animation or frame */
#define PICKER_FRAME_MARK 33        /* animation 2 when the picked frame is the one being edited */
#define PICKER_NAME_WIDGETS 35      /* [35] and [36]; [36] shows the animation name */

/* Index into GraphicsEditor.widgets1C380: the highlight that
 * MoveGraphicsToolHighlight moves onto the chosen colour button. */
#define TOOL_HIGHLIGHT 3

typedef struct GraphicsEditor {
    void *vtable;                        /* 0x0 */
    unsigned char pad4[0x10 - 4];
    void *sceneManager;                  /* 0x10 passed to RequestSceneMode and SetSceneDirtyFlag */
    unsigned char pad14[0x38 - 0x14];
    void *vtable38;                      /* 0x38 the scene's own control */
    unsigned char pad3C[0x58 - 0x3C];
    unsigned char controlFlags;          /* 0x58 flags (+0x20) of the control at 0x38; GRAPHICS_SCENE_BUSY */
    unsigned char pad59[0xC84 - 0x59];
    unsigned char controlC84[4];         /* 0xC84 start of a control of unknown size, in both scenes:
                                          *       SetAnimationCallback, CloseControlIfOpen, SeekControlAnimationToEnd */
    unsigned char padC88[0x24C4 - 0xC88];
    signed char editorPanelOpen;         /* 0x24C4 1 while buttons[1] is hidden (ShowEditorPanelControls),
                                          *        0 when it is shown again (ShowGraphicsControlAndAnimate) */
    unsigned char pad24C5[3];
    void *heap24C8;                      /* 0x24C8 heap blocks freed by the destructor */
    void *heap24CC;
    int spriteParams[2];                 /* 0x24D0 passed to SetSpriteAnimParams for temporary sprites */
    void *heap24D8;
    void *heap24DC;
    unsigned char pad24E0[0x24E8 - 0x24E0];
    void *heap24E8;
    void *heap24EC;
    unsigned char pad24F0[0x24F8 - 0x24F0];
    void *fontFiles[3];                  /* 0x24F8 font files of fontSet (LoadGraphicsEditorResourceSet) */
    GraphicsFont fonts[3];               /* 0x2504 NNS_G2dFontInitAuto on fontFiles[i] */
    void *heap251C;
    void *heap2520;
    GraphicsSurface images2524[2];       /* 0x2524 */
    GraphicsSurface glyphSurface;        /* 0x2574 text tool glyph (InitCanvasTextCursor, DrawEditorGlyphWithSprite) */
    GraphicsSurface onionSkin;           /* 0x259C previous animation frame (RenderPreviousFrameOnionSkin) */
    GraphicsSurface images25C4[2];       /* 0x25C4 */
    GraphicsSurface stampSheet;          /* 0x2614 stamp sheet of the stamp category (OpenGraphicsEditorPalette) */
    GraphicsSurface stampImage;          /* 0x263C the chosen stamp (BuildRotatedStampImage) */
    GraphicsSurface images2664[14];      /* 0x2664 */
    GraphicsSurface images2894[11];      /* 0x2894 */
    GraphicsImageC imagesC2A4C[14];      /* 0x2A4C */
    GraphicsSound soundEffects;          /* 0x2B64 PlaySoundEffect */
    GraphicsSound toolSound;             /* 0x2B6C tool sounds; stopped when a tool step ends */
    GraphicsSound strokeSound;           /* 0x2B74 drawing sound while the stylus drags */
    GraphicsSound canvasScrollSound;     /* 0x2B7C StartCanvasScroll* */
    GraphicsSound arrowScrollSound;      /* 0x2B84 StartScrollArrow*, stopped by ResetButtonAndStopSound */
    GraphicsButtonGroup toolGroup;       /* 0x2B8C selected = enum GraphicsTool */
    GraphicsButton toolButtons[10];      /* 0x2C74 */
    GraphicsButtonGroup shapeGroup;      /* 0x3AFC options of tool 5 (OnGraphicsShapeOptionSelected) */
    GraphicsButton shapeButtons[9];
    GraphicsButtonGroup stampCategoryGroup; /* 0x48F8 stamp category (ShowGraphicsStampModeControls) */
    GraphicsButton stampCategoryButtons[5];
    GraphicsButtonGroup textOptionGroup; /* 0x5124 options of the text tool (ShowGraphicsModeControls_Tool36a0) */
    GraphicsButton textOptionButtons[5];
    GraphicsButtonGroup group5950;
    GraphicsButton buttons5A38[2];
    GraphicsButtonGroup group5D20;       /* 0x5D20 options of tool 9 (OnGraphicsMode9OptionSelected): 0-2 brush
                                          *        sizes, 4 is probably a fill */
    GraphicsButton buttons5E08[5];
    GraphicsButtonGroup colorGroup;      /* 0x654C selected = target_021a2b78, probably the colour */
    GraphicsButton colorButtons[14];
    GraphicsWidget widget7A8C;
    GraphicsButtonGroup pageItemGroup;   /* 0x7BFC the 11 stamps or glyphs of a page, shown for tools 6 and 7;
                                          *        selected = stampItem for the stamp tool */
    GraphicsButton pageItemButtons[11];
    GraphicsWidget widget8CE0;
    GraphicsWidgetList buttonList;       /* 0x8E50 */
    GraphicsWidget buttons[32];          /* 0x8F28 main controls; [25] is HandleGraphicsToolOptionButton's */
    GraphicsWidgetList frameList;        /* 0xBD28 animation frame panel */
    GraphicsWidget frameWidgets[18];     /* 0xBE00 see FRAME_* indexes */
    GraphicsWidgetList listD7E0;
    GraphicsWidget widgetsD8B8[9];       /* [3] text glyph sprite; [7] shows subEditLarge */
    GraphicsWidgetList slidePanel;       /* 0xE5A8 slid to y -32 and back (FadeOutScreen_021e46d4) */
    GraphicsWidget slideWidgets[6];      /* 0xE680 */
    GraphicsWidgetList listEF20;
    GraphicsWidgetList listsEFF8[4];
    GraphicsWidget widgetsF358[4];
    GraphicsWidget widgetsF918[4];       /* 0xF918 their sprite tiles back the object canvas layers */
    GraphicsWidget widgetsFED8[4];
    GraphicsWidget widgets10498[4];
    GraphicsWidget widgets10A58[4];
    GraphicsWidget widgets11018[4];      /* 0x11018 four single widgets */
    GraphicsWidgetList list115D8;
    GraphicsWidget widgets116B0[3];
    GraphicsWidgetList list11B00;
    GraphicsWidget widgets11BD8[15];
    GraphicsWidgetList list13168;
    GraphicsWidget widgets13240[9];
    GraphicsWidgetList list13F30;
    GraphicsWidget widgets14008[7];
    GraphicsWidgetList pickerList;       /* 0x14A18 frame picker (pick an animation, then a frame) */
    GraphicsWidget pickerWidgets[37];    /* 0x14AF0 see PICKER_* indexes */
    GraphicsWidgetList list18020;
    GraphicsWidgetList lists180F8[4];
    GraphicsWidget widgets18458[4];
    GraphicsWidget widgets18A18[4];
    GraphicsWidget widgets18FD8[4];
    GraphicsWidget widgets19598[4];
    GraphicsWidget widget19B58;
    GraphicsWidgetList list19CC8;
    GraphicsWidgetList lists19DA0[4];
    GraphicsWidget widgets1A100[4];
    GraphicsWidget pickerFrames[4];      /* 0x1A6C0 one per frame; hidden ones cannot be picked */
    GraphicsWidget widgets1AC80[4];
    GraphicsWidget widgets1B240[4];
    GraphicsWidget widget1B800;
    /* 0x1B970 a control whose destructor is inlined in the scene's: a
     * widget-like head (motion at +0x24, sound handle at +0xC0) and a scene
     * object at +0xC8 (DestroySceneObject). */
    unsigned char control1B970[0x24];
    unsigned char control1B970Motion[0xC0 - 0x24]; /* 0x1B994 */
    GraphicsSound control1B970Sound;     /* 0x1BA30 */
    unsigned char control1B970Object[0x1BE28 - 0x1BA38]; /* 0x1BA38 */
    /* 0x1BE28 a 0xDC-byte list control (as GraphicsObjectMenu.promptControl),
     * shown by OpenEditorObjectGridPanel_021ebf90; destructor inlined. */
    unsigned char gridControl[0x24];
    unsigned char gridControlMotion[0xB4 - 0x24]; /* 0x1BE4C */
    GraphicsCallback gridControlCallback; /* 0x1BEDC */
    unsigned char pad1BEE4[4];
    GraphicsSound gridControlSound;      /* 0x1BEE8 */
    unsigned char pad1BEF0[0x1BF04 - 0x1BEF0];
    GraphicsWidget widget1BF04;          /* 0x1BF04 */
    unsigned char textPanel[0x1C380 - 0x1C074]; /* 0x1C074 DestructTextPanel; the size of
                                          *         GraphicsObjectMenu.promptSprite */
    GraphicsWidget widgets1C380[5];      /* 0x1C380 */
    GraphicsWidget widgets1CAB0[2];
    int objectSize;                      /* 0x1CD90 0-3: (n + 1) * 16 px square */
    int toolStep;                        /* 0x1CD94 nonzero while a tool step runs; the ApplyCanvas*Step
                                          *         functions clear it when the step reports done */
    short previousTool;                  /* 0x1CD98 restored by CancelGraphicsSubTool */
    unsigned char pad1CD9A[2];
    unsigned char subEdit;               /* 0x1CD9C editing a 16x16 or 64x64 piece on its own canvas */
    unsigned char subEditLarge;          /* 0x1CD9D the piece is 64x64 */
    signed char canvasChanged;           /* 0x1CD9E set by edits (flips, frame steps, selection buttons);
                                          *         probably "needs saving" */
    unsigned char pad1CD9F[0x1CDA2 - 0x1CD9F];
    unsigned char undoSaved;             /* 0x1CDA2 SaveCanvasUndoSnapshot runs once per action */
    unsigned char pad1CDA3[0x1CDA5 - 0x1CDA3];
    unsigned char brushPanelShown;       /* 0x1CDA5 */
    unsigned char brushPanelSetting;     /* 0x1CDA6 copied to brushPanelShown by RefreshGraphicsEditorState */
    unsigned char pad1CDA7[0x1CDA9 - 0x1CDA7];
    unsigned char backgroundShown;       /* 0x1CDA9 probably toggled by ToggleBackgroundLayerButton (021eb2c0);
                                          *         turned off when onionSkinShown is turned on */
    unsigned char onionSkinShown;        /* 0x1CDAA toggled by ToggleFrameOverlayButton, which refuses for a
                                          *         one-frame animation; probably shows onionSkin */
    unsigned char pad1CDAB[0x1CDB4 - 0x1CDAB];
    int subPanelToggle;                  /* 0x1CDB4 copied to the toggle of the tool's sub-panel; also written
                                          *         as the animation byte by CommitGraphicsFrameAndShowPrompt */
    int subPanelValue;                   /* 0x1CDB8 */
    int pickerAnimation;                 /* 0x1CDBC animation chosen in the frame picker, -1 for none */
    int pickerFrame;                     /* 0x1CDC0 frame chosen in the frame picker */
    unsigned char flag1CDC4;             /* 0x1CDC4 picks the sound CancelGraphicsSubTool starts */
    unsigned char pad1CDC5[0x1CDCF - 0x1CDC5];
    unsigned char flag1CDCF;             /* 0x1CDCF RefreshGraphicsEditorState animates buttons[1] when set */
    unsigned char pad1CDD0[0x1CDD4 - 0x1CDD0];
    GraphicsTileLayer layers1CDD4[GRAPHICS_CANVAS_FRAMES]; /* 0x1CDD4 per frame, shows canvas1D240[frame] */
    GraphicsTileLayer layers1CE04[GRAPHICS_CANVAS_FRAMES]; /* 0x1CE04 per frame, shows canvas1D440[frame] */
    GraphicsTileLayer backgroundLayer;   /* 0x1CE34 shows backgroundCanvas (InitFirstFramePreview) */
    /* 0x1CE40 Two surfaces per frame: [frame][canvasBuffer] is the one being
     * drawn on, the other keeps the state before the last action (undo). */
    GraphicsCanvas canvas[GRAPHICS_CANVAS_FRAMES][2];
    GraphicsCanvas canvas1D240[4];
    GraphicsCanvas canvas1D440[4];
    GraphicsCanvas backgroundCanvas;     /* 0x1D640 the microgame background, shown behind an object
                                          *         (InitFirstFramePreview) */
    GraphicsCanvas canvas1D6C0[4];
    GraphicsCanvas canvas1D8C0;
    GraphicsCanvas canvas1D940[4];
    GraphicsCanvas frameBackups[GRAPHICS_CANVAS_FRAMES]; /* 0x1DB40 SaveFrameBuffersToBackup */
    int canvasBuffer;                    /* 0x1DD40 0 or 1, see canvas */
    int viewX;                           /* 0x1DD44 canvas centre on screen, from (128, 96) */
    int viewY;                           /* 0x1DD48 */
    unsigned char pad1DD4C[0x1DD54 - 0x1DD4C];
    int canvasWidth;                     /* 0x1DD54 surface size in pixels */
    int canvasHeight;                    /* 0x1DD58 */
    int imageWidth;                      /* 0x1DD5C drawable part, centred in the surface */
    int imageHeight;                     /* 0x1DD60 */
    int scrollX;                         /* 0x1DD64 canvas pixel at the centre of the view */
    int scrollY;                         /* 0x1DD68 */
    unsigned char pad1DD6C[0x1DD74 - 0x1DD6C];
    int scrollDirX;                      /* 0x1DD74 -1, 0, 1 while a canvas scroll button is held */
    int scrollDirY;                      /* 0x1DD78 */
    unsigned char pad1DD7C[0x1DD84 - 0x1DD7C];
    int zoom;                            /* 0x1DD84 screen pixels per canvas pixel: 1, 2, 4, 8 or 16 */
    unsigned char pad1DD88[0x1DD98 - 0x1DD88];
    int zoomScale;                       /* 0x1DD98 zoom << 12 */
    unsigned char pad1DD9C[0x1DDDC - 0x1DD9C];
    int viewMaxWidth;                    /* 0x1DDDC 0xC0 or 0x80 */
    int viewMaxHeight;                   /* 0x1DDE0 */
    int arrowDirX;                       /* 0x1DDE4 -1, 0, 1 while a scroll arrow is held */
    int arrowDirY;                       /* 0x1DDE8 */
    signed char glyphReady;              /* 0x1DDEC set by InitCanvasTextCursor */
    unsigned char pad1DDED[3];
    int glyphVramTarget;                 /* 0x1DDF0 GRAPHICS_SPRITE_VRAM */
    int optionPage;                      /* 0x1DDF4 option list page for tools other than 6 and 7 */
    unsigned char pad1DDF8[0x1DDFC - 0x1DDF8];
    /* Toggle and value of the sub-panel of each tool page. The tool icon
     * (widgetsD8B8[3]) shows animation value * 4 + 0x47, plus 1 when the
     * toggle is set (UpdateToggleButtonFrame1DDFC/1DE18/1DE2C). */
    unsigned char optionToggle;          /* 0x1DDFC tools other than 6 and 7 */
    unsigned char pad1DDFD[3];
    int optionValue;                     /* 0x1DE00 */
    unsigned char pad1DE04[0x1DE08 - 0x1DE04];
    short stampItem;                     /* 0x1DE08 chosen stamp on its page: pageItemGroup.selected */
    unsigned char pad1DE0A[2];
    int stampItemPage;                   /* 0x1DE0C page of the chosen stamp; BuildRotatedStampImage loads
                                          *         stamp stampItemPage * 11 + stampItem */
    int stampPage;                       /* 0x1DE10 GRAPHICS_TOOL_STAMP page */
    unsigned char pad1DE14[0x1DE18 - 0x1DE14];
    unsigned char stampFlip;             /* 0x1DE18 stamp tool toggle: horizontal flip (BuildRotatedStampImage) */
    unsigned char pad1DE19[3];
    int stampRotation;                   /* 0x1DE1C stamp tool value: rotation 0-3 (BuildRotatedStampImage) */
    unsigned char pad1DE20[0x1DE28 - 0x1DE20];
    int textPage;                        /* 0x1DE28 GRAPHICS_TOOL_TEXT page (RenderTextStampGlyphs) */
    unsigned char textToggle;            /* 0x1DE2C text tool toggle */
    unsigned char pad1DE2D[3];
    int textValue;                       /* 0x1DE30 text tool value */
    int fontSet;                         /* 0x1DE34 font set: LoadGraphicsEditorResourceSet loads
                                          *         target_0220313c[fontSet][0..2]; the option buttons of
                                          *         widgets13240 set it (ConfigureSelectionPrompt 021ea6e4) */
    int textCharSet;                     /* 0x1DE38 0-2, cycled by CycleGraphicsSubModeButton; probably
                                          *         the text tool's character set */
    unsigned char choice11BD8;           /* 0x1DE3C 1 + id of the button chosen in widgets11BD8, whose [14]
                                          *         is the cursor (SelectAnimationFrameButton); copied to
                                          *         subPanelToggle by ConfigureSelectionPrompt (021ea54c) */
    unsigned char pad1DE3D[0x1DE48 - 0x1DE3D];
    const unsigned char *brushMask;      /* 0x1DE48 probably the brush shape: one of the 0x100-byte tables
                                          *         021ffa28/b28/c28 (sizes 0-2), 021ffd28 for steps 3 and 0x13 */
    int selection1DE4C;                  /* 0x1DE4C cleared by InitCanvasTextCursor */
    short selectionWidth;                /* 0x1DE50 */
    short selectionHeight;               /* 0x1DE52 */
    unsigned char selectionPixels[GRAPHICS_SELECTION_BYTES]; /* 0x1DE54 FlipSelectionBufferHorizontally */
    unsigned char pad23E54[0x23E58 - 0x23E54];
    void *heap23E58;                     /* 0x23E58 */
    void *vtable23E5C;                   /* 0x23E5C */
} GraphicsEditor;
GRAPHICS_EDITOR_FIELD(GraphicsEditor, sceneManager, 0x10);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, controlFlags, 0x58);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, controlC84, 0xC84);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, editorPanelOpen, 0x24C4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, heap24C8, 0x24C8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, spriteParams, 0x24D0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, heap24E8, 0x24E8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fontFiles, 0x24F8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fonts, 0x2504);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, heap251C, 0x251C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, glyphSurface, 0x2574);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, images2664, 0x2664);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, images2894, 0x2894);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, imagesC2A4C, 0x2A4C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, soundEffects, 0x2B64);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, arrowScrollSound, 0x2B84);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, toolGroup, 0x2B8C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, toolGroup.selected, 0x2C62);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, toolButtons, 0x2C74);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, shapeGroup, 0x3AFC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampCategoryGroup, 0x48F8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampCategoryGroup.selected, 0x49CE);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, onionSkin, 0x259C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampSheet, 0x2614);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampImage, 0x263C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textOptionGroup, 0x5124);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, group5950, 0x5950);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, group5D20, 0x5D20);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, colorGroup, 0x654C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget7A8C, 0x7A8C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pageItemGroup, 0x7BFC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget8CE0, 0x8CE0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, buttons, 0x8F28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, frameList, 0xBD28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, frameWidgets, 0xBE00);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgetsD8B8, 0xD8B8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, slidePanel, 0xE5A8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, listEF20, 0xEF20);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgetsF358, 0xF358);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgets11018, 0x11018);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, list115D8, 0x115D8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, list11B00, 0x11B00);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, list13168, 0x13168);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, list13F30, 0x13F30);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerList, 0x14A18);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerWidgets, 0x14AF0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, list18020, 0x18020);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgets18458, 0x18458);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget19B58, 0x19B58);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, list19CC8, 0x19CC8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgets1A100, 0x1A100);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerFrames, 0x1A6C0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget1B800, 0x1B800);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, control1B970, 0x1B970);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, control1B970Motion, 0x1B994);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, control1B970Sound, 0x1BA30);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, control1B970Object, 0x1BA38);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, gridControl, 0x1BE28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, gridControlMotion, 0x1BE4C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, gridControlSound, 0x1BEE8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget1BF04, 0x1BF04);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textPanel, 0x1C074);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, gridControlCallback, 0x1BEDC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgets1C380, 0x1C380);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgets1CAB0, 0x1CAB0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, objectSize, 0x1CD90);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, previousTool, 0x1CD98);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subEdit, 0x1CD9C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasChanged, 0x1CD9E);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, undoSaved, 0x1CDA2);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, brushPanelShown, 0x1CDA5);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backgroundShown, 0x1CDA9);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, onionSkinShown, 0x1CDAA);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subPanelToggle, 0x1CDB4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerAnimation, 0x1CDBC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, flag1CDC4, 0x1CDC4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, flag1CDCF, 0x1CDCF);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, layers1CDD4, 0x1CDD4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, layers1CE04, 0x1CE04);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvas, 0x1CE40);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvas1D240, 0x1D240);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backgroundLayer, 0x1CE34);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backgroundCanvas, 0x1D640);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvas1D8C0, 0x1D8C0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, frameBackups, 0x1DB40);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasBuffer, 0x1DD40);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasWidth, 0x1DD54);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, scrollX, 0x1DD64);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, scrollDirX, 0x1DD74);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoom, 0x1DD84);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoomScale, 0x1DD98);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, viewMaxWidth, 0x1DDDC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, arrowDirX, 0x1DDE4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, glyphReady, 0x1DDEC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, optionPage, 0x1DDF4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, optionToggle, 0x1DDFC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, optionValue, 0x1DE00);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampItem, 0x1DE08);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampItemPage, 0x1DE0C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampPage, 0x1DE10);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampFlip, 0x1DE18);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampRotation, 0x1DE1C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textPage, 0x1DE28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textToggle, 0x1DE2C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textValue, 0x1DE30);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fontSet, 0x1DE34);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textCharSet, 0x1DE38);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, choice11BD8, 0x1DE3C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, brushMask, 0x1DE48);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionWidth, 0x1DE50);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionPixels, 0x1DE54);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, heap23E58, 0x23E58);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, vtable23E5C, 0x23E5C);

/* ---- Object screen --------------------------------------------------- */

typedef struct GraphicsObjectMenu {
    void *vtable;                        /* 0x0 */
    unsigned char pad4[0x10 - 4];
    void *sceneManager;                  /* 0x10 passed to RequestSceneMode and SetSceneDirtyFlag */
    unsigned char pad14[0x38 - 0x14];
    void *vtable38;                      /* 0x38 the scene's own control */
    unsigned char pad3C[0x58 - 0x3C];
    unsigned char controlFlags;          /* 0x58 GRAPHICS_SCENE_BUSY, as in GraphicsEditor */
    unsigned char pad59[0xC84 - 0x59];
    unsigned char controlC84[4];         /* 0xC84 as in GraphicsEditor */
    unsigned char padC88[0x22E4 - 0xC88];
    unsigned char helpText[4];           /* 0x22E4 start of the help text control: SetModeIfChanged
                                          *        sets its message (0x110000 when the selector opens) */
    unsigned char pad22E8[0x24C5 - 0x22E8];
    signed char overlayShown;            /* 0x24C5 set when widget99A0 slides in (ShowEditorOverlayControl) */
    unsigned char pad24C6[2];
    void *heap24C8;                      /* 0x24C8 heap blocks freed by the destructor */
    void *heap24CC;
    int spriteParams[2];                 /* 0x24D0 */
    GraphicsSurface promptImage;         /* 0x24D8 the prompt text is drawn into it (DrawPromptText) */
    GraphicsSurface images2500[4];         /* 0x2500 */
    GraphicsSurface images25A0[2];
    GraphicsImageC imagesC25F0[6];
    GraphicsSound soundEffects;          /* 0x2668 PlaySoundEffect */
    GraphicsSound sound2670;             /* 0x2670 stopped by StopAndPlaySoundIfFlagged */
    GraphicsWidgetList list2678;
    GraphicsWidget widgets2750[10];      /* 0x2750 [8] at 0x32D0 */
    GraphicsWidgetList list35B0;
    GraphicsWidget widgets3688[34];
    GraphicsWidgetList list6768;
    GraphicsWidget widgets6840[16];
    GraphicsWidgetList list7F40;
    GraphicsWidget widgets8018[7];
    GraphicsWidgetList list8A28;
    GraphicsWidget widgets8B00[3];
    GraphicsWidgetList slidePanel;       /* 0x8F50 slid to y -32 and back (FadeOutScreen_021f7604) */
    GraphicsWidget slideWidgets[6];
    GraphicsWidgetList list98C8;
    GraphicsWidget widget99A0;
    GraphicsWidgetList list9B10;
    GraphicsWidget widgets9BE8[2];
    GraphicsWidgetList framePanel;       /* 0x9EC8 SetFrameEditorPanelCallback */
    GraphicsWidget framePanelWidgets[2];
    GraphicsWidgetList listA280;
    GraphicsWidget widgetsA358[4];
    GraphicsWidgetList digitList;        /* 0xA918 */
    GraphicsWidget digits[4];            /* 0xA9F0 [1] ones, [2] tens, [3] hundreds */
    GraphicsWidgetList listAFB0;
    GraphicsWidgetList listsB088[4];
    GraphicsWidget widgetsB3E8[4];
    GraphicsWidget widgetB9A8;
    GraphicsWidget widgetBB18;
    GraphicsWidget widgetsBC88[4];
    GraphicsWidget widgetC248;
    GraphicsWidgetList listC3B8;
    GraphicsWidgetList listsC490[4];
    GraphicsWidget widgetsC7F0[4];
    GraphicsWidget widgetsCDB0[4];
    GraphicsWidget widgetsD370[4];
    GraphicsWidget widgetsD930[16];
    GraphicsWidgetList listF030;
    GraphicsWidget sizeIcon;             /* 0xF108 animation = objectSize */
    GraphicsWidget widgetF278;
    unsigned char textWidget[0xF7D8 - 0xF3E8]; /* 0xF3E8 ConstructSceneTextWidget */
    unsigned char promptControl[0xB4];   /* 0xF7D8 ConstructListControl */
    GraphicsCallback promptCallback;     /* 0xF88C callback of promptControl */
    unsigned char padF894[0xF8B4 - 0xF894];
    unsigned char promptSprite[0xFBC0 - 0xF8B4]; /* 0xF8B4 InitPromptSprite */
    signed char objectSize;              /* 0xFBC0 0-3, GetObjectAnimationByte(game, object); 0 in menu mode 0 */
    unsigned char padFBC1[3];
    int fieldFBC4;                       /* 0xFBC4 -1 after construction */
    signed char fieldFBC8;               /* 0xFBC8 1 after construction */
    unsigned char padFBC9[3];
    int frameCost;                       /* 0xFBCC 16x16 cells per frame, (objectSize + 1) squared */
    int animation;                       /* 0xFBD0 chosen animation 0-3, -1 for none; 0 after construction */
    int selectorObject;                  /* 0xFBD4 object shown in the animation selector: set from
                                          *        target_021a2c64 when the selector opens; 0 after construction */
    unsigned char menuControls[0x1B224 - 0xFBD8]; /* 0xFBD8 ConstructSceneMenuControls; probably the
                                          *        name editor (SetScrollValueBottom_021fb984) */
    unsigned char widgetArray1B224[0xC]; /* 0x1B224 InitWidgetArray */
    void *vtable1B230;                   /* 0x1B230 a resource handle (ConstructResourceHandle) with its
                                          *         own vtable */
} GraphicsObjectMenu;
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sceneManager, 0x10);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, controlFlags, 0x58);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, controlC84, 0xC84);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, helpText, 0x22E4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, overlayShown, 0x24C5);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, spriteParams, 0x24D0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, images2500, 0x2500);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, imagesC25F0, 0x25F0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, soundEffects, 0x2668);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sound2670, 0x2670);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgets2750, 0x2750);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgets2750[8], 0x32D0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, list35B0, 0x35B0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, list6768, 0x6768);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, list7F40, 0x7F40);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, list8A28, 0x8A28);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, slidePanel, 0x8F50);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, list98C8, 0x98C8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, list9B10, 0x9B10);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, framePanel, 0x9EC8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, listA280, 0xA280);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, digitList, 0xA918);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, digits[1].image, 0xAC28);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, listAFB0, 0xAFB0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetsB3E8, 0xB3E8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetsBC88, 0xBC88);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, listC3B8, 0xC3B8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetsC7F0, 0xC7F0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetsD930, 0xD930);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, listF030, 0xF030);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sizeIcon, 0xF108);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetF278, 0xF278);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, textWidget, 0xF3E8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, promptControl, 0xF7D8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, promptCallback, 0xF88C);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, promptSprite, 0xF8B4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, objectSize, 0xFBC0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, fieldFBC4, 0xFBC4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, fieldFBC8, 0xFBC8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, frameCost, 0xFBCC);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, animation, 0xFBD0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, selectorObject, 0xFBD4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, menuControls, 0xFBD8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetArray1B224, 0x1B224);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, vtable1B230, 0x1B230);

#endif
