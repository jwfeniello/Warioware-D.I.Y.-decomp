/* The two scene objects of the graphics editor (ov017):
 *
 * - GraphicsEditor, the paint screen: canvas, tools, colours, zoom, frames
 *   (functions 021de4e0-021f662c; built by ConstructGraphicsEditorPaintScene).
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

/* An 8-byte sound handle (DestructSoundPlayer). PlaySoundEffect plays a
 * one-shot effect on it; PlaySoundOnce (02005bbc) starts a sound unless one
 * is already playing on the handle; StopSoundPlayer stops it. */
typedef struct GraphicsSound {
    unsigned char bytes[8];
} GraphicsSound;

/* A 0x28-byte canvas surface (DestructImageBuffer, or the ITCM destructor
 * 01ff81fc): CanvasSurface of wwdiy/canvas.h. FillCanvas clears one,
 * WritePackedTileRegion unpacks tiles into one, QueueCanvasToVram and
 * CopyCanvasToVram copy between one and VRAM. */
typedef CanvasSurface GraphicsSurface;
GRAPHICS_EDITOR_SIZE(GraphicsSurface, 0x28);

/* An 8-byte NNS font object (NNS_G2dFontInitAuto). */
typedef struct GraphicsFont {
    unsigned char bytes[8];
} GraphicsFont;
GRAPHICS_EDITOR_SIZE(GraphicsFont, 8);

/* A 0x14-byte image holder (DestructTilemap). */
typedef struct GraphicsImageC {
    unsigned char bytes[0x14];
} GraphicsImageC;

/* A 0x80-byte canvas (freed with DestructBitmapData) that starts with a
 * GraphicsSurface: SetupGraphicsCanvasView calls InitCanvasSurface on it and
 * sets the clip rectangle at 0x18-0x24. The ITCM canvas code draws into it
 * (GetCanvasPixel, FillCanvas, the tool steps); CopyCanvasLayerBuffer
 * copies one into another. */
typedef struct GraphicsCanvas {
    GraphicsSurface surface;
    unsigned char pad28[0x80 - 0x28];
} GraphicsCanvas;
GRAPHICS_EDITOR_SIZE(GraphicsCanvas, 0x80);

/* A 0xC-byte tile layer that shows a canvas on screen (SetTileLayer,
 * QueueTileLayerUpload, MapTileLayerToBg). */
typedef struct GraphicsTileLayer {
    unsigned char bytes[0xC];
} GraphicsTileLayer;

/* What a widget's +0x04 points to. */
typedef struct GraphicsWidgetInfo {
    unsigned char pad0[0x14];
    short pressSound;                  /* 0x14 played on press (SelectGraphicsTextColor) */
} GraphicsWidgetInfo;

/* The 0x170-byte control used for buttons, sprites and labels (freed with
 * DestructSprite). Press handlers get the touched widget as their
 * second argument. */
typedef struct GraphicsWidget {
    void *vtable;
    const GraphicsWidgetInfo *info;    /* 0x04 */
    unsigned char pad8[0xC - 0x8];
    int timer;                         /* 0x0C probably a frame counter in 4.12 fixed point:
                                        *      ScaleInFontHintIcon shows fontWidgets[7] once
                                        *      timer >> 12 reaches 12 */
    unsigned char pad10[0x14 - 0x10];
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    unsigned short halfWidth;          /* 0x1A probably half the touch area, as in GraphicsCanvasControl:
                                        *      OpenFrameResizeScreen sets the resize cursor's to half
                                        *      the smaller object size + 2 */
    unsigned short halfHeight;         /* 0x1C (unsigned: the store in OpenFrameResizeScreen) */
    unsigned char touchIndex;          /* 0x1E latest entry of the touch history (DragFrameResizeCursor) */
    unsigned char pad1F;
    unsigned char flags0 : 3;          /* 0x20 */
    unsigned char visible : 1;         /*      bit 3 (SetControlVisibility) */
    unsigned char flags4 : 3;
    unsigned char touchDisabled : 1;   /*      bit 7: FindHitWidget (0200fdd8) skips the widget while
                                        *      set; SetGraphicsEditorControlsFlag writes it, and
                                        *      RefreshSourceObjectButtons sets it on the objects that
                                        *      cannot be picked */
    unsigned char state : 6;           /* 0x21 bits 4-6 cleared when the widget is hidden */
    unsigned char held : 1;            /*      bit 6: press handlers act only while set */
    unsigned char state7 : 1;
    unsigned char pad22[2];
    unsigned char motion[8];           /* 0x24 animation (UpdateAnimationTimer, DestructMotion) */
    unsigned char active : 1;          /* 0x2C bit 0, written by SetAnimationActive; probably enables the control */
    unsigned char motionFlags : 7;
    unsigned char pad2D[0x30 - 0x2D];
    int motionSpeed;                   /* 0x30 probably 4.12 fixed point: ArrangeEditorFramePreviews
                                        *      stores 0x1000000 / speed table entry */
    unsigned char pad34[0x38 - 0x34];
    short originX;                     /* 0x38 added to x, y for the position on screen */
    short originY;                     /* 0x3A (MoveGraphicsToolHighlight) */
    unsigned char pad3C[0x40 - 0x3C];
    unsigned char flags40;             /* 0x40 bit 0 cleared before the hint text restarts
                                        *      (SelectGraphicsFontSet) */
    unsigned char pad41[0x54 - 0x41];
    short touchX;                      /* 0x54 probably where the stylus touched the widget, relative */
    short touchY;                      /* 0x56 to x, y: DragFrameResizeCursor subtracts x + touchX
                                        *      from the touch point (as GraphicsCanvasControl) */
    void *receiver;                    /* 0x58 object the callbacks run on: the scene's control
                                        *      at 0x38 (StartCanvasSweepClear) */
    GraphicsCallback updateCallback;   /* 0x5C probably called every frame while set:
                                        *      MoveCanvasSweepWidgets moves sweepWidgets[1] one
                                        *      line per call and clears it at the end */
    unsigned char pad64[0x6C - 0x64];
    GraphicsCallback pressCallback;    /* 0x6C press handler (editor, widget): the picker buttons
                                        *      get ShowFramePickerFrames and others */
    GraphicsCallback releaseCallback;  /* 0x74 MenuSprite.release: the resize cursor has one */
    unsigned char pad7C[0x8C - 0x7C];
    GraphicsCallback hold8C;           /* 0x8C and 0x94 as in MenuSprite: called while the widget is held */
    GraphicsCallback hold94;           /*      (DragFrameResizeCursor for the resize cursor) */
    GraphicsCallback callback9C;       /* 0x9C MenuSprite.callback9C, probably called on a repeat while
                                        *      held: buttons 19, 20, 26 and 27 and the frame step
                                        *      buttons have one */
    GraphicsCallback callbackA4;       /* 0xA4 set on a pressed button by SwapCanvasUndoBuffer;
                                        *      the callbacks clear it when they run */
    unsigned char padAC[0xB4 - 0xAC];
    GraphicsCallback callback;         /* 0xB4 called when its animation ends */
    unsigned char id;                  /* 0xBC button number: the index of a frame or animation button */
    unsigned char padBD[0xC0 - 0xBD];
    GraphicsSound sound;               /* 0xC0 DestructSoundPlayer */
    /* 0xC8 sprite image (GetSpriteTileNumber, SetSpriteAnimationIndex). The
     * sprite object runs to the end of the widget; imageTimer,
     * imageFrameTime and imageAnimation are members of it. */
    unsigned char image[0xF4 - 0xC8];
    int imageTimer;                    /* 0xF4 probably the time into the sprite animation
                                        *      (UpdateGraphicsMenuObjects restarts it) */
    unsigned char padF8[0xFC - 0xF8];
    int imageFrameTime;                /* 0xFC probably the time per sprite frame: SetAnimationSpeedIcon
                                        *      stores 0xF000000 / speed table entry */
    unsigned char pad100[0x140 - 0x100];
    short imageAnimation;              /* 0x140 probably the sprite animation index: MoveGraphicsToolHighlight
                                        *       copies a colour button's to the highlight */
    unsigned char pad142[0x164 - 0x142];
    /* 0x164 probably OAM attribute 2 of the sprite: the palette is the top
     * four bits. PopulateObjectAnimationSelector clears it, ConfigureObjectFrameGrid
     * sets palette 2 on an empty animation's button, RefreshObjectSlotIcons
     * palette 1 on the chosen object. */
    unsigned short imageTile : 10;
    unsigned short imagePriority : 2;  /*       (UpdateGraphicsMenuObjects) */
    unsigned short imagePalette : 4;
    unsigned char pad166[0x16C - 0x166];
    short imageEngine;                 /* 0x16C VRAM target bits of the sprite's engine: RefreshObjectSlotIcons
                                        *       copies an icon to imageEngine | GRAPHICS_OBJ */
    unsigned char pad16E[0x170 - 0x16E];
} GraphicsWidget;
GRAPHICS_EDITOR_FIELD(GraphicsWidget, info, 0x04);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, timer, 0x0C);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, flags40, 0x40);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, receiver, 0x58);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, updateCallback, 0x5C);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, pressCallback, 0x6C);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, x, 0x14);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, halfWidth, 0x1A);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, touchIndex, 0x1E);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, touchX, 0x54);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, pad22, 0x22);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, motion, 0x24);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, releaseCallback, 0x74);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, hold8C, 0x8C);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, callback9C, 0x9C);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, callbackA4, 0xA4);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, callback, 0xB4);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, id, 0xBC);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, sound, 0xC0);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, motionSpeed, 0x30);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, originX, 0x38);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, image, 0xC8);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, imageTimer, 0xF4);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, imageAnimation, 0x140);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, imageFrameTime, 0xFC);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, pad166, 0x166);
GRAPHICS_EDITOR_FIELD(GraphicsWidget, imageEngine, 0x16C);
GRAPHICS_EDITOR_SIZE(GraphicsWidget, 0x170);

/* Sets `active` (bit 0 at 0x2C) of any control to bit 0 of value, written
 * on the byte with masks. A bitfield store compiles the same for constants
 * and byte fields, but for some int values it adds an "and 0xFF" or moves
 * instructions, so functions that need the retail order use this. */
#define GRAPHICS_WIDGET_ACTIVE_BYTE(widget) (((unsigned char *)(widget))[0x2C])
#define GRAPHICS_SET_ACTIVE(widget, value) (GRAPHICS_WIDGET_ACTIVE_BYTE(widget) = (unsigned char) ((GRAPHICS_WIDGET_ACTIVE_BYTE(widget) & ~1) | ((value) & 1)))

/* The 0xD8-byte list object in front of each widget array (freed with
 * DestructDisplayContainer). Moving it (MoveDisplayObjectTo)
 * moves the whole array. */
typedef struct GraphicsWidgetList {
    unsigned char head[0xC];
    int timer;                         /* 0x0C as GraphicsWidget.timer; ToggleAnimationPlayback
                                        *      sets playerList's to -0x8000 */
    unsigned char pad10[0x14 - 0x10];
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    unsigned short halfWidth;          /* 0x1A half the touch area, as in GraphicsWidget */
    unsigned short halfHeight;         /* 0x1C (RefreshGraphicsFramePreviews) */
    unsigned char pad1E[0x20 - 0x1E];
    unsigned char flags20;             /* 0x20 bit 7 written by SetGraphicsEditorControlsFlag,
                                        *      as GraphicsWidget.touchDisabled */
    unsigned char flags21;             /* 0x21 bit 0 set for pickerAnimationPanel (InitGraphicsEditorScene) */
    unsigned char pad22[0x2C - 0x22];
    unsigned char active : 1;          /* 0x2C bit 0 (SetAnimationActive) */
    unsigned char motionFlags : 7;
    unsigned char pad2D[0x38 - 0x2D];
    short originX;                     /* 0x38 as in GraphicsWidget; AnimateGraphicsFrameDeletion */
    short originY;                     /* 0x3A moves those of playerFrames up */
    unsigned char pad3C[0x58 - 0x3C];
    void *receiver;                    /* 0x58 as GraphicsWidget.receiver */
    GraphicsCallback updateCallback;   /* 0x5C as GraphicsWidget.updateCallback; UpdateFrameAnimationControls
                                        *      clears playerList's */
    unsigned char pad64[0x6C - 0x64];
    GraphicsCallback pressCallback;    /* 0x6C as GraphicsWidget.pressCallback */
    unsigned char pad74[0xBC - 0x74];
    unsigned char id;                  /* 0xBC frame number (pickerFrameSlots) */
    unsigned char padBD[0xD8 - 0xBD];
} GraphicsWidgetList;
GRAPHICS_EDITOR_FIELD(GraphicsWidgetList, timer, 0x0C);
GRAPHICS_EDITOR_FIELD(GraphicsWidgetList, flags20, 0x20);
GRAPHICS_EDITOR_FIELD(GraphicsWidgetList, originX, 0x38);
GRAPHICS_EDITOR_FIELD(GraphicsWidgetList, receiver, 0x58);
GRAPHICS_EDITOR_FIELD(GraphicsWidgetList, updateCallback, 0x5C);
GRAPHICS_EDITOR_FIELD(GraphicsWidgetList, pressCallback, 0x6C);
GRAPHICS_EDITOR_FIELD(GraphicsWidgetList, id, 0xBC);
GRAPHICS_EDITOR_SIZE(GraphicsWidgetList, 0xD8);

/* A 0x174-byte menu button (DestructDisplayButton): a widget with four
 * more bytes. */
typedef struct GraphicsButton {
    GraphicsWidget widget;
    unsigned char tail[4];
} GraphicsButton;
GRAPHICS_EDITOR_SIZE(GraphicsButton, 0x174);

/* The 0xE8-byte group in front of an array of buttons
 * (DestructRadioButtonContainer). It keeps the index of the chosen button
 * (SelectRadioButton sets it). */
typedef struct GraphicsButtonGroup {
    unsigned char head[0x14];
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[2];
    unsigned short halfWidth;          /* 0x1A half the touch area, as in GraphicsWidget */
    unsigned short halfHeight;         /* 0x1C */
    unsigned char pad1E[2];
    unsigned char flags20;             /* 0x20 bit 7 written by SetGraphicsEditorControlsFlag */
    unsigned char pad21[0x2C - 0x21];
    unsigned char active : 1;          /* 0x2C bit 0 (SetAnimationActive) */
    unsigned char motionFlags : 7;
    unsigned char pad2D[0xD6 - 0x2D];
    short selected;                    /* 0xD6 */
    unsigned char padD8[2];
    unsigned char flagDA;              /* 0xDA 1 for colorGroup and pageItemGroup, the two groups with
                                        *      a touch area; probably chooses by dragging too */
    unsigned char padDB[0xE8 - 0xDB];
} GraphicsButtonGroup;
GRAPHICS_EDITOR_FIELD(GraphicsButtonGroup, flags20, 0x20);
GRAPHICS_EDITOR_FIELD(GraphicsButtonGroup, x, 0x14);
GRAPHICS_EDITOR_FIELD(GraphicsButtonGroup, halfWidth, 0x1A);
GRAPHICS_EDITOR_FIELD(GraphicsButtonGroup, selected, 0xD6);
GRAPHICS_EDITOR_FIELD(GraphicsButtonGroup, flagDA, 0xDA);
GRAPHICS_EDITOR_SIZE(GraphicsButtonGroup, 0xE8);

/* The 0x4B8-byte touch control over the canvas (GraphicsEditor at 0x1B970;
 * its destructor is inlined in the scene's). SetupGraphicsCanvasView sets
 * its rectangle and callbacks. */
typedef struct GraphicsCanvasControl {
    unsigned char head[0x10];
    short touchLeft;                   /* 0x10 subtracted from touch x and y to get positions */
    short touchTop;                    /* 0x12 in the control (OnGraphicsCanvasTouchDrag, 021e5dbc) */
    short x;                           /* 0x14 centre on screen: viewX + 128 */
    short y;                           /* 0x16 viewY + 96 */
    unsigned char pad18[2];
    short halfWidth;                   /* 0x1A half the shown image size, at most viewMaxWidth / 2 */
    unsigned short halfHeight;         /* 0x1C (unsigned: the store in OpenFrameResizeScreen) */
    unsigned char touchIndex;          /* 0x1E latest entry of the touch history (target_020c97d8) */
    unsigned char pad1F;
    unsigned char flags20;             /* 0x20 OnGraphicsCanvasTouchDown saves an undo snapshot
                                        *      only while bit 7 is clear */
    unsigned char flags21;             /* 0x21 bit 3 set by SetupGraphicsCanvasView */
    unsigned char pad22[2];
    unsigned char motion[8];           /* 0x24 DestructMotion */
    unsigned char pad2C[0x54 - 0x2C];
    short touchX;                      /* 0x54 probably the touch position in the control: */
    short touchY;                      /* 0x56 shape and selection steps start there */
    void *receiver;                    /* 0x58 the scene's control at 0x38 */
    unsigned char pad5C[0x6C - 0x5C];
    /* 0x6C member function pointers from the table at 02202600, with the
     * this adjustment lowered by 0x70; table offsets 0x2D8, 0x2C8, 0x598,
     * 0x2D0, 0x2C0, 0x2B8 in order. */
    GraphicsCallback callbacks[6];
    unsigned char pad9C[0xC0 - 0x9C];
    GraphicsSound sound;               /* 0xC0 */
    unsigned char object[0x4B8 - 0xC8]; /* 0xC8 DestructMask */
} GraphicsCanvasControl;
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, touchLeft, 0x10);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, x, 0x14);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, touchIndex, 0x1E);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, halfWidth, 0x1A);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, flags20, 0x20);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, flags21, 0x21);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, touchX, 0x54);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, receiver, 0x58);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, callbacks, 0x6C);
GRAPHICS_EDITOR_FIELD(GraphicsCanvasControl, sound, 0xC0);
GRAPHICS_EDITOR_SIZE(GraphicsCanvasControl, 0x4B8);

/* ---- Globals --------------------------------------------------------- */

/* What the paint screen edits (target_021a2c94). GetGraphicsEditTargetData
 * picks the data by it; ResetGraphicsCanvasForAssetType picks the canvas size. */
enum GraphicsEditTarget {
    GRAPHICS_EDIT_BACKGROUND = 0,      /* 192x128 background of the microgame */
    GRAPHICS_EDIT_OBJECT = 1,          /* a frame of an object animation, 16-64 px square */
    /* a panel of a comic (ov014), 192x128 at 1 bpp: GetComicPanel(comic,
     * gGraphicsEditFrame) returns the panel; gGraphicsEditFrame
     * (data_021a2c88, the frame for objects) is the panel number 0-3 here.
     * The main names GetComicPanel and "record slot" predate this. */
    GRAPHICS_EDIT_COMIC_PANEL = 2,
    /* 3-5 edit the same kinds of data with a size taken from target_021a2c84
     * and target_021a2bc0 (in 8 px units); they also load message banks
     * 0x34 and 0x35 (IsGraphicsEditTargetPart). */
    GRAPHICS_EDIT_BACKGROUND_PART = 3,
    GRAPHICS_EDIT_OBJECT_PART = 4,
    GRAPHICS_EDIT_COMIC_PANEL_PART = 5 /* named by analogy; SetupGraphicsCanvasView loads nothing for it */
};

/* The app state global target_021cad24. */
typedef struct GraphicsAppState {
    unsigned char pad0[0xB08];
    unsigned char saveNeeded;          /* 0xB08 set when save data changed; SaveOwnPatternsAndStamps
                                        *       then commits the save (WriteSaveAndWait) */
    unsigned char padB09[0xB2C - 0xB09];
    unsigned char *game;               /* 0xB2C the microgame being edited (021cb850) */
} GraphicsAppState;
GRAPHICS_EDITOR_FIELD(GraphicsAppState, saveNeeded, 0xB08);
GRAPHICS_EDITOR_FIELD(GraphicsAppState, game, 0xB2C);

/* ---- Paint screen ---------------------------------------------------- */

/* Paint tools: GraphicsEditor.toolGroup.selected. Only these two are
 * confirmed (ApplyGraphicsEditorToolMode loads the stamp sheet for 6 and the
 * font glyphs for 7; the prompt and page counter differ for both). */
enum GraphicsTool {
    GRAPHICS_TOOL_STAMP = 6,
    GRAPHICS_TOOL_TEXT = 7
};

/* GraphicsEditor.toolStep values of the selection tool (tool 8). The other
 * steps are listed in docs/graphics_editor.md. */
enum GraphicsToolStep {
    GRAPHICS_STEP_SELECTION_DRAG = 4,    /* dragging the rectangle */
    GRAPHICS_STEP_SELECTION_MADE = 5,    /* rectangle chosen */
    GRAPHICS_STEP_SELECTION_GRABBED = 6, /* the selection is being moved (grabX/grabY) */
    GRAPHICS_STEP_SELECTION_DONE = 7     /* the selection was put down (ApplyGraphicsSelection),
                                          * put back (RestoreGraphicsSelectionLayers) or
                                          * filled with the blank colour (ClearGraphicsSelection) */
};

/* GraphicsEditor.controlFlags bit 7: set when a panel animation starts and
 * cleared by its end callback. Probably blocks input meanwhile. */
#define GRAPHICS_SCENE_BUSY 0x80

#define GRAPHICS_CANVAS_FRAMES 4    /* canvas surfaces kept per animation frame */
#define GRAPHICS_SELECTION_BYTES (192 * 128) /* one byte per pixel of the largest canvas */

/* Indexes into GraphicsEditor.frameWidgets. */
#define FRAME_NAME_LABEL 1          /* animation name (DrawEditedAnimationName) */
#define FRAME_NUMBER 2              /* current frame, animation = frame */
#define FRAME_MARKER 3              /* moved to x = 0xB2 + frame * 12 */
#define FRAME_COUNT 4               /* animation = frame count - 1 */
/* Animation 1 (probably greyed out) at 4 frames or when one more frame
 * does not fit the free object tiles (UpdateFrameAddDeleteButtons), as
 * PressAddFrameButton (021ea97c) refuses then; probably the add frame
 * button. */
#define FRAME_ADD_BUTTON 5
/* Animation 1 for a one-frame animation; probably the delete frame button
 * (021eac60 refuses then). */
#define FRAME_DELETE_BUTTON 6
#define FRAME_PLAY_BUTTON 9         /* icon by animationPlaying and speed (UpdatePlayButtonIcon) */
#define FRAME_BACKGROUND_BUTTON 10  /* ToggleBackgroundLayerButton */
#define FRAME_ONION_SKIN_BUTTON 11  /* ToggleFrameOverlayButton */
/* GraphicsEditor.playerWidgets. */
#define PLAYER_SPEED 0              /* the animation's speed (GetObjectArtRate) */
#define PLAYER_PLAYING 1            /* shown while the animation plays */
#define PLAYER_EDITED_MARK 2        /* beside the cel being edited */
#define PLAYER_CURSOR 3             /* on the cel being edited, or on the object's place on the background */
#define FRAME_STEP_BUTTONS 12       /* [12] and [13], shown when there are 2+ frames */
/* The arrows that move the object on the microgame's screen
 * (UpdateGraphicsEditorFrame); held ones set arrowDirX/Y. */
#define FRAME_OBJECT_UP 14
#define FRAME_OBJECT_DOWN 15
#define FRAME_OBJECT_LEFT 16
#define FRAME_OBJECT_RIGHT 17

/* Indexes into GraphicsEditor.pickerWidgets (the frame picker). */
#define PICKER_CURSOR 32            /* moved onto the touched animation or frame */
/* [33] is the OK button: its pressCallback is ShowFramePickerFrames
 * (go on to the frames) while an animation is picked (OpenEditorGridPanel)
 * and PasteSelectedGraphicsFrame while a frame is picked, which refuses the
 * frame being edited; the button shows animation 2 (probably greyed) then.
 * [34] goes back: CloseFramePicker, then ReturnToFramePickerAnimations. */
#define PICKER_OK_BUTTON 33
#define PICKER_BACK_BUTTON 34
#define PICKER_NAME_WIDGETS 35      /* [35] and [36]; [36] shows the animation name */

/* Indexes into GraphicsEditor.textColorWidgets, fontWidgets and speedWidgets. */
#define TEXT_COLOR_CURSOR 14        /* moved onto the chosen colour */
#define FONT_CURSOR 6               /* moved onto the chosen font set */
#define FONT_HINT_ICON 7            /* scaled in by ScaleInFontHintIcon when the hint ends */
#define FONT_HINT_TEXT 8            /* draws the hint text (DrawGraphicsEditorHintText) */
#define SPEED_CURSOR 5              /* moved onto the chosen speed */
#define SPEED_ICON 6

/* Indexes into GraphicsEditor.buttons (the main controls). */
#define MAIN_BUTTON_COUNT 32
#define BUTTON_PANEL 1              /* hidden while editorPanelOpen (RefreshGraphicsCanvasControls) */
/* The four scroll arrows around the canvas view: RefreshGraphicsCanvasControls
 * places them, ClampCanvasScrollAndUpdateArrows shows each one only while
 * the image is larger than the view on its axis and the scroll is not at
 * its edge. */
#define BUTTON_SCROLL_UP 28
#define BUTTON_SCROLL_DOWN 29
#define BUTTON_SCROLL_LEFT 30
#define BUTTON_SCROLL_RIGHT 31
/* Undo and redo (HandleGraphicsToolOptionButton; its callback is
 * SwapCanvasUndoBuffer, which swaps the undo buffers). */
#define BUTTON_UNDO 25

/* Index into GraphicsEditor.toolCursors: the highlight that
 * MoveGraphicsToolHighlight moves onto the chosen colour, stamp or glyph
 * button. */
#define TOOL_HIGHLIGHT 3

typedef struct GraphicsEditor {
    void *vtable;                        /* 0x0 */
    unsigned char pad4[0x10 - 4];
    void *sceneManager;                  /* 0x10 passed to RequestSceneMode and SetSceneDirtyFlag */
    unsigned char pad14[0x38 - 0x14];
    void *vtable38;                      /* 0x38 the scene's own control */
    unsigned char pad3C[0x58 - 0x3C];
    unsigned char controlFlags;          /* 0x58 flags (+0x20) of the control at 0x38; GRAPHICS_SCENE_BUSY */
    unsigned char pad59[0x94 - 0x59];
    GraphicsCallback updateCallback;     /* 0x94 +0x5C of the control at 0x38 (as GraphicsWidget.updateCallback):
                                          *      probably called every frame. OnGraphicsCanvasTouchDown sets
                                          *      it after a fill; the canvas clear effects set their step
                                          *      functions (StartCanvasSweepClear and others) */
    unsigned char pad9C[0xEC - 0x9C];
    GraphicsCallback animationEndCallback; /* 0xEC +0xB4 of the control at 0x38 (as GraphicsWidget.callback):
                                          *      set after StartMotionDelay(&vtable38, n) */
    unsigned char padF4[0xC84 - 0xF4];
    unsigned char controlC84[4];         /* 0xC84 start of a control of unknown size, in both scenes:
                                          *       PlayMotionWithCallback, JumpObjectMotionToForwardEnd, JumpObjectMotionToEnd */
    unsigned char padC88[0x24C4 - 0xC88];
    unsigned char editorPanelOpen;       /* 0x24C4 1 while buttons[1] is hidden (ShowEditorPanelControls),
                                          *        0 when it is shown again (ShowGraphicsControlAndAnimate) */
    unsigned char pad24C5[3];
    void *heap24C8;                      /* 0x24C8 heap blocks freed by the destructor */
    void *heap24CC;
    int spriteParams[2];                 /* 0x24D0 passed to SetSpriteAnimParams for temporary sprites;
                                          *        [1] is also read as the sprite animation resource
                                          *        (HandleGraphicsToolOptionButton) */
    void *heap24D8;
    void *heap24DC;
    int topSpriteParams[2];              /* 0x24E0 the same of the top screen (GTGET) */
    void *heap24E8;
    void *heap24EC;
    int pictureSpriteParams[2];          /* 0x24F0 the same of the pictures of an object's frames (GTGE1) */
    void *fontFiles[3];                  /* 0x24F8 font files of fontSet (LoadGraphicsEditorResourceSet) */
    GraphicsFont fonts[3];               /* 0x2504 NNS_G2dFontInitAuto on fontFiles[i] */
    void *patternData;                   /* 0x251C heap block; from +4 the own 16x16 patterns, 0x80 bytes
                                          *        (4 bpp) each, 14 a page (RenderColorButtonIcons) */
    void *stampData;                     /* 0x2520 heap block; from +4 the own 64x64 stamps, 0x800 bytes
                                          *        (4 bpp) each (BuildRotatedStampImage) */
    GraphicsSurface images2524[2];       /* 0x2524 [0]: rows of 16 px icons for the 14 colour buttons;
                                          *        optionPage picks the row (RenderColorButtonIcons 021f20c4);
                                          *        column 15 (x 0xF0) is the button frame drawn over them.
                                          *        [1]: the stamp sheet's 16 px icons, 11 a row, one row a
                                          *        page (LoadStampSheetAndRenderIcons) */
    GraphicsSurface glyphSurface;        /* 0x2574 text tool glyph (InitCanvasTextCursor, DrawEditorGlyphWithSprite);
                                          *        BuildRotatedStampImage puts the stamp's 16x16 icon at (8, 8) */
    GraphicsSurface onionSkin;           /* 0x259C previous animation frame (RenderPreviousFrameOnionSkin) */
    GraphicsSurface promptImage;         /* 0x25C4 the frame picker's prompt (DrawPromptTextLayer,
                                          *        message 0xE001B) */
    GraphicsSurface objectBackdrop;      /* 0x25EC MBaseOCanvasBg.NCGR: the pattern behind the transparent
                                          *        pixels of an object, 16 pictures of 0x800 bytes that
                                          *        UpdateGraphicsEditorFrame shows in turn (backdropFrame) */
    GraphicsSurface stampSheet;          /* 0x2614 stamp sheet of the stamp category (SelectGraphicsStampCategory) */
    GraphicsSurface stampImage;          /* 0x263C the chosen stamp (BuildRotatedStampImage) */
    GraphicsSurface colorIcons[14];      /* 0x2664 icons of the colour buttons on the shown page, sent to
                                          *        their sprite tiles (RenderColorButtonIcons) */
    GraphicsSurface pageItemIcons[11];   /* 0x2894 icons of the page item buttons (stamps; LoadStampSheetAndRenderIcons) */
    GraphicsImageC tilemaps[14];         /* 0x2A4C tilemap resources: [0] CopyWholeTilemap, [5] and [6]
                                          *        window frames (DrawTiledWindow), [9] and [10] prompt
                                          *        windows (SetPromptLayout), [12] and [13] the
                                          *        tile cost panel (DrawObjectSizeChange_021eda54) */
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
    GraphicsButtonGroup textOptionGroup; /* 0x5124 options of the text tool (ShowGraphicsTextModeControls) */
    GraphicsButton textOptionButtons[5];
    GraphicsButtonGroup selectionOptionGroup; /* 0x5950 the two options of tool 8, the selection (shown by
                                          *        HideGraphicsEditorPanels); option 1 makes
                                          *        CommitGraphicsEditorLayer clear the selection rectangle */
    GraphicsButton selectionOptionButtons[2];
    GraphicsButtonGroup tool9OptionGroup; /* 0x5D20 options of tool 9 (OnGraphicsMode9OptionSelected): 0-2 brush
                                          *        sizes, 3 a looping step, 4 a flood fill; all draw with
                                          *        GetCanvasClearColor, so probably the eraser */
    GraphicsButton tool9OptionButtons[5];
    GraphicsButtonGroup colorGroup;      /* 0x654C selected = target_021a2b78, probably the colour */
    GraphicsButton colorButtons[14];
    GraphicsWidget colorMark;            /* 0x7A8C shown only while the drawing colour's page is shown
                                          *        (ApplyGraphicsListSelection); probably its mark */
    GraphicsButtonGroup pageItemGroup;   /* 0x7BFC the 11 stamps or glyphs of a page, shown for tools 6 and 7;
                                          *        selected = stampItem for the stamp tool */
    GraphicsButton pageItemButtons[11];
    GraphicsWidget pageItemMark;         /* 0x8CE0 the same for the chosen stamp or glyph */
    GraphicsWidgetList buttonList;       /* 0x8E50 */
    GraphicsWidget buttons[32];          /* 0x8F28 main controls; [25] is HandleGraphicsToolOptionButton's */
    GraphicsWidgetList frameList;        /* 0xBD28 animation frame panel */
    GraphicsWidget frameWidgets[18];     /* 0xBE00 see FRAME_* indexes */
    GraphicsWidgetList toolPanelList;    /* 0xD7E0 */
    GraphicsWidget toolPanel[9];         /* 0xD8B8 the tool panel, [0]-[5] shown with the main controls
                                          *        (ShowGraphicsEditorMainControls); [3] the tool icon and
                                          *        the text glyph's sprite; [7] shows subEditLarge */
    GraphicsWidgetList slidePanel;       /* 0xE5A8 slid to y -32 and back (SlideOutListE5A8) */
    GraphicsWidget slideWidgets[6];      /* 0xE680 */
    /* 0xEF20 The animation player of a whole object on the top screen, as
     * GraphicsObjectMenu.previewList; its timer (StepAnimationPlayer) starts
     * at -0x8000. UpdateGraphicsMenuObjects lays it out: the four cels side
     * by side, one in the middle while the animation plays, or one in its
     * place on the background. */
    GraphicsWidgetList playerList;
    GraphicsWidgetList playerFrames[4];  /* 0xEFF8 one per cel: the widgets below move with it */
    GraphicsWidget backdropSprites[4];   /* 0xF358 show objectBackdrop behind objectFrameSprites */
    GraphicsWidget objectFrameSprites[4]; /* 0xF918 their sprite tiles back the object canvas layers */
    GraphicsWidget frameBorders[4];      /* 0xFED8 probably a border, by object size; others on the
                                          *        background and for cels not used */
    GraphicsWidget frameNumbers[4];      /* 0x10498 at the top left of each cel; another picture for the cel
                                          *         being edited and for cels not used */
    GraphicsWidget playerNumbers[4];     /* 0x10A58 the row of cel numbers while the animation plays */
    GraphicsWidget playerWidgets[4];     /* 0x11018 PLAYER_* */
    GraphicsWidgetList subPanelList;     /* 0x115D8 the tool's sub-panel prompt (ShowGraphicsModePrompt) */
    GraphicsWidget subPanelWidgets[3];   /* 0x116B0 [2] shows the tool icon */
    GraphicsWidgetList textColorList;    /* 0x11B00 text colour prompt (OpenTextColorPrompt) */
    GraphicsWidget textColorWidgets[15]; /* 0x11BD8 14 colour buttons and TEXT_COLOR_CURSOR */
    GraphicsWidgetList fontList;         /* 0x13168 font set prompt (OpenFontSetPrompt) */
    GraphicsWidget fontWidgets[9];       /* 0x13240 font set buttons [0]-[5], FONT_CURSOR, FONT_HINT_ICON,
                                          *         FONT_HINT_TEXT */
    GraphicsWidgetList speedList;        /* 0x13F30 animation speed prompt (OpenAnimationSpeedPrompt) */
    GraphicsWidget speedWidgets[7];      /* 0x14008 one button per speed, SPEED_CURSOR, SPEED_ICON */
    GraphicsWidgetList pickerList;       /* 0x14A18 frame picker (pick an animation, then a frame) */
    GraphicsWidget pickerWidgets[37];    /* 0x14AF0 see PICKER_* indexes */
    GraphicsWidgetList pickerAnimationPanel; /* 0x18020 the frame picker's animation stage; slid out to
                                          *         (22, 192) when an animation is picked */
    GraphicsWidgetList lists180F8[4];
    GraphicsWidget widgets18458[4];
    GraphicsWidget framePreviewSprites[4]; /* 0x18A18 their sprite tiles get the frames of the picked
                                          *         animation (RenderGraphicsSelectionFrames) */
    GraphicsWidget widgets18FD8[4];
    GraphicsWidget widgets19598[4];
    GraphicsWidget widget19B58;
    GraphicsWidgetList pickerFramePanel; /* 0x19CC8 the frame stage, slid in from (-22, -192) */
    GraphicsWidgetList pickerFrameSlots[4]; /* 0x19DA0 the picker cursor moves onto [pickerFrame] */
    GraphicsWidget widgets1A100[4];
    GraphicsWidget pickerFrames[4];      /* 0x1A6C0 one per frame; hidden ones cannot be picked */
    GraphicsWidget widgets1AC80[4];
    GraphicsWidget widgets1B240[4];
    GraphicsWidget widget1B800;
    GraphicsCanvasControl canvasControl; /* 0x1B970 */
    /* 0x1BE28 The screen fade (SceneFade in wwdiy/menu_ui.h, 0xDC bytes;
     * as GraphicsObjectMenu.fadeControl): StartDisplayFade fades out before
     * the scene ends or the frame picker closes. */
    unsigned char fadeControl[0x24];
    unsigned char fadeMotion[0xB4 - 0x24]; /* 0x1BE4C */
    GraphicsCallback fadeCallback;       /* 0x1BEDC called when the fade ends */
    unsigned char pad1BEE4[4];
    GraphicsSound fadeSound;             /* 0x1BEE8 */
    int fadeEngines;                     /* 0x1BEF0 SceneFade.engines */
    int fadeMode;                        /* 0x1BEF4 SceneFade.mode; the buttons and the d-pad do nothing
                                          *         while it is not 0 (UpdateGraphicsEditorFrame) */
    unsigned char pad1BEF8[0x1BF04 - 0x1BEF8];
    GraphicsWidget widget1BF04;          /* 0x1BF04 */
    unsigned char textPanel[0x1C380 - 0x1C074]; /* 0x1C074 DestructEventProc; the size of
                                          *         GraphicsObjectMenu.promptSprite */
    GraphicsWidget toolCursors[5];       /* 0x1C380 [2] moved to the chosen tool (ApplyGraphicsEditorToolMode);
                                          *         [3] TOOL_HIGHLIGHT; [4] slid in by ExitGraphicsZoomedEditMode */
    /* 0x1CAB0 The animated canvas clear of StartCanvasSweepClear: [1]
     * moves up one line per frame (MoveCanvasSweepWidgets) and
     * ClearCanvasSweepRow fills the canvas row at its y with the
     * blank colour; [0] is the sprite shown there on the canvas. */
    GraphicsWidget sweepWidgets[2];
    int objectSize;                      /* 0x1CD90 0-3: (n + 1) * 16 px square */
    int toolStep;                        /* 0x1CD94 nonzero while a tool step runs; the ApplyCanvas*Step
                                          *         functions clear it when the step reports done */
    short previousTool;                  /* 0x1CD98 restored by CancelGraphicsSubTool */
    short savedTool;                     /* 0x1CD9A previousTool before the piece edit; restored on exit */
    unsigned char subEdit;               /* 0x1CD9C editing a piece on its own canvas: a 16x16 pattern of
                                          *         the colour buttons, or a 64x64 stamp (subEditLarge);
                                          *         ExitGraphicsZoomedEditMode leaves it */
    unsigned char subEditLarge;          /* 0x1CD9D the piece is a 64x64 stamp */
    signed char canvasChanged;           /* 0x1CD9E set by edits (flips, frame steps, selection buttons);
                                          *         probably "needs saving" */
    unsigned char undoAvailable;         /* 0x1CD9F 0 until the first change (UpdateUndoButton);
                                          *         the undo button (buttons[25], HandleGraphicsToolOptionButton)
                                          *         refuses while it is 0 */
    unsigned char canvasTouchEnabled;    /* 0x1CDA0 the canvas touch handlers do nothing while 0 */
    unsigned char effectRunning;         /* 0x1CDA1 set when a canvas effect starts (fills, the animated
                                          *         clears, ClearGraphicsSelection); FinishGraphicsToolStep_021f4ea4
                                          *         ends the effect, frees its buffers and clears it */
    unsigned char undoSaved;             /* 0x1CDA2 SaveCanvasUndoSnapshot runs once per action */
    unsigned char touchSeen;             /* 0x1CDA3 set by the first canvas touch; the drag edge
                                          *         scrolling (021e69cc) waits for it */
    unsigned char undoDone;              /* 0x1CDA4 toggled by the undo button, whose callback swaps the undo
                                          *         buffers (SwapCanvasUndoBuffer): 1 after an undo, so the
                                          *         next press redoes; a new change clears it */
    unsigned char brushPanelShown;       /* 0x1CDA5 */
    unsigned char brushPanelSetting;     /* 0x1CDA6 copied to brushPanelShown by RefreshGraphicsEditorState */
    unsigned char patternTiled;          /* 0x1CDA7 toggled by TogglePatternTilingButton; while set in a 16x16
                                          *         piece edit, ShowEditedImageOnSubScreen (021f311c) repeats
                                          *         the piece over the screen */
    unsigned char animationPlaying;      /* 0x1CDA8 toggled by ToggleAnimationPlayback, which refuses for a
                                          *         one-frame animation; probably plays the animation.
                                          *         The speed prompt opens only while it is set.
                                          *         SetUseLoadedGraphicsRecord also sets it, with
                                          *         animationPlayingCopy, to its argument */
    unsigned char backgroundShown;       /* 0x1CDA9 probably toggled by ToggleBackgroundLayerButton (021eb2c0);
                                          *         turned off when onionSkinShown is turned on */
    unsigned char onionSkinShown;        /* 0x1CDAA toggled by ToggleFrameOverlayButton, which refuses for a
                                          *         one-frame animation; probably shows onionSkin */
    unsigned char selectionLifted;       /* 0x1CDAB cleared when a selection rectangle starts (tool 8), by
                                          *         SwapGraphicsEditorBuffers and RestoreGraphicsSelectionLayers;
                                          *         set once by CommitCanvasRectFill. ApplyGraphicsSelection
                                          *         draws the selection only while it is set. Probably
                                          *         "the selection has left its place" */
    int selectionMadeFrame;              /* 0x1CDAC gGraphicsEditFrame when the selection was made
                                          *         (OnGraphicsCanvasTouchUp); selectionFrame is the one used */
    int unknown1CDB0;                    /* 0x1CDB0 cleared by the constructor */
    int subPanelToggle;                  /* 0x1CDB4 copied to the toggle of the tool's sub-panel; also written
                                          *         as the animation byte by CancelAnimationSpeed */
    int subPanelValue;                   /* 0x1CDB8 */
    int pickerAnimation;                 /* 0x1CDBC animation chosen in the frame picker, -1 for none */
    int pickerFrame;                     /* 0x1CDC0 frame chosen in the frame picker */
    unsigned char isMarioPaint;             /* 0x1CDC4 picks the sound CancelGraphicsSubTool starts */
    unsigned char pad1CDC5[3];
    unsigned int frameCounter;           /* 0x1CDC8 moves the dashed outlines and slows the edge scrolling */
    unsigned char patternsChanged;       /* 0x1CDCC patternData must be saved (SaveOwnPatternsAndStamps) */
    unsigned char stampsChanged;         /* 0x1CDCD the same for stampData */
    unsigned char zoomChanged;           /* 0x1CDCE set when the zoom changes; at a zoom limit the zoom
                                          *         buttons pass one more press on (it plays the refusal
                                          *         sound) and clear it (PressZoomInButton/Prev) */
    unsigned char flag1CDCF;             /* 0x1CDCF RefreshGraphicsEditorState animates buttons[1] when set */
    int backdropFrame;                   /* 0x1CDD0 picture of objectBackdrop being shown, -1 at first */
    /* 0x1CDD4 Per frame, the tile layers that show mainCanvas[frame] on the
     * main engine (BG3, VRAM target 0x17) and subCanvas[frame] on the sub
     * engine (BG3, 0x27; for objects the sprite tiles of objectFrameSprites[frame],
     * 0x28) (ResetGraphicsCanvasForAssetType). */
    GraphicsTileLayer mainLayers[GRAPHICS_CANVAS_FRAMES];
    GraphicsTileLayer subLayers[GRAPHICS_CANVAS_FRAMES]; /* 0x1CE04 the sub engine layers */
    GraphicsTileLayer backgroundLayer;   /* 0x1CE34 shows backgroundCanvas (LoadBackgroundBehindObject) */
    /* 0x1CE40 Two surfaces per frame: [frame][canvasBuffer] is the one being
     * drawn on, the other keeps the state before the last action (undo). */
    GraphicsCanvas canvas[GRAPHICS_CANVAS_FRAMES][2];
    GraphicsCanvas mainCanvas[GRAPHICS_CANVAS_FRAMES]; /* 0x1D240 copies of canvas[frame][canvasBuffer] */
    GraphicsCanvas subCanvas[GRAPHICS_CANVAS_FRAMES];  /* 0x1D440 (SetupGraphicsCanvasView, frame steps) */
    GraphicsCanvas backgroundCanvas;     /* 0x1D640 the microgame background, shown behind an object
                                          *         (LoadBackgroundBehindObject) */
    GraphicsCanvas framesWithoutSelection[GRAPHICS_CANVAS_FRAMES]; /* 0x1D6C0 copied back into canvas[frame]
                                          *         by CommitGraphicsEditorLayer during step 5, by
                                          *         RestoreGraphicsSelectionLayers and ClearGraphicsSelection;
                                          *         probably the frames without the lifted selection */
    GraphicsCanvas backgroundUnderObject; /* 0x1D8C0 the 64x64 part of the background under the edited
                                          *         object, as high nibbles (CopyBackgroundUnderObject) */
    /* 0x1D940 Pictures taken from the record file in loadedRecord: its
     * background (LoadRecordBackground), the frames of one of its
     * animations (LoadRecordAnimationFrames), one 16x16 frame at 8 bpp
     * (LoadRecordFrame) or the part region of either
     * (LoadRecordBackgroundPart, LoadRecordFramePart).
     * SetUseLoadedGraphicsRecord shows them on the sub engine. */
    GraphicsCanvas loadedFrames[GRAPHICS_CANVAS_FRAMES];
    GraphicsCanvas frameBackups[GRAPHICS_CANVAS_FRAMES]; /* 0x1DB40 SaveFrameBuffersToBackup */
    int canvasBuffer;                    /* 0x1DD40 0 or 1, see canvas */
    int viewX;                           /* 0x1DD44 canvas centre on screen, from (128, 96) */
    int viewY;                           /* 0x1DD48 */
    int targetScrollX;                   /* 0x1DD4C probably the scroll position the view moves to: */
    int targetScrollY;                   /* 0x1DD50 the canvas scroll handlers clamp it; centre on reset */
    int canvasWidth;                     /* 0x1DD54 surface size in pixels */
    int canvasHeight;                    /* 0x1DD58 */
    int imageWidth;                      /* 0x1DD5C drawable part, centred in the surface */
    int imageHeight;                     /* 0x1DD60 */
    int scrollX;                         /* 0x1DD64 canvas pixel at the centre of the view */
    int scrollY;                         /* 0x1DD68 */
    int savedTargetScrollX;              /* 0x1DD6C targetScrollX/Y before the piece edit */
    int savedTargetScrollY;              /* 0x1DD70 */
    int scrollDirX;                      /* 0x1DD74 -1, 0, 1 while a canvas scroll button is held */
    int scrollDirY;                      /* 0x1DD78 */
    int edgeScrollX;                     /* 0x1DD7C -1, 0, 1: set by 021e69cc when a drag passes the */
    int edgeScrollY;                     /* 0x1DD80 edge of the shown area */
    int zoom;                            /* 0x1DD84 screen pixels per canvas pixel: 1, 2, 4, 8 or 16 */
    int savedZoom;                       /* 0x1DD88 zoom before the piece edit */
    int fitZoom;                         /* 0x1DD8C probably the zoom that fits the image: 8 for 16 px,
                                          *         4 for 32, 2 for 48 and 64, 1 for 192x128 */
    int zoomMax;                         /* 0x1DD90 ZoomInGraphicsCanvas refuses at or above it */
    int zoomMin;                         /* 0x1DD94 ZoomOutGraphicsCanvas refuses at or below it */
    int zoomScale;                       /* 0x1DD98 shown scale, 4.12 fixed point; probably moves towards
                                          *         zoom << 12 by zoomStep */
    int zoomStep;                        /* 0x1DD9C (new zoom - old zoom) << 12 / 8, set by the zoom
                                          *         functions; probably 8 frames per zoom change */
    /* 0x1DDA0 Two corners of the rectangle being dragged (shapes, the
     * selection, ClearGraphicsSelection). Stamps, text and tool 3 set
     * rectX1/rectY1 to the touch point. */
    int rectX0;
    int rectY0;
    int rectX1;                          /* 0x1DDA8 */
    int rectY1;
    int selectionFrame;                  /* 0x1DDB0 frame of selectionRect (CommitGraphicsEditorLayer) */
    int selectionRect[4];                /* 0x1DDB4 passed to FillCanvasRectangle as its four coordinates */
    int grabX;                           /* 0x1DDC4 touch point that grabbed the selection (step 6) */
    int grabY;                           /* 0x1DDC8 */
    int selectionMoveX;                  /* 0x1DDCC probably how far the lifted selection was moved: */
    int selectionMoveY;                  /* 0x1DDD0 ApplyGraphicsSelection puts it down at the rectangle
                                          *         corner plus this */
    unsigned char pad1DDD4[0x1DDDC - 0x1DDD4];
    int viewMaxWidth;                    /* 0x1DDDC 0xC0 or 0x80 */
    int viewMaxHeight;                   /* 0x1DDE0 */
    int arrowDirX;                       /* 0x1DDE4 -1, 0, 1 while a scroll arrow is held */
    int arrowDirY;                       /* 0x1DDE8 */
    signed char glyphReady;              /* 0x1DDEC set by InitCanvasTextCursor */
    unsigned char pad1DDED[3];
    int glyphVramTarget;                 /* 0x1DDF0 GRAPHICS_SPRITE_VRAM */
    int optionPage;                      /* 0x1DDF4 option list page for tools other than 6 and 7 */
    int savedOptionPage;                 /* 0x1DDF8 optionPage before the piece edit */
    /* Toggle and value of the sub-panel of each tool page. The tool icon
     * (toolPanel[3]) shows animation value * 4 + 0x47, plus 1 when the
     * toggle is set (UpdateOptionToolIcon/1DE18/1DE2C). */
    unsigned char optionToggle;          /* 0x1DDFC tools other than 6 and 7 */
    unsigned char pad1DDFD[3];
    int optionValue;                     /* 0x1DE00 */
    int subEditItem;                     /* 0x1DE04 the piece edited: page * 14 + colour for a pattern,
                                          *         page * 11 + stamp for a stamp (GetOwnPiecePixels) */
    short stampItem;                     /* 0x1DE08 chosen stamp on its page: pageItemGroup.selected */
    unsigned char pad1DE0A[2];
    int stampItemPage;                   /* 0x1DE0C page of the chosen stamp; BuildRotatedStampImage loads
                                          *         stamp stampItemPage * 11 + stampItem */
    int stampPage;                       /* 0x1DE10 GRAPHICS_TOOL_STAMP page */
    int savedStampPage;                  /* 0x1DE14 stampPage before the piece edit */
    unsigned char stampFlip;             /* 0x1DE18 stamp tool toggle: horizontal flip (BuildRotatedStampImage) */
    unsigned char pad1DE19[3];
    int stampRotation;                   /* 0x1DE1C stamp tool value: rotation 0-3 (BuildRotatedStampImage) */
    short textItem;                      /* 0x1DE20 chosen glyph on its page: pageItemGroup.selected */
    unsigned char pad1DE22[2];
    int textItemPage;                    /* 0x1DE24 page of the chosen glyph (textPage when chosen) */
    int textPage;                        /* 0x1DE28 GRAPHICS_TOOL_TEXT page (RenderTextStampGlyphs) */
    unsigned char textToggle;            /* 0x1DE2C text tool toggle */
    unsigned char pad1DE2D[3];
    int textValue;                       /* 0x1DE30 text tool value */
    int fontSet;                         /* 0x1DE34 font set: LoadGraphicsEditorResourceSet loads
                                          *         target_0220313c[fontSet][0..2]; the option buttons of
                                          *         fontWidgets set it (ConfigureSelectionPrompt 021ea6e4) */
    int textSize;                        /* 0x1DE38 size of the text tool's letters: 0-2 for 16, 24 and
                                          *         32 pixels, each with its font in fonts[]; cycled by
                                          *         CycleGraphicsSubModeButton */
    unsigned char textColor;             /* 0x1DE3C text colour 1-14: the text image builder 021f0d50 writes it
                                          *         as the glyph pixels; 1 + id of the button chosen in
                                          *         textColorWidgets (SelectGraphicsTextColor); copied
                                          *         to subPanelToggle by ConfigureSelectionPrompt (021ea54c) */
    unsigned char pad1DE3D[0x1DE40 - 0x1DE3D];
    const char *hintText;                /* 0x1DE40 rest of the hint message (0xE0008 + random 0-9) still to be
                                          *         drawn (DrawGraphicsEditorHintText) */
    int hintTextX;                       /* 0x1DE44 x of the next hint character */
    const unsigned char *brushMask;      /* 0x1DE48 probably the brush shape: one of the 0x100-byte tables
                                          *         021ffa28/b28/c28 (sizes 0-2), 021ffd28 for steps 3 and 0x13 */
    unsigned char *selectionData;        /* 0x1DE4C selectionPixels while a stamp is held (BuildRotatedStampImage);
                                          *         0 for a text glyph (InitCanvasTextCursor) */
    unsigned short selectionWidth;       /* 0x1DE50 size of the image in selectionPixels */
    unsigned short selectionHeight;      /* 0x1DE52 */
    unsigned char selectionPixels[GRAPHICS_SELECTION_BYTES]; /* 0x1DE54 FlipSelectionBufferHorizontally */
    unsigned char animationPlayingCopy;  /* 0x23E54 written with animationPlaying by SetUseLoadedGraphicsRecord,
                                          *         which tests it: set while the loaded record is the
                                          *         current game */
    /* 0x23E55 Shows loadedFrames[0] as a guide under the drawing: while it
     * is set outside a piece edit, UpdateGraphicsEditorFrame puts that
     * picture into the high nibbles of the shown image, where it otherwise
     * puts the onion skin or the background under the object. Toggled by
     * ToggleGuideButton; 1 after InitScene. The scene script
     * command ScriptCmdShowGuide (main 0204b69c) sets it and subEditGuideShown. */
    unsigned char guideShown;
    unsigned char subEditGuideShown;     /* 0x23E56 the same for piece edits */
    unsigned char pad23E57;
    unsigned char *loadedRecord;         /* 0x23E58 a 64 KB microgame record read from a file (LoadFile,
                                          *         ValidateLoadedCreation) by the loaders of loadedFrames;
                                          *         SetUseLoadedGraphicsRecord makes it the current game */
    void *vtable23E5C;                   /* 0x23E5C */
} GraphicsEditor;
GRAPHICS_EDITOR_FIELD(GraphicsEditor, sceneManager, 0x10);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, controlFlags, 0x58);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, updateCallback, 0x94);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, animationEndCallback, 0xEC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, controlC84, 0xC84);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, editorPanelOpen, 0x24C4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, heap24C8, 0x24C8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, spriteParams, 0x24D0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, heap24E8, 0x24E8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fontFiles, 0x24F8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fonts, 0x2504);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, patternData, 0x251C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, glyphSurface, 0x2574);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, colorIcons, 0x2664);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pageItemIcons, 0x2894);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, tilemaps, 0x2A4C);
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
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionOptionGroup, 0x5950);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, tool9OptionGroup, 0x5D20);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, colorGroup, 0x654C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, colorMark, 0x7A8C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pageItemGroup, 0x7BFC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pageItemMark, 0x8CE0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, buttons, 0x8F28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, frameList, 0xBD28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, frameWidgets, 0xBE00);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, toolPanel, 0xD8B8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, slidePanel, 0xE5A8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, playerList, 0xEF20);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backdropSprites, 0xF358);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, playerWidgets, 0x11018);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subPanelList, 0x115D8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subPanelWidgets, 0x116B0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textColorWidgets, 0x11BD8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fontWidgets, 0x13240);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, speedWidgets, 0x14008);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textColorList, 0x11B00);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fontList, 0x13168);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, speedList, 0x13F30);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerList, 0x14A18);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerWidgets, 0x14AF0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerAnimationPanel, 0x18020);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgets18458, 0x18458);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, framePreviewSprites, 0x18A18);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerFrameSlots, 0x19DA0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget19B58, 0x19B58);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerFramePanel, 0x19CC8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widgets1A100, 0x1A100);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerFrames, 0x1A6C0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget1B800, 0x1B800);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasControl, 0x1B970);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fadeControl, 0x1BE28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fadeMotion, 0x1BE4C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fadeSound, 0x1BEE8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fadeMode, 0x1BEF4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, frameCounter, 0x1CDC8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backdropFrame, 0x1CDD0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, widget1BF04, 0x1BF04);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textPanel, 0x1C074);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fadeCallback, 0x1BEDC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, toolCursors, 0x1C380);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, sweepWidgets, 0x1CAB0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, objectSize, 0x1CD90);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, previousTool, 0x1CD98);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, savedTool, 0x1CD9A);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subEdit, 0x1CD9C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasChanged, 0x1CD9E);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, undoAvailable, 0x1CD9F);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasTouchEnabled, 0x1CDA0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, undoDone, 0x1CDA4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, undoSaved, 0x1CDA2);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, touchSeen, 0x1CDA3);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionLifted, 0x1CDAB);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, patternTiled, 0x1CDA7);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, animationPlaying, 0x1CDA8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, brushPanelShown, 0x1CDA5);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backgroundShown, 0x1CDA9);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, onionSkinShown, 0x1CDAA);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subPanelToggle, 0x1CDB4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, pickerAnimation, 0x1CDBC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, isMarioPaint, 0x1CDC4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, flag1CDCF, 0x1CDCF);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoomChanged, 0x1CDCE);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, patternsChanged, 0x1CDCC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, mainLayers, 0x1CDD4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subLayers, 0x1CE04);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvas, 0x1CE40);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, mainCanvas, 0x1D240);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subCanvas, 0x1D440);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backgroundLayer, 0x1CE34);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backgroundCanvas, 0x1D640);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, backgroundUnderObject, 0x1D8C0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, frameBackups, 0x1DB40);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasBuffer, 0x1DD40);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, targetScrollX, 0x1DD4C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, canvasWidth, 0x1DD54);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, scrollX, 0x1DD64);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, savedTargetScrollX, 0x1DD6C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, scrollDirX, 0x1DD74);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, edgeScrollX, 0x1DD7C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoom, 0x1DD84);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, savedZoom, 0x1DD88);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fitZoom, 0x1DD8C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoomMax, 0x1DD90);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoomMin, 0x1DD94);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoomScale, 0x1DD98);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, zoomStep, 0x1DD9C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, rectX0, 0x1DDA0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, rectY1, 0x1DDAC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionFrame, 0x1DDB0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, grabX, 0x1DDC4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionMoveX, 0x1DDCC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionMoveY, 0x1DDD0);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionRect, 0x1DDB4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, viewMaxWidth, 0x1DDDC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, arrowDirX, 0x1DDE4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, glyphReady, 0x1DDEC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, optionPage, 0x1DDF4);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, savedOptionPage, 0x1DDF8);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, optionToggle, 0x1DDFC);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subEditItem, 0x1DE04);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, optionValue, 0x1DE00);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampItem, 0x1DE08);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampItemPage, 0x1DE0C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampPage, 0x1DE10);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, savedStampPage, 0x1DE14);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampFlip, 0x1DE18);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, stampRotation, 0x1DE1C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textItem, 0x1DE20);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textItemPage, 0x1DE24);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textPage, 0x1DE28);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textToggle, 0x1DE2C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textValue, 0x1DE30);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, fontSet, 0x1DE34);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textSize, 0x1DE38);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, textColor, 0x1DE3C);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, hintText, 0x1DE40);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, hintTextX, 0x1DE44);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, brushMask, 0x1DE48);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionWidth, 0x1DE50);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, selectionPixels, 0x1DE54);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, animationPlayingCopy, 0x23E54);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, guideShown, 0x23E55);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, subEditGuideShown, 0x23E56);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, loadedRecord, 0x23E58);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, loadedFrames, 0x1D940);
GRAPHICS_EDITOR_FIELD(GraphicsEditor, vtable23E5C, 0x23E5C);

/* ---- Object screen --------------------------------------------------- */

/* The 0xB64C-byte text input editor of the name screens
 * (ConstructKeyboard, DestructKeyboard): SetKeyboardText
 * starts it on a name, GetKeyboardResult copies the edited text
 * out. Like a widget it starts with a control whose animation end
 * callback is at 0xB4. */
typedef struct GraphicsTextEditor {
    unsigned char head[0xC];
    int timer;                         /* 0x0C as GraphicsWidget.timer; OpenNewAnimationNameEditor clears it */
    unsigned char pad10[0x5C - 0x10];
    GraphicsCallback updateCallback;   /* 0x5C as GraphicsWidget.updateCallback; CommitNewAnimationName and
                                        *      CancelNewAnimationName clear it before closing the editor */
    unsigned char pad64[0xB4 - 0x64];
    GraphicsCallback callback;         /* 0xB4 called when its animation ends (RestartControlAnimation) */
    unsigned char padBC[0xAC30 - 0xBC];
    /* 0xAC30 two buttons of the editor. The name commit functions turn off
     * [1] (CommitAnimationName, CommitObjectName); CancelAnimationName,
     * the cancel callback of the animation name, turns off [0]. */
    GraphicsWidget buttons[2];
    unsigned char padAF10[0xB62A - 0xAF10];
    short buttonIcon;                  /* 0xB62A SetScrollValueBottom_021fb984 stores it and shows it as
                                        *       the animation of buttons[1]; 2 or 4 from ov017 */
    unsigned char padB62C[0xB630 - 0xB62C];
    GraphicsCallback confirmCallback;  /* 0xB630 probably run when the name is confirmed: the commit
                                        *       functions (CommitAnimationName, CommitObjectName) */
    GraphicsCallback cancelCallback;   /* 0xB638 probably run on cancel: CancelAnimationName,
                                        *       CancelObjectName */
    unsigned char padB640[0xB64C - 0xB640];
} GraphicsTextEditor;
GRAPHICS_EDITOR_FIELD(GraphicsTextEditor, timer, 0x0C);
GRAPHICS_EDITOR_FIELD(GraphicsTextEditor, updateCallback, 0x5C);
GRAPHICS_EDITOR_FIELD(GraphicsTextEditor, callback, 0xB4);
GRAPHICS_EDITOR_FIELD(GraphicsTextEditor, buttons, 0xAC30);
GRAPHICS_EDITOR_FIELD(GraphicsTextEditor, buttonIcon, 0xB62A);
GRAPHICS_EDITOR_FIELD(GraphicsTextEditor, confirmCallback, 0xB630);
GRAPHICS_EDITOR_FIELD(GraphicsTextEditor, cancelCallback, 0xB638);
GRAPHICS_EDITOR_SIZE(GraphicsTextEditor, 0xB64C);

/* Indexes into GraphicsObjectMenu.menuButtons. The press handlers of [0]-[6]
 * come from the button table 02205da4: PressObjectMenuExitButton,
 * PressEditAnimationButton, BeginObjectFrameCreation,
 * PressCopyAnimationButton, PressDeleteAnimationButton,
 * PressRenameAnimationButton and PressCopyFromObjectButton.
 * UpdateObjectMenuButtons turns them on and off: [1], [3]-[5] only
 * for an animation with frames, [2] only for an empty one. */
#define MENU_BUTTON_EXIT 0             /* leaves the object screen (LeaveGraphicsObjectMenu) */
#define MENU_BUTTON_EDIT 1             /* paints the chosen animation */
#define MENU_BUTTON_CREATE 2           /* creates the chosen (empty) animation */
#define MENU_BUTTON_COPY 3             /* copies the animation inside the object */
#define MENU_BUTTON_DELETE 4           /* deletes the animation */
#define MENU_BUTTON_RENAME 5           /* renames the animation */
#define MENU_BUTTON_COPY_FROM_OBJECT 6 /* copies an animation of another object into this one */
/* The press handlers of [7]-[9] change with the screen: the animation source
 * selector, the frame copy grid, the copy confirmation and the resize
 * screen give [7] the step forward, [8] the way out (back to the object
 * screen) and [9] the step back. */
#define MENU_BUTTON_OK 7
#define MENU_BUTTON_CANCEL 8
#define MENU_BUTTON_BACK 9

/* Indexes into GraphicsObjectMenu.animationWidgets. */
#define ANIMATION_FRAME_TILES 0     /* [0]-[15]: animation * 4 + i; palette 1 marks the copy source
                                     * (SelectAnimationCopyDestination) */
#define ANIMATION_BUTTONS 20        /* [20]-[23]: one per animation, id 0x14 + animation */
#define ANIMATION_ICONS 24          /* [24]-[27]: 0xA5 + animation for an animation with frames, object
                                     * size + 0x64 for a new one, + 0x56 for a locked one
                                     * (PopulateObjectAnimationSelector) */
#define ANIMATION_NAMES 28          /* [28]-[31]: the animation names */
#define ANIMATION_MARK 32           /* on the chosen animation; stays on the copy source while
                                     * the destination is chosen (SelectObjectAnimation) */
#define ANIMATION_CURSOR 33         /* on the chosen animation or copy destination */

/* Index into GraphicsObjectMenu.objectWidgets: [0]-[14] are the object
 * buttons (id = object), [15] the cursor moved onto the pressed one. */
#define OBJECT_CURSOR 15

/* Indexes into GraphicsObjectMenu.resizeWidgets (OpenFrameResizeScreen). */
#define RESIZE_FRAME 1              /* the chosen frame; moves with the cursor when the destination
                                     * object is the larger one */
#define RESIZE_CURSOR 2             /* dragged with the stylus (DragFrameResizeCursor) or moved with
                                     * the buttons (MoveFrameResizeCursorWithButtons); its origin is
                                     * the offset the copy uses (CopyAnimationBetweenObjects) */

/* Indexes into GraphicsObjectMenu.sizePickerWidgets (OpenObjectSizePicker):
 * [0]-[3] the four object sizes (id = size, SelectObjectSize). */
#define SIZE_PICKER_CURSOR 4        /* moved onto the chosen size */
#define SIZE_PICKER_OK 5            /* PressObjectSizeOk; animation 2 while the size does not fit */
#define SIZE_PICKER_BACK 6          /* back to the object name (PressObjectSizeBack) */

/* GraphicsObjectMenu.slideWidgets[2] shows the chosen object's name
 * (ShowObjectNameLabel, which shows [1] and [2] only for a used
 * object); framePanelWidgets[1] the chosen animation's name
 * (DrawAnimationNameLabel); sourceNameWidgets[1] the name of the object
 * to copy from (ShowSourceObjectNameLabel). */
#define OBJECT_NAME_LABEL 2
#define ANIMATION_NAME_LABEL 1
#define SOURCE_NAME_LABEL 1

/* Indexes into GraphicsObjectMenu.costWidgets (UpdateAnimationCostDisplay). */
#define COST_FRAME_COUNT 0          /* animation = frame count - 1 (4 for none or a copy) */
#define COST_DIGITS 1               /* [1] ones, [2] tens, [3] hundreds of the tile count */

typedef struct GraphicsObjectMenu {
    void *vtable;                        /* 0x0 */
    unsigned char pad4[0x10 - 4];
    void *sceneManager;                  /* 0x10 passed to RequestSceneMode and SetSceneDirtyFlag */
    unsigned char pad14[0x38 - 0x14];
    void *vtable38;                      /* 0x38 the scene's own control */
    unsigned char pad3C[0x44 - 0x3C];
    int controlTimer;                    /* 0x44 +0x0C of the control at 0x38 (as GraphicsWidget.timer),
                                          *      4.12 fixed point; the cost animations count frames with it
                                          *      (AnimateFrameCreationCost, CompleteObjectAnimationCopy) */
    unsigned char pad48[0x58 - 0x48];
    unsigned char controlFlags;          /* 0x58 GRAPHICS_SCENE_BUSY, as in GraphicsEditor */
    unsigned char pad59[0x94 - 0x59];
    GraphicsCallback updateCallback;     /* 0x94 as in GraphicsEditor: called every frame while set */
    unsigned char pad9C[0xEC - 0x9C];
    GraphicsCallback animationEndCallback; /* 0xEC as in GraphicsEditor: set after
                                          *      StartMotionDelay(&vtable38, 8) */
    unsigned char padF4[0xC84 - 0xF4];
    unsigned char controlC84[4];         /* 0xC84 as in GraphicsEditor */
    unsigned char padC88[0xCB0 - 0xC88];
    unsigned char controlC84Flags;       /* 0xCB0 +0x2C of controlC84: bit 0 is its active bit (as
                                          *       GraphicsWidget.active), cleared by StartAnimationSourceSelector */
    unsigned char padCB1[0x22E4 - 0xCB1];
    unsigned char helpText[4];           /* 0x22E4 start of the help text control: SetModeIfChanged
                                          *        sets its message (0x110000-0x110004 by screen) */
    unsigned char pad22E8[0x24C5 - 0x22E8];
    signed char overlayShown;            /* 0x24C5 set when modeIcon slides in (ShowEditorOverlayControl) */
    unsigned char pad24C6[2];
    void *heap24C8;                      /* 0x24C8 heap blocks freed by the destructor */
    void *heap24CC;
    int spriteParams[2];                 /* 0x24D0 */
    GraphicsSurface promptImage;         /* 0x24D8 the prompt text is drawn into it (DrawPromptText) */
    GraphicsSurface animationPreviews[4]; /* 0x2500 one per animation: DrawObjectFrameTilePreview draws
                                          *        the shown frame into it (UpdateAnimationFrameHighlight,
                                          *        RefreshObjectAnimationPreviews); RenderResizedAnimationFrames
                                          *        puts frame i of the copy preview into [i] */
    /* 0x25A0 [0] holds 16 frames of 1 KB; UpdateGraphicsObjectMenu copies
     * one of them into widgetBB18's sprite tiles every frame. [1] is the
     * microgame background, 192x128 (the setup 021f76dc fills it from
     * GetGameBackground), shown by backgroundLayer. */
    GraphicsSurface images25A0[2];
    GraphicsImageC tilemaps[6];          /* 0x25F0 tilemap resources; [1] and [2] are the prompt windows
                                          *        (SetLargePromptLayoutMessage, SizePromptToText) */
    GraphicsSound soundEffects;          /* 0x2668 PlaySoundEffect */
    GraphicsSound dragSound;             /* 0x2670 sound 47 while the resize cursor moves (PlaySoundOnce);
                                          *        bytes[4] is nonzero while it plays */
    GraphicsWidgetList menuList;         /* 0x2678 */
    GraphicsWidget menuButtons[10];      /* 0x2750 see MENU_BUTTON_* */
    GraphicsWidgetList animationList;    /* 0x35B0 the four animations of the shown object */
    GraphicsWidget animationWidgets[34]; /* 0x3688 see ANIMATION_* */
    GraphicsWidgetList objectList;       /* 0x6768 the objects to copy an animation from */
    GraphicsWidget objectWidgets[16];    /* 0x6840 OBJECT_CURSOR */
    GraphicsWidgetList sizePickerList;   /* 0x7F40 the object size picker (OpenObjectSizePicker) */
    GraphicsWidget sizePickerWidgets[7]; /* 0x8018 see SIZE_PICKER_* */
    GraphicsWidgetList resizePanel;      /* 0x8A28 the frame resize screen (OpenFrameResizeScreen);
                                          *        UpdateGraphicsObjectMenu tests its visible bit */
    GraphicsWidget resizeWidgets[3];     /* 0x8B00 see RESIZE_* */
    GraphicsWidgetList slidePanel;       /* 0x8F50 slid to y -32 and back (SlideOutList8F50) */
    GraphicsWidget slideWidgets[6];
    GraphicsWidgetList modeIconList;     /* 0x98C8 */
    GraphicsWidget modeIcon;             /* 0x99A0 icon 0x9E for an object created on entry, 0x9F for one
                                          *        that existed (the setup 021f76dc); slid in by
                                          *        ShowEditorOverlayControl (overlayShown) */
    GraphicsWidgetList sourceNameList;   /* 0x9B10 name of the object to copy from (SetFrameEditorAnimation
                                          *        slides it in) */
    GraphicsWidget sourceNameWidgets[2]; /* 0x9BE8 SOURCE_NAME_LABEL */
    GraphicsWidgetList framePanel;       /* 0x9EC8 SetFrameEditorPanelCallback */
    GraphicsWidget framePanelWidgets[2]; /* 0x9FA0 ANIMATION_NAME_LABEL */
    GraphicsWidgetList costList;         /* 0xA280 frame count and tile count of the chosen animation;
                                          *        ShowAnimationCost is its animation callback */
    GraphicsWidget costWidgets[4];       /* 0xA358 see COST_* */
    GraphicsWidgetList digitList;        /* 0xA918 the tile counter; slid to x 0, 8 or 72 by screen */
    GraphicsWidget digits[4];            /* 0xA9F0 [1] ones, [2] tens, [3] hundreds */
    /* 0xAFB0 The animation player: its timer is the play clock, set to
     * -0x8000 by SetUpAnimationPlayer; UpdateAnimationPlayer
     * wraps it and shows the frame it reaches. */
    GraphicsWidgetList previewList;
    GraphicsWidgetList previewFrames[4]; /* 0xB088 one per frame: only the shown frame is visible */
    GraphicsWidget previewFrameSprites[4]; /* 0xB3E8 their sprite tiles get the frames
                                          *        (RenderResizedAnimationFrames) */
    GraphicsWidget previewSizeIcon;      /* 0xB9A8 animation 0x4E + object size (SetUpAnimationPlayer) */
    GraphicsWidget widgetBB18;           /* 0xBB18 shows images25A0[0] frame by frame (UpdateGraphicsObjectMenu) */
    GraphicsWidget previewFrameNumbers[4]; /* 0xBC88 icon 0x82 + i without a frame, 0x7A + i for a frame,
                                          *        0x7E + i for the shown one */
    GraphicsWidget previewSpeedIcon;     /* 0xC248 animation target_022010ac[speed] */
    GraphicsWidgetList listC3B8;
    GraphicsWidgetList listsC490[4];
    GraphicsWidget widgetsC7F0[4];
    GraphicsWidget widgetsCDB0[4];
    GraphicsWidget animationPreviewSprites[4]; /* 0xD370 frame 0 of each animation
                                          *        (RefreshObjectAnimationPreviews) */
    GraphicsWidget frameMarks[4][4];     /* 0xD930 [animation][frame]: icon 0x86 + i for a frame, 0x8E + i
                                          *        for none, 0x8A + frame for the one shown
                                          *        (UpdateAnimationFrameHighlight) */
    GraphicsWidgetList sizeIconList;     /* 0xF030 in front of sizeIcon; shown with the size picker */
    GraphicsWidget sizeIcon;             /* 0xF108 animation = objectSize */
    GraphicsWidget widgetF278;
    unsigned char textWidget[0xF7D8 - 0xF3E8]; /* 0xF3E8 ConstructSceneTextWidget */
    /* 0xF7D8 a 0xDC-byte list control (ConstructDisplayFade), probably the
     * screen fade (as PlayFade in wwdiy/microgame_play.h): the menu starts
     * StartDisplayFade(fadeControl, 2, 16, 1, 1) before it leaves a
     * screen and sets fadeCallback to the next step; mode 1 when the
     * screen settings' busy word is set (OpenObjectFrameEditor). */
    unsigned char fadeControl[0xB4];
    GraphicsCallback fadeCallback;       /* 0xF88C called when fadeControl's animation ends */
    unsigned char padF894[0xF898 - 0xF894];
    GraphicsSound fadeSound;             /* 0xF898 sound handle of fadeControl (DestructGraphicsEditorPanel_021f6b84) */
    unsigned char padF8A0[0xF8B4 - 0xF8A0];
    unsigned char promptSprite[0xFBC0 - 0xF8B4]; /* 0xF8B4 InitPromptSprite */
    unsigned char objectSize;            /* 0xFBC0 0-3, GetObjectSize(game, object); 0 for a new object;
                                          *        CommitObjectName clears it */
    unsigned char padFBC1[3];
    int copySourceAnimation;             /* 0xFBC4 animation being copied inside the object while its
                                          *        destination is chosen (SelectAnimationCopyDestination
                                          *        stores `animation`), -1 otherwise */
    unsigned char previewAnimates;       /* 0xFBC8 the animation player runs only while set
                                          *        (UpdateAnimationPlayer): SetUpAnimationPlayer
                                          *        sets it to frames >= 2; 1 after construction */
    unsigned char padFBC9[3];
    int frameCost;                       /* 0xFBCC 16x16 cells per frame, (objectSize + 1) squared; the copy
                                          *        screens store the copied animation's cost in it */
    int animation;                       /* 0xFBD0 chosen animation 0-3, -1 for none; 0 after construction */
    int selectorObject;                  /* 0xFBD4 object shown in the animation selector: set from
                                          *        target_021a2c64 when the selector opens; 0 after construction */
    GraphicsTextEditor nameEditor;       /* 0xFBD8 the name screens: object name (CommitObjectName) and
                                          *        animation name (CommitAnimationName) */
    GraphicsTileLayer backgroundLayer;   /* 0x1B224 InitWidgetArray; shows images25A0[1], the microgame
                                          *         background, on sub engine BG3 (the object screen's
                                          *         setup 021f76dc); OpenObjectSizePicker redraws it, framed,
                                          *         while game byte 0x3101 is 0 */
    void *vtable1B230;                   /* 0x1B230 a resource handle (ConstructResourceHandle) with its
                                          *         own vtable */
} GraphicsObjectMenu;
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sceneManager, 0x10);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, controlTimer, 0x44);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, controlFlags, 0x58);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, updateCallback, 0x94);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, animationEndCallback, 0xEC);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, controlC84, 0xC84);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, controlC84Flags, 0xCB0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, helpText, 0x22E4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, overlayShown, 0x24C5);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, spriteParams, 0x24D0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, animationPreviews, 0x2500);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, images25A0, 0x25A0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, tilemaps, 0x25F0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, soundEffects, 0x2668);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, dragSound, 0x2670);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, menuList, 0x2678);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, menuButtons, 0x2750);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, menuButtons[8], 0x32D0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, animationList, 0x35B0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, animationWidgets[ANIMATION_MARK], 0x6488);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, objectList, 0x6768);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, objectWidgets[OBJECT_CURSOR], 0x7DD0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sizePickerList, 0x7F40);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sizePickerWidgets, 0x8018);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, resizePanel, 0x8A28);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, resizeWidgets[RESIZE_CURSOR], 0x8DE0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, slidePanel, 0x8F50);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, modeIconList, 0x98C8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sourceNameList, 0x9B10);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sourceNameWidgets, 0x9BE8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, framePanel, 0x9EC8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, framePanelWidgets, 0x9FA0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, costList, 0xA280);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, costWidgets, 0xA358);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, digitList, 0xA918);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, digits[1].image, 0xAC28);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, previewList, 0xAFB0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, previewFrames, 0xB088);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, previewFrameSprites, 0xB3E8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, previewSizeIcon, 0xB9A8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetBB18, 0xBB18);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, previewFrameNumbers, 0xBC88);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, previewSpeedIcon, 0xC248);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, listC3B8, 0xC3B8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetsC7F0, 0xC7F0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, animationPreviewSprites, 0xD370);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, frameMarks, 0xD930);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sizeIconList, 0xF030);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, sizeIcon, 0xF108);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, widgetF278, 0xF278);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, textWidget, 0xF3E8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, fadeControl, 0xF7D8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, fadeCallback, 0xF88C);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, fadeSound, 0xF898);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, promptSprite, 0xF8B4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, objectSize, 0xFBC0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, copySourceAnimation, 0xFBC4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, previewAnimates, 0xFBC8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, frameCost, 0xFBCC);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, animation, 0xFBD0);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, selectorObject, 0xFBD4);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, nameEditor, 0xFBD8);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, nameEditor.buttons, 0x1A808);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, nameEditor.confirmCallback, 0x1B208);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, backgroundLayer, 0x1B224);
GRAPHICS_EDITOR_FIELD(GraphicsObjectMenu, vtable1B230, 0x1B230);

#endif
