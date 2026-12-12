/* The microgame editor scene (ov019): objects, art and animation frames,
 * rules, win conditions, the timeline preview and lessons. Built by
 * ConstructMicrogameEditorScene (0x021de4e0), which gives the layout below.
 * Field notes: docs/microgame_editor.md. Saved game data and the engine:
 * wwdiy/microgame.h.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. Members whose type is known from the constructor
 * but whose purpose is not yet clear are named after their offset too
 * (panel29F0). MICROGAME_EDITOR_FIELD checks each named field's offset when a
 * source includes this header, so a wrong pad size fails to compile instead
 * of shifting every field after it.
 *
 * To add a field: split the pad that covers its offset and add a check.
 * Plain C types only; C and C++ sources both include this header. */
#ifndef WWDIY_MICROGAME_EDITOR_H
#define WWDIY_MICROGAME_EDITOR_H
#include "wwdiy/microgame.h"
#include "wwdiy/canvas.h"

#define MICROGAME_EDITOR_CAT2(a, b) a##b
#define MICROGAME_EDITOR_CAT(a, b) MICROGAME_EDITOR_CAT2(a, b)
#define MICROGAME_EDITOR_FIELD(type, field, offset) typedef char MICROGAME_EDITOR_CAT(microgame_editor_offset_check_, __LINE__)[((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MICROGAME_EDITOR_SIZE(type, size) typedef char MICROGAME_EDITOR_CAT(microgame_editor_size_check_, __LINE__)[(sizeof(type) == (size)) ? 1 : -1]

/* A CodeWarrior pointer to member function, stored in control callback
 * slots. gNoCallback holds the empty one; copying it clears a slot. */
typedef struct EditorCallback {
    int words[2];
} EditorCallback;

/* Bits of EditorControl.flags and EditorPanel.flags (offset 0x20). */
#define CONTROL_VISIBLE 0x08   /* bit 3, written by SetControlVisibility */
#define CONTROL_BUSY 0x80      /* bit 7; see MicrogameEditor.control */
/* Bit of EditorControl.touchState (offset 0x21). SetControlVisibility
 * clears bits 4-6 when it hides a control. */
#define CONTROL_HELD 0x40      /* bit 6: probably held by the stylus */
/* Bit of EditorControl.inputFlags (offset 0x2C). */
#define CONTROL_ENABLED 0x01   /* probably accepts touches */

/* The 0xD8-byte control that heads a group of buttons ("panel"; constructed
 * by ConstructMenuControlBaseB). It shares its first 0xD8 bytes with
 * EditorControl. Positions are relative to the parent; originX/originY are
 * the parent's absolute position (GetAbsoluteX returns x + originX). */
typedef struct EditorPanel {
    void *vtable;                  /* 0x00 */
    unsigned char pad4[0xC - 0x4];
    int time;                      /* 0x0C 20.12; the scene's one sets the dash phase of DrawEditorRegionPreviewBox */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 CONTROL_VISIBLE, CONTROL_BUSY */
    unsigned char touchState;      /* 0x21 CONTROL_HELD */
    unsigned char pad22[0x24 - 0x22];
    /* 0x24 The motion record, as in EditorControl: UpdateAnimationTimer
     * and StartWidgetMotion(Default) take its address; the slides of
     * previewPanel set key frames on it (AnimateEditorPanel). */
    unsigned char animation[0x2C - 0x24];
    unsigned char inputFlags;      /* 0x2C CONTROL_ENABLED */
    unsigned char pad2D[0x38 - 0x2D];
    short originX;                 /* 0x38 */
    short originY;                 /* 0x3A */
    unsigned char pad3C[0x40 - 0x3C];
    /* 0x40 Bit 0 cleared on panel22F28 when a set-up panel closes
     * (BeginEditorPanelCloseTransition) and set again when state 2 is
     * restored (RestoreEditorModeControls); meaning unknown. */
    unsigned char flags40;
    unsigned char pad41[0x5C - 0x41];
    /* 0x5C Probably called every frame while set (graphics_editor.h has
     * the same): the preview steps on panelF370 (AdvanceEditorRotationPreview,
     * ResetEditorControlPosition) wait for its time and then set the next
     * step here. */
    EditorCallback onUpdate;
    unsigned char pad64[0xB4 - 0x64];
    EditorCallback onFinish;       /* 0xB4 probably run when its animation ends */
    unsigned char padBC[0xD8 - 0xBC];
} EditorPanel;
MICROGAME_EDITOR_SIZE(EditorPanel, 0xD8);
MICROGAME_EDITOR_FIELD(EditorPanel, time, 0x0C);
MICROGAME_EDITOR_FIELD(EditorPanel, x, 0x14);
MICROGAME_EDITOR_FIELD(EditorPanel, flags, 0x20);
MICROGAME_EDITOR_FIELD(EditorPanel, animation, 0x24);
MICROGAME_EDITOR_FIELD(EditorPanel, inputFlags, 0x2C);
MICROGAME_EDITOR_FIELD(EditorPanel, flags40, 0x40);
MICROGAME_EDITOR_FIELD(EditorPanel, originX, 0x38);
MICROGAME_EDITOR_FIELD(EditorPanel, onUpdate, 0x5C);
MICROGAME_EDITOR_FIELD(EditorPanel, onFinish, 0xB4);

/* A 0xC8-byte widget of the scene base (ConstructSceneBaseControls). It
 * shares its first bytes with EditorControl; only inputFlags is used. */
typedef struct EditorWidget {
    void *vtable;                  /* 0x00 */
    unsigned char pad4[0x20 - 0x4];
    unsigned char flags;           /* 0x20 as in EditorControl */
    unsigned char touchState;      /* 0x21 */
    unsigned char pad22[0x2C - 0x22];
    unsigned char inputFlags;      /* 0x2C CONTROL_ENABLED */
    unsigned char pad2D[0xC8 - 0x2D];
} EditorWidget;
MICROGAME_EDITOR_SIZE(EditorWidget, 0xC8);
MICROGAME_EDITOR_FIELD(EditorWidget, inputFlags, 0x2C);

/* The 0x170-byte control used for buttons, labels and cursors (constructed
 * by ConstructWidgetList_02011758; the same size as MusicWidget in ov018). */
typedef struct EditorControl {
    void *vtable;                  /* 0x00 */
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    /* 0x1A, 0x1C Probably half the width and height of the control, as in
     * GraphicsCanvasControl (graphics_editor.h): ResetEditorStageControls sets
     * areaControl's to (128, 96), half the 256 x 192 screen. */
    short halfWidth;
    short halfHeight;
    /* 0x1E Entry of the touch history (GetTouchHistoryEntry(&gTouchInput,
     * touchIndex)) with the touch on this control (SetEditorPlaybackSpeed). */
    unsigned char touchIndex;
    unsigned char pad1F;
    unsigned char flags;           /* 0x20 CONTROL_VISIBLE, CONTROL_BUSY */
    unsigned char touchState;      /* 0x21 CONTROL_HELD */
    unsigned char pad22[0x24 - 0x22];
    unsigned char animation[0x2C - 0x24]; /* 0x24 UpdateAnimationTimer */
    unsigned char inputFlags;      /* 0x2C CONTROL_ENABLED */
    unsigned char pad2D[0x38 - 0x2D];
    short originX;                 /* 0x38 */
    short originY;                 /* 0x3A */
    unsigned char pad3C[0x50 - 0x3C];
    /* 0x50-0x56 Probably the touch area: left50 + left54 is the x where a
     * slider's track starts (DragEditorTimelineCursor), top52 + top56 the
     * top of a scroll bar (SetEditorListScrollFromTouchA). */
    short left50;
    short top52;
    short left54;
    short top56;
    unsigned char pad58[0x5C - 0x58];
    EditorCallback onUpdate;       /* 0x5C as in EditorPanel */
    unsigned char pad64[0x74 - 0x64];
    /* 0x74 Another callback slot (music_editor.h has one at the same
     * offset); PositionEditorControl sets callback 79 on its control. */
    EditorCallback callback74;
    unsigned char pad7C[0xB4 - 0x7C];
    EditorCallback onFinish;       /* 0xB4 */
    /* 0xBC Number of a list button: SelectEditorListItemOnTouch makes it
     * the selected item. */
    unsigned char id;
    unsigned char padBD[0xC8 - 0xBD];
    /* 0xC8 Sprite image; GetSpriteTileNumber(&image) << 7 is the byte
     * offset of its tiles in sub-screen OBJ VRAM. */
    unsigned char image[0xDE - 0xC8];
    /* 0xDE In the image. Probably the draw order (music_editor.h has a
     * draw priority here): RefreshEditorObjectOrder sets it to the
     * object's place in objectOrder + 1 on the object's controls. */
    unsigned char drawOrder;
    unsigned char imageDF[0xF4 - 0xDF];
    int imageF4;                   /* 0xF4 in the image; RefreshEditorPlaybackControls sets 1 while playing, 0 when paused */
    unsigned char imageF8[0x164 - 0xF8];
    /* 0x164 In the image; probably OAM attribute 2. Bits 12-15 are
     * probably the sprite's palette: UpdateObjectSelectorButtons sets 0 on
     * objects that can be picked, 1 on the selected one and 2 on the others
     * (021ebe20 sets 0 and 2). Bits 10-11 are probably the priority:
     * PositionObjectSpriteOverlays sets 0 or 2 on a switch marker. */
    unsigned short attr164;
    unsigned char pad166[0x16C - 0x166];
    /* 0x16C Probably the VRAM target flags of the sprite's tiles (GRAPHICS_*
     * of wwdiy/canvas.h): DrawObjectLabelText passes it to
     * QueueCanvasToVram where other callers pass 0x28 (sub-engine OBJ). */
    short vramTarget;
    unsigned char pad16E[0x170 - 0x16E];
} EditorControl;
MICROGAME_EDITOR_SIZE(EditorControl, 0x170);
MICROGAME_EDITOR_FIELD(EditorControl, halfWidth, 0x1A);
MICROGAME_EDITOR_FIELD(EditorControl, touchIndex, 0x1E);
MICROGAME_EDITOR_FIELD(EditorControl, flags, 0x20);
MICROGAME_EDITOR_FIELD(EditorControl, animation, 0x24);
MICROGAME_EDITOR_FIELD(EditorControl, inputFlags, 0x2C);
MICROGAME_EDITOR_FIELD(EditorControl, originX, 0x38);
MICROGAME_EDITOR_FIELD(EditorControl, left50, 0x50);
MICROGAME_EDITOR_FIELD(EditorControl, top52, 0x52);
MICROGAME_EDITOR_FIELD(EditorControl, left54, 0x54);
MICROGAME_EDITOR_FIELD(EditorControl, onUpdate, 0x5C);
MICROGAME_EDITOR_FIELD(EditorControl, callback74, 0x74);
MICROGAME_EDITOR_FIELD(EditorControl, onFinish, 0xB4);
MICROGAME_EDITOR_FIELD(EditorControl, id, 0xBC);
MICROGAME_EDITOR_FIELD(EditorControl, image, 0xC8);
MICROGAME_EDITOR_FIELD(EditorControl, drawOrder, 0xDE);
MICROGAME_EDITOR_FIELD(EditorControl, imageF4, 0xF4);
MICROGAME_EDITOR_FIELD(EditorControl, attr164, 0x164);
MICROGAME_EDITOR_FIELD(EditorControl, vramTarget, 0x16C);

/* The 0x118-byte sprite control (ConstructDisplaySprite): object previews and the
 * art preview. */
typedef struct EditorSprite {
    unsigned char pad0[0xC];
    /* 0x0C 20.12, as in EditorPanel: cleared before a motion preview, which
     * restarts once it reaches 60 ticks (ScrollEditorObjectPreview). */
    int time;
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 as in EditorControl */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 CONTROL_VISIBLE */
    unsigned char pad21[0x38 - 0x21];
    short originX;                 /* 0x38 probably as in EditorControl (AdvanceEditorMotionPathPreview) */
    short originY;                 /* 0x3A */
    unsigned char pad3C[0x58 - 0x3C];
    /* 0x58 Object the callbacks run on (graphics_editor.h has the same):
     * InitStageDisplaySprites sets the scene's control at 0x38. */
    void *receiver;
    unsigned char pad5C[0x6C - 0x5C];
    /* 0x6C Probably the press handler, as in graphics_editor.h:
     * InitStageDisplaySprites sets editor callback 172 on every
     * stageDisplay sprite. */
    EditorCallback onPress;
    /* 0x74 Another callback slot, as in EditorControl: LoadEditorObjectPosition
     * clears positionSprite's. */
    EditorCallback callback74;
    unsigned char pad7C[0xC8 - 0x7C];
    /* 0xC8-0xF8 The animation record of an object sprite. Read by
     * HasObjectAnimationPlayedOnce (0x02033198), which reports whether the
     * art has played once: frame count x frame time, or 60 ticks for a
     * one-frame art. */
    unsigned char *game;           /* 0xC8 the game the object is read from; 0 for none */
    unsigned char padCC[0xD4 - 0xCC];
    /* 0xD4 Probably the draw layer: LoadEditorComparisonPreview sets 3 on
     * the second object when IsObjectInFrontOf(object, other) is set, else
     * 2; LoadEditorObjectPosition sets 2 or 1 the same way. */
    short layer;
    unsigned char padD6[0xDC - 0xD6];
    int wordDC;                    /* 0xDC set to 1 on the stageDisplay sprites (InitStageDisplaySprites) */
    int object;                    /* 0xE0 (UpdateObjectAnimationPreviewCycle) */
    int art;                       /* 0xE4 the art shown (0xEBCC in the art preview) */
    /* 0xE8 Probably the frame shown: sprite10ED0's picks which frame
     * button is highlighted (UpdateAnimationFrameButtonStates); cleared
     * when the art changes. */
    int frame;
    /* 0xEC Probably "playing": set to 1 with elapsed cleared when an
     * animation starts, 0 when the art changes
     * (UpdateObjectAnimationPreviewCycle) or a preview stops
     * (ResetEditorControlPosition). */
    unsigned char started;
    unsigned char padED[0xF0 - 0xED];
    /* 0xF0 Probably the playback mode of the art: LoadEditorComparisonPreview
     * copies `option` here next to artSpeed into speedOverride;
     * RefreshObjectAnimationSlotPreviews sets 1 on the art preview. */
    int playback;
    int speedOverride;             /* 0xF4 speed index used instead of the art's own; -1 for none */
    /* 0xF8 20.12 time the animation has played; the preview steps on
     * panelF370 keep spriteF5B8's at 0. */
    int elapsed;
    unsigned char padFC[0x101 - 0xFC];
    /* 0x101 Probably the switch state shown with the object (was byte101).
     * StartEditorSwitchPreview sets it on spriteFD10 from pickedValue in
     * the states of switch settings (24: the switch condition, whose
     * object is in bits 12-15, set for values 1 and 2; 56 and 67: set for
     * value 0) and gives controlsF8C0[2] animation 0 when it is set, 1
     * when not. ToggleEditorControlPosition flips it every 16 ticks while
     * controlsF8C0[2] has imageF4 set, ToggleEditorObjectPreview every 30
     * ticks, setting the animation to match. */
    unsigned char switchOn;
    unsigned char pad102[0x104 - 0x102];
    /* 0x104 Control placed at the top-right corner of the object (x +
     * half its size, y - half) with animation id + switchOn, probably the
     * switch marker; OAM priority 0 while that corner is inside (32, 32)-
     * (224, 160), else 2 (PositionObjectSpriteOverlays). The stageDisplay
     * sprites get controls9468[object] (RebuildEditorObjectDrawList). */
    EditorControl *switchMarker;
    /* 0x108 Control placed at the object's centre
     * (PositionObjectSpriteOverlays): controls7ED8[object] on the
     * stageDisplay sprites, with animation 0x51 + the object's size. */
    EditorControl *centreMarker;
    unsigned char pad10C[0x114 - 0x10C];
    int size;                      /* 0x114 the object's size n, (n + 1) * 16 pixels (PositionObjectSpriteOverlays) */
} EditorSprite;
MICROGAME_EDITOR_SIZE(EditorSprite, 0x118);
MICROGAME_EDITOR_FIELD(EditorSprite, time, 0x0C);
MICROGAME_EDITOR_FIELD(EditorSprite, flags, 0x20);
MICROGAME_EDITOR_FIELD(EditorSprite, originX, 0x38);
MICROGAME_EDITOR_FIELD(EditorSprite, receiver, 0x58);
MICROGAME_EDITOR_FIELD(EditorSprite, onPress, 0x6C);
MICROGAME_EDITOR_FIELD(EditorSprite, callback74, 0x74);
MICROGAME_EDITOR_FIELD(EditorSprite, game, 0xC8);
MICROGAME_EDITOR_FIELD(EditorSprite, layer, 0xD4);
MICROGAME_EDITOR_FIELD(EditorSprite, wordDC, 0xDC);
MICROGAME_EDITOR_FIELD(EditorSprite, object, 0xE0);
MICROGAME_EDITOR_FIELD(EditorSprite, art, 0xE4);
MICROGAME_EDITOR_FIELD(EditorSprite, frame, 0xE8);
MICROGAME_EDITOR_FIELD(EditorSprite, started, 0xEC);
MICROGAME_EDITOR_FIELD(EditorSprite, playback, 0xF0);
MICROGAME_EDITOR_FIELD(EditorSprite, speedOverride, 0xF4);
MICROGAME_EDITOR_FIELD(EditorSprite, elapsed, 0xF8);
MICROGAME_EDITOR_FIELD(EditorSprite, switchOn, 0x101);
MICROGAME_EDITOR_FIELD(EditorSprite, switchMarker, 0x104);
MICROGAME_EDITOR_FIELD(EditorSprite, centreMarker, 0x108);
MICROGAME_EDITOR_FIELD(EditorSprite, size, 0x114);

#define EDITOR_OBJECTS 15

/* One entry of a button layout table: the constructor attaches each
 * panel's buttons from one (AttachSpriteWidgetToVector; 021e078c,
 * nonmatching). data_0220d0f0 is the table of optionButtons (11 entries),
 * data_0220c2f0 of rowButtons (5), data_0220ce70 of artPlaybackButtons (10),
 * data_0220c6f0 of speedButtons (6). x, y are the button's centre and
 * halfWidth/halfHeight probably half its size: ClearOptionButtonTiles
 * and CopyOptionButtonTiles redraw the tiles from x - halfWidth to
 * x + halfWidth. The DrawMenuLabels functions centre the labels at
 * (x - 16 or 17, y - 37). */
typedef struct EditorButtonLayout {
    short field0;
    short x;                       /* 0x02 */
    short y;                       /* 0x04 */
    unsigned char halfWidth;       /* 0x06 */
    unsigned char halfHeight;      /* 0x07 */
    unsigned char pad8[0x40 - 0x8];
} EditorButtonLayout;
MICROGAME_EDITOR_SIZE(EditorButtonLayout, 0x40);
MICROGAME_EDITOR_FIELD(EditorButtonLayout, halfWidth, 0x06);

/* The screen a running preview draws on (ConstructMicrogameDisplay,
 * 0x1188 bytes): the Display of wwdiy/microgame.h with one sprite per
 * object. MicrogameRuntime.display points at one of the editor's two. */
typedef struct EditorDisplay {
    unsigned char pad0[0x18];
    EditorSprite sprites[EDITOR_OBJECTS]; /* 0x18 */
    unsigned char pad1080[0x1180 - 0x1080];
    short cursorX;                 /* 0x1180 -1 when reset (SetEditorFlagAndResetCursor) */
    short cursorY;                 /* 0x1182 */
    unsigned char pad1184[0x1188 - 0x1184];
} EditorDisplay;
MICROGAME_EDITOR_SIZE(EditorDisplay, 0x1188);
MICROGAME_EDITOR_FIELD(EditorDisplay, sprites, 0x18);
MICROGAME_EDITOR_FIELD(EditorDisplay, cursorX, 0x1180);

/* A state with a pending next state (ClearFiveWords, AdvanceSequenceCounter).
 * AdvanceSequenceCounter(machine, dt) switches to `next` when it is not -1,
 * clearing frames and time; otherwise it counts a frame and adds dt. */
typedef struct EditorStateMachine {
    int current;                   /* enum MicrogameEditorState */
    int next;                      /* -1 for none */
    int frames;                    /* frames in the current state */
    int time;
    int previousTime;
} EditorStateMachine;

/* Editor states (MicrogameEditor.state.current). GetEditorModePanel maps
 * each one to the panel it shows. Only states whose meaning the code shows
 * are named; the others appear as numbers in the sources. */
enum MicrogameEditorState {
    EDITOR_TOP = 0,                  /* probably the object view (its panel is artPanel);
                                      * backing out of an unused new rule leads here */
    EDITOR_OBJECT_RULE = 1,          /* a rule of the selected object */
    EDITOR_RULE_ITEM = 13,           /* a condition (0-5) or action (6-11) of a rule */
    EDITOR_PICK_CONDITION = 14,      /* probably the grid of condition kinds */
    EDITOR_EDIT_CONDITION = 28,      /* closing it moves to the next condition */
    EDITOR_PICK_ACTION = 30,         /* probably the grid of action kinds */
    EDITOR_EDIT_ACTION = 63,         /* closing it moves to the next action */
    EDITOR_WIN_GROUP = 64,           /* a win-condition group */
    EDITOR_WIN_CONDITION = 65,       /* one condition of a win-condition group */
    EDITOR_PICK_WIN_CONDITION = 66,  /* picks the object of the win condition (bits 4-7;
                                      * OpenEditorObjectChoice); state 67 then picks
                                      * its kind, 1 or 2 (OpenEditorRowChoice) */
    EDITOR_EDIT_WIN_CONDITION = 68   /* closing it moves to the next win condition */
};

/* Rule items: conditions are items 0-5, actions items 6-11. */
#define EDITOR_FIRST_ACTION_ITEM 6

/* gEditLock is the edit permission shared with the music editor: 0 lets
 * everything be edited, 1 nothing; 4 is a lesson, where the lesson's rule
 * bits decide (CheckLessonObjectivesOnExit, the lock tests near 0x022064a0). */
#define EDIT_SESSION_FREE 0
#define EDIT_SESSION_READ_ONLY 1
#define EDIT_SESSION_LESSON 4

/* One icon in editor image 2: 20 4-bit tiles (ShowConditionKindIcon). */
#define EDITOR_ICON_BYTES 0x280

typedef struct MicrogameEditor {
    void *vtable;                        /* 0x00 */
    unsigned char pad4[0x10 - 0x4];
    void *sceneManager;                  /* 0x10 RequestSceneMode, SetSceneDirtyFlag */
    unsigned char pad14[0x38 - 0x14];
    /* 0x38 The scene's own control (second vtable). flags & CONTROL_BUSY is
     * set while a panel transition runs and cleared when it ends; onFinish
     * (0xEC) is set to the step to run next (MoveEditorRuleEarlier). */
    EditorPanel control;
    unsigned char pad110[0xC84 - 0x110];
    /* 0xC84, 0xD4C, 0xE14 Three 0xC8-byte widgets built by the scene base
     * constructor (ConstructSceneBaseControls). Many functions pass the
     * first to SetAnimationActive (which writes inputFlags bit 0);
     * UpdateRegionPopupButtons tests that bit. */
    EditorWidget sceneControlC84;
    EditorWidget sceneWidgetD4C;
    EditorWidget sceneWidgetE14;
    unsigned char padEDC[0x24C0 - 0xEDC];
    int idleTimer;                       /* 0x24C0 ResetEditorIdleTimer */
    int pad24C4;
    /* 0x24C8 Cleared by the constructor; [0]-[3] are heap blocks that the
     * destructor frees (FreeHeapLocked) when set. */
    int words24C8[8];
    unsigned char palettes[2][0xC];      /* 0x24E8 ConstructPaletteResource */
    /* 0x2500 CanvasSurface objects (ConstructImageBuffer), kept as bytes
     * because the constructor's source passes them as such; use
     * EDITOR_IMAGE. [2] holds icons of EDITOR_ICON_BYTES each that are
     * copied into control sprites; [4] and [5] are filled from rows of [3]
     * and sent to VRAM (LoadEditorPanelTiles_Surface25A0/25C8). */
    unsigned char images[6][0x28];
    unsigned char objectImages[EDITOR_OBJECTS][0x28]; /* 0x25F0 */
    /* 0x2848 Four more CanvasSurface objects. [0] and [1] are released
     * every frame (UpdateMicrogameEditorFrame); [3] holds 16 frames of
     * 0x400 bytes shown on artButtons[16] while the preview is paused.
     * Messages are drawn on [0] (DrawSceneMessage_021f884c, 24 x 6 tiles
     * to main BG 3) and the example caption on [1]
     * (DrawEditorExampleCaption, 26 x 3 tiles to sub BG 3). */
    unsigned char images2848[4][0x28];
    /* 0x28E8 Tilemap buffers (ConstructSceneControlBase, 0x14 bytes each):
     * [2] is copied to the sub screen by LoadEditorPanelTilemaps, [4] and [8]
     * are loaded by LoadEditorFrameTilemap and LoadEditorBufferedTilemap,
     * [5] by DrawRuleIconSlotsTilemap. Prompts are drawn on [9], [10] and
     * [11] (SizePromptToText, ConfigurePromptPositions_02038a28,
     * ConfigureSelectionPrompt_02202ad0). The tile at
     * (8, 8) of [4] covers unused option and row buttons
     * (ClearOptionButtonTiles/86e0); [6] and [7] hold the tiles copied
     * under an option or row button (CopyOptionButtonTiles/879c). */
    unsigned char tilemaps[12][0x14];
    unsigned char soundEffects[8];       /* 0x29D8 PlaySoundEffect player */
    unsigned char sound29E0[8];          /* 0x29E0 sound handle; stopped whenever a prompt opens */
    /* 0x29E8 Sound handle, probably the editor music: its volume follows
     * musicVolume (UpdateMicrogameEditorFrame). */
    unsigned char sound29E8[8];
    EditorPanel panel29F0;
    /* 0x2AC8 Probably the toolbar. Indexes seen: [3]-[8] and [19]-[25]
     * change with the view (HandleEditorInputModeButton), [9]-[12] are the
     * popup arrows (UpdatePopupSideArrows), [20]/[21] move the selected win
     * condition earlier/later (RefreshEditorListEntryButtons), [17] is reset
     * when a set-up panel is cancelled, [9]-[14] are chosen by the
     * motion-preview area (UpdateRegionPopupButtons), [26]/[27] are the two
     * tab buttons (SelectFirstEditorTab), [4] needs one object and [5] two
     * (RefreshEditorPlaybackControls). For a rule or rule item
     * (RefreshObjectSlotEditButtons, RefreshEditorRecordButtons): [6] is
     * active when it may be edited, [7] when it is locked, [8] on an empty
     * slot (probably add), [19] probably remove, [20]/[21] move earlier /
     * later, [2] enabled; [22] when a used rule 1-4 is followed by an
     * unused one (probably duplicate: DuplicateSelectedRule copies into the
     * next slot); the same for a win-condition group
     * (RefreshWinGroupToolbar). In the object view
     * (RefreshEditorObjectToolbar) [0], [1] and [23]-[25] are active with no
     * object picked and [13] with one. The set-up confirmation
     * (OpenEditorSetupConfirmation) enables [15]-[18] and raises [15]-[17] by
     * 21 pixels for a new rule or item. */
    EditorControl controls2AC8[30];
    EditorPanel panel55E8;
    /* 0x56C0 [1] the play button (CloseEditorPreview); [4]-[6] the marks
     * of the three playback speeds and [7] the speed slider's knob
     * (SetEditorPlaybackSpeed, SetEditorPlaybackSpeedWidget); [8] shown
     * while playing. */
    EditorControl controls56C0[9];
    EditorPanel panel63B0;
    /* 0x6488 [6] is the result marker: shown with its animation set to
     * `lost` once the preview is won or lost (UpdateMicrogameEditorFrame).
     * [3] is the time marker: its originX follows runtime.time
     * (UpdatePreviewTimeDisplay); [3].imageF4 is 1 while the preview
     * plays. */
    EditorControl controls6488[7];
    EditorPanel topBar;                  /* 0x6E98 slides in at y 0, out at y -32 */
    EditorControl topBarButtons[6];      /* 0x6F70 */
    EditorPanel panel7810;
    EditorControl controls78E8[2];       /* 0x78E8 */
    EditorPanel firstTabPanel;           /* 0x7BC8 shown while tab is 0 */
    /* 0x7CA0 ConstructWidget_0200dcd0. Byte 0x20 bit 7 (CONTROL_BUSY in a
     * control) is set while the preview plays; the destructor destroys a
     * member at +0x24 (DestroyMemberAt20) and a sound handle at +0xC0. */
    unsigned char widget7CA0[0xC8];
    EditorControl control7D68;           /* 0x7D68 */
    /* 0x7ED8, 0x9468 One control each per object. controls9468[i] is shown
     * while toggle2B74C is on and the object exists; controls7ED8[i] while
     * the preview is paused or controls9468[i] is shown
     * (ToggleEditorObjectVisibility). RebuildEditorObjectDrawList makes
     * controls9468[i] the switchMarker of stageDisplay sprite i (at its
     * top-right corner, animation id + switchOn) and controls7ED8[i] its
     * centreMarker (animation 0x51 + the object's size). */
    EditorControl controls7ED8[EDITOR_OBJECTS];
    EditorControl controls9468[EDITOR_OBJECTS];
    EditorPanel objectPanel;             /* 0xA9F8 */
    /* 0xAAD0 [1 + object] shows the preview of each object
     * (DrawAllObjectSlotPreviews); their ids are object + 1
     * (SelectEditorObjectListEntry). [16] is the object cursor; [17 +
     * object] is shown while the object's rule 0 slot is used
     * (UpdateObjectSelectorButtons). */
    EditorControl objectButtons[32];
    /* 0xD8D0 Moved by PositionSelectedObjectSlotMarker; slid off the right
     * edge (x 256) when a panel closes (StartEditorSpriteAnimation). */
    EditorPanel objectInfoPanel;
    /* 0xD9A8 [2] shows the art name; [4] the name of chosenObject
     * (DrawAnimationSlotObjectName); [5 + art] the art entries with their
     * icons, [9] the art marker and [10] the fade bar of
     * UpdateObjectAnimationPreviewCycle (RefreshObjectAnimationSlotPreviews). */
    EditorControl objectInfoControls[12];
    EditorSprite artPreview;             /* 0xEAE8 SetObjectAnimationPreviewParams */
    /* 0xEC00 The window that shows one page during a set-up (was
     * panelEC00): the ActivateEditorPanel functions show one of panelF370
     * (the rule preview), panelF7E8 (the switch preview), panelFE28 (the
     * frame buttons), examplePanel and panel117F0 (the rule text) and give
     * it that page's onUpdate step. The PositionEditorPanel functions slide
     * it to y 0, 56, 147 or 192 (off the bottom edge), clearing its
     * CONTROL_ENABLED and setting onFinish. Probably on the top screen. */
    EditorPanel previewPanel;
    /* 0xECD8 Slid from y -192 to 0 when a set-up panel closes
     * (AnimateEditorControl) and hidden when the view is restored
     * (RestoreEditorModeControls). */
    EditorPanel panelECD8;
    /* 0xEDB0 [1] shows the kind icon of the condition or action being
     * edited and [2] another icon (ShowConditionKindIcon,
     * LoadEditorPanelTiles1180). AnimateEditorSlotControlMove places
     * [i] from the layout table at data_02208d3c (EditorButtonLayout). */
    EditorControl controlsEDB0[4];
    /* 0xF370, 0xF7E8 Two preview panels used as timers: their onUpdate
     * steps wait for `time` to reach a number of ticks, then reset it and
     * set the next step (AdvanceEditorRotationPreview,
     * ToggleEditorObjectPreview and the functions around them). */
    EditorPanel panelF370;
    EditorControl controlF448;           /* 0xF448 */
    EditorSprite spriteF5B8;             /* 0xF5B8 the motion preview sprite, at previewX/previewY */
    EditorSprite spriteF6D0;             /* 0xF6D0 */
    EditorPanel panelF7E8;
    /* 0xF8C0 The switch preview (StartEditorSwitchPreview): [0] shows the
     * object's icon animation, [2] the switch (animation 0 on, 1 off);
     * [2].imageF4 lets spriteFD10's switch blink (ToggleEditorControlPosition). */
    EditorControl controlsF8C0[3];
    EditorSprite spriteFD10;             /* 0xFD10 shows the object a condition is about (ToggleEditorObjectPreview) */
    EditorPanel panelFE28;
    /* 0xFF00 [5] a marker shown after a frame change, [6]-[9] the four
     * frame buttons (UpdateAnimationFrameButtonStates). */
    EditorControl controlsFF00[11];
    EditorSprite sprite10ED0;            /* 0x10ED0 its frame is the highlighted frame button */
    /* 0x10FE8 The example animation of an option (`example`): its onUpdate
     * steps type out the caption and hide the five controls when it ends
     * (UpdateEditorExample, DrawFlashingEditorPrompt). */
    EditorPanel examplePanel;
    EditorControl exampleControls[5];    /* 0x110C0 */
    EditorPanel panel117F0;
    /* 0x118C8, 0x11B10 The description balloon (ShowDescriptionBalloon):
     * control11B10 is placed 192 pixels higher, probably its part on the
     * other screen. */
    EditorControl control118C8;
    EditorPanel panel11A38;
    EditorControl control11B10;          /* 0x11B10 */
    /* 0x11C80, 0x12768 The two list panels. They follow the list scroll
     * (SetEditorScrollToControlPosition). */
    EditorPanel listPanelA;
    EditorControl listControlsA[7];      /* 0x11D58 */
    EditorPanel listPanelB;              /* 0x12768 */
    /* 0x12840 [0]-[15] move with the list scroll, [9] and [15] are the
     * scroll arrows and [20] lights up while the list moves
     * (UpdateEditorListScroll). */
    EditorControl listControlsB[22];
    EditorPanel rulePanel;               /* 0x147E0 */
    /* 0x148B8 [rule - 1] is the button of rule `rule`; [6] is the cursor
     * (MoveEditorRuleEarlier). */
    EditorControl ruleButtons[8];
    EditorPanel ruleItemPanel;           /* 0x15438 originY follows the list scroll */
    /* 0x15510 [item] for the 12 rule items; [12] is the cursor. */
    EditorControl ruleItemButtons[13];
    /* 0x167C0 Option buttons [0]-[9] and their cursor [10]: the id of the
     * one touched becomes pickedOption (SelectEditorOption). */
    EditorPanel optionPanel;
    EditorControl optionButtons[11];
    /* 0x17868 Row buttons [0]-[3] and their cursor [4]: the id of the one
     * touched becomes pickedValue (SelectEditorOptionRow). */
    EditorPanel rowPanel;
    EditorControl rowButtons[5];
    EditorPanel artPanel;                /* 0x18070 */
    EditorSprite artSlotPreviews[4];     /* 0x18148 one per art */
    /* 0x185A8 [art * 4 + frame] frame buttons, [20 + art] the art buttons
     * (id 20 + art; SelectEditorObjectAnimation),
     * [24 + art] empty-art marker, [28 + art] the art names
     * (RefreshEditorArtNames), [32] the art cursor
     * (RefreshEditorObjectAnimationSlots). */
    EditorControl artButtons[33];
    /* 0x1B518 The art playback set-up (was panel1B518; states 4 and 59,
     * RestoreEditorModeControls; OpenEditorArtPlaybackChoice):
     * artPlaybackButtons[0]-[2] choose `option` (labelled 0x1400a3-a5,
     * DrawMenuLabels_021f6f14), [3 + speed] artSpeed 0-4, [8] and [9] are
     * their cursors. With option 0 the speed buttons get CONTROL_BUSY and
     * [9] is hidden (RefreshArtSpeedButtons). */
    EditorPanel artPlaybackPanel;
    EditorControl artPlaybackButtons[10]; /* 0x1B5F0 */
    /* 0x1C450 Probably the one-time picker of a time condition (was
     * panel1C450; state 17 with condition bits 4-11 = 0,
     * OpenEditorTimeCondition, RestoreEditorModeControls):
     * timeControls[4] is its timeline cursor at areaLeft, with the counter
     * timeCounter (UpdateEditorTimelineCounter); [0] and [2] get
     * animation 1 in a long game (RefreshEditorRangeControls). */
    EditorPanel timePanel;
    EditorControl timeControls[5];       /* 0x1C528 */
    EditorPanel timeCounter;             /* 0x1CC58 */
    EditorControl timeCounterControls[5]; /* 0x1CD30 */
    /* 0x1D460 Probably the time-range picker (was panel1D460; state 17
     * with bits 4-11 = 1): timeRangeControls[4] and [5] are the start and
     * end cursors at areaLeft and areaRight, with the counters
     * rangeStartCounter and rangeEndCounter. rangeEndCounter accepts
     * touches only while the range is at least 7 (14 in a long game)
     * long. */
    EditorPanel timeRangePanel;
    EditorControl timeRangeControls[6];  /* 0x1D538 [5] blocks HandleEditorButtonPress and DragEditorRangeStart while held */
    EditorPanel rangeStartCounter;       /* 0x1DDD8 */
    EditorControl rangeStartCounterControls[5]; /* 0x1DEB0 */
    EditorPanel rangeEndCounter;         /* 0x1E5E0 */
    EditorControl rangeEndCounterControls[5]; /* 0x1E6B8 */
    /* 0x1EDE8 The position set-up (was panel1EDE8; LoadEditorObjectPosition):
     * positionControls[0] gets CONTROL_BUSY when the item is locked, [1] shows
     * the size of the reference object and [2] the size of the selected
     * object at the area position + 32 (SetEditorObjectPositionClamped). */
    EditorPanel positionPanel;
    EditorControl positionControls[3];   /* 0x1EEC0 */
    /* 0x1F310 Was sprite1F310. Shows the selected object with previewArt
     * at the area position + 32 (LoadEditorObjectPosition). The x/y it had
     * are compared with the new position to play the drag sound
     * (SetEditorObjectPositionClamped). */
    EditorSprite positionSprite;
    /* 0x1F428 Was sprite1F428. Shows the reference object of a relative
     * position (states 11, 36, 47, 54; LoadEditorObjectPosition): its `object` is that
     * object, whose preview position the area is relative to
     * (SetEditorObjectPositionClamped); layer 2 when
     * IsObjectInFrontOf(object, other), else 1. Its visibility is read,
     * inverted, as the drawGraphic argument of ResetEditorStageControls
     * (RefreshEditorStageControls, NudgeEditorObjectPositionWithDpad) and of
     * LoadEditorRegionTilemap_021f81ac: tileGraphics[0] is drawn on a
     * main-screen layer only while it is hidden. */
    EditorSprite referenceSprite;
    /* 0x1F540 The area set-up (was panel1F540; LoadEditorRegionBounds);
     * areaControl (was control1F618) gets CONTROL_BUSY when the item is
     * locked. */
    EditorPanel areaPanel;
    EditorControl areaControl;           /* 0x1F618 halfWidth/halfHeight set to (128, 96), the whole screen, by ResetEditorStageControls */
    /* 0x1F788 Probably the direction buttons: the id touched becomes `angle`;
     * [10] is the cursor (SelectEditorDirection). */
    EditorPanel directionPanel;
    EditorSprite sprite1F860;            /* 0x1F860 */
    EditorControl directionButtons[11];  /* 0x1F978 */
    /* 0x20948 Probably the speed buttons: the id touched becomes
     * chosenSpeed; [5] is the cursor (SelectEditorSpeed); [0]-[4]
     * are labelled 0x1400cd-d1 (DrawSpeedButtonLabels). */
    EditorPanel speedPanel;
    EditorControl speedButtons[6];       /* 0x20A20 */
    /* 0x212C0 The two row markers of the set-up confirmation list, placed
     * by originY (was controls212C0; OpenEditorSetupConfirmation). */
    EditorControl confirmRowMarkers[2];
    EditorPanel confirmPanel;            /* 0x215A0 the set-up confirmation panel (was panel215A0; OpenEditorSetupConfirmation) */
    EditorPanel panel21678;
    EditorPanel panel21750;
    EditorControl controls21828[EDITOR_OBJECTS]; /* 0x21828 */
    EditorControl control22DB8;          /* 0x22DB8 */
    EditorPanel panel22F28;
    EditorControl controls23000[2];      /* 0x23000 [1] probably the cursor of the object-order view (PositionObjectSelectionCursor) */
    EditorControl controls232E0[EDITOR_OBJECTS]; /* 0x232E0 */
    EditorControl controls24870[EDITOR_OBJECTS]; /* 0x24870 */
    EditorControl controls25E00[EDITOR_OBJECTS]; /* 0x25E00 */
    EditorPanel panel27390;
    EditorControl controls27468[40];     /* 0x27468 */
    unsigned char textWidget[0x2B1D8 - 0x2ADE8]; /* 0x2ADE8 ConstructSceneTextWidget */
    /* 0x2B1D8 ConstructListControl. Like widget7CA0 it has a member at
     * +0x24 and a sound handle at +0xC0 (destructor); +0xB4 is a callback
     * slot (SetupEditorControl_021e8024). */
    unsigned char listControl[0x2B2B4 - 0x2B1D8];
    EditorControl control2B2B4;          /* 0x2B2B4 */
    unsigned char promptSprite[0x2B730 - 0x2B424]; /* 0x2B424 InitPromptSprite */
    EditorStateMachine state;            /* 0x2B730 */
    int tab;                             /* 0x2B744 0 or 1 (SelectFirstEditorTab, SelectSecondEditorTab) */
    int playbackSpeed;                   /* 0x2B748 0-2, starts at 1 */
    /* 0x2B74C Flipped by a button; probably shows the switch markers
     * (controls9468; ToggleEditorObjectVisibility,
     * RebuildEditorObjectDrawList). */
    signed char toggle2B74C;
    signed char objectOrder[EDITOR_OBJECTS]; /* 0x2B74D */
    /* 0x2B75C The example animation played on examplePanel, -1 for none: set
     * from the picked option (state 31: pickedOption, 37: pickedValue + 6,
     * 49: pickedOption + 9; 021f9724, nonmatching). Its caption is message
     * 0x150032 + example (DrawEditorExampleCaption) and it indexes the
     * timing tables of UpdateEditorExample. */
    int example;
    int musicVolume;                     /* 0x2B760 volume of sound29E8 (probably the music), 0-0x7F in steps of 4 (UpdateMicrogameEditorFrame) */
    signed char pad2B764;                /* 0x2B764 runtime.won, stored when a preview ends */
    signed char cursorShown;             /* 0x2B765 SetEditorFlagAndResetCursor; starts at 1 */
    unsigned char pad2B766[2];
    int object;                          /* 0x2B768 selected object, -1 for none */
    int rule;                            /* 0x2B76C selected rule, or win-condition group */
    /* 0x2B770 Copy of the rule being edited; StoreEditingRule
     * writes it back into the game. */
    SavedRule editingRule;
    int conditionIndex;                  /* 0x2B7E8 condition (or win condition) being edited */
    int actionIndex;                     /* 0x2B7EC action being edited */
    /* 0x2B7F0 Set when the rule (or win-condition group) being edited is
     * new (its slot was unused; OpenEditorModePanel). Closing a condition
     * of a new rule moves on instead of storing it
     * (CommitEditorActionChanges). */
    unsigned char newRule;               /* read with ldrb (CommitEditorActionChanges, LoadEditorChoiceGrid) */
    /* 0x2B7F1 Set when the selected item is the first empty one, so a new
     * condition, action or win condition is added (OpenEditorModePanel). */
    unsigned char newItem;               /* read with ldrb (OpenEditorObjectChoice) */
    unsigned char actionChanged;         /* 0x2B7F2 set when an action argument changes; read with ldrb */
    /* 0x2B7F3 Probably "a condition is being edited": 1 for items 0-5 and
     * when a rule opens, 0 for actions and a new object
     * (OpenEditorModePanel). */
    unsigned char editingCondition;
    /* 0x2B7F4 The art the motion preview draws the selected object with:
     * passed as the art to SubmitMicrogameObjectPosition, which hands it to
     * Display::drawObject (ScrollEditorObjectPreview). Set to chosenArt in
     * state 3 (CommitEditorActionChanges); starts at 4. */
    int previewArt;
    /* 0x2B7F8 Picks the option tilemap; starts at 2. Probably the art's
     * playback mode: it is rule 0 action 0 bits 20-27 and is copied into
     * EditorSprite.playback next to artSpeed into speedOverride
     * (LoadEditorComparisonPreview, RefreshAnimationFrameControls). */
    int option;
    /* 0x2B7FC Speed of the chosen art (byte 0x15 of its entry, the speed
     * index HasObjectAnimationPlayedOnce uses; SelectEditorObjectAnimation);
     * starts at 2. */
    int artSpeed;
    /* 0x2B800 Probably an area (left, top, right, bottom); starts as
     * (96, 64, 96, 64). [0] and [1] receive the object's start position
     * from rule 0 (OpenEditorModePanel), (96, 64) for a new object. */
    short savedArea[4];
    int item;                            /* 0x2B808 selected rule item (EDITOR_RULE_ITEM) */
    /* 0x2B80C The option button picked on an option panel (its
     * EditorControl.id; SelectEditorOption). DrawEditorOptionCaption
     * shows its caption; CommitEditorActionChanges writes it as a kind
     * (stored + 1 for condition and action kinds) or another option. */
    int pickedOption;
    /* 0x2B810 The value picked for most rule arguments
     * (CommitEditorActionChanges): the id of a row button
     * (SelectEditorOptionRow). */
    int pickedValue;
    /* 0x2B814 Object picked for an argument (OpenEditorObjectChoice), or
     * the object picked on the stage in the object view
     * (RefreshEditorObjectToolbar); -1 for none. */
    int chosenObject;
    int chosenArt;                       /* 0x2B818 art of that object, 0-3 */
    /* 0x2B81C Direction of previewX/previewY steps: a direction 0-7 in
     * state 39 (eighths of a turn from 3/4, SelectEditorDirection), a 16-bit
     * angle in states 40 and 55 (AdvanceEditorRotationPreview). */
    int angle;
    /* 0x2B820 Probably the speed picked for an action: SelectEditorSpeed
     * sets it from a button id and, in state 52, copies it into the
     * previewed object's MicrogameObject.speed. Written to action bits 32,
     * 55 and 62 (CommitEditorActionChanges). */
    int chosenSpeed;
    int pad2B824;
    /* 0x2B828 Counted up to 120 by NudgeEditorObjectPositionWithDpad,
     * which runs ResetEditorStageControls when it gets there; 021eb874
     * (nonmatching) also sets -1 and 120. */
    int pad2B828;
    unsigned char motionPreview;         /* 0x2B82C a motion preview is placed */
    unsigned char pad2B82D;
    /* 0x2B82E The area of a motion preview (PlaceMicrogameObjectAndUpdate).
     * areaLeft/areaTop also hold the position moved with the keys
     * (NudgeEditorObjectPositionWithDpad), and areaLeft the time picked on
     * the timeline (DragEditorTimelineCursor). */
    short areaLeft;
    short areaTop;
    short areaRight;
    short areaBottom;
    /* 0x2B836 areaLeft, areaTop, areaRight, areaBottom as they were when a
     * move of the area began (BeginOrMoveEditorRectSelection). */
    short areaMoveStart[4];
    /* 0x2B83E Set while the motion-preview area is being moved (it moves
     * the object with it); cleared when it stops, which restarts the
     * preview (021eb874, nonmatching). ScrollEditorObjectPreview skips the
     * preview step while it is set. */
    unsigned char areaMoving;
    unsigned char pad2B83F;
    int previewX;                        /* 0x2B840 20.12 position of sprite 0xF5B8 */
    int previewY;                        /* 0x2B844 */
    SavedWinConditionGroup editingWinGroup; /* 0x2B848 copy of the group being edited */
    unsigned char pad2B84E[0x2B850 - 0x2B84E];
    /* 0x2B850 The scrolling list, in tile rows of 8 pixels. The largest
     * scroll is listRows - (listRowOffset + listVisibleRows)
     * (GetEditorRemainingSpace). */
    int savedListScroll;
    signed char pad2B854;                /* 0x2B854 nonzero: closing a panel uses the return transition (HandleEditorPanelButton_021e3728) */
    unsigned char pad2B855[0x2B858 - 0x2B855];
    int listScroll;                      /* 0x2B858 row shown */
    int listScrollTarget;                /* 0x2B85C row asked for */
    int listRows;                        /* 0x2B860 */
    int listRowOffset;                   /* 0x2B864 */
    int listVisibleRows;                 /* 0x2B868 */
    int scrollDragStart;                 /* 0x2B86C listScrollTarget when a scroll-bar drag began */
    int scrollTrackLength;               /* 0x2B870 pixels of scroll-bar travel */
    /* 0x2B874 Frames listControlsB[20] stays lit after the list scrolls
     * (UpdateEditorListScroll sets 16 and counts down while at rest). */
    int scrollLightTimer;
    /* 0x2B878, 0x2B8F8 Two 0x80-byte canvases (ConstructMenuWidget), each
     * starting with a CanvasSurface (GraphicsCanvas in graphics_editor.h);
     * kept as bytes because the constructor's source passes them as such.
     * DrawEditorRegionPreviewBox copies the first into the second and draws
     * the motion-preview area on it; tileGraphics[2] probably shows it. */
    unsigned char canvas2B878[0x80];
    unsigned char canvas2B8F8[0x80];
    unsigned char tileGraphics[3][0xC];  /* 0x2B978 InitWidgetArray; DrawTileGraphicToLayers */
    MicrogameRuntime runtime;            /* 0x2B99C the game being previewed */
    EditorDisplay stageDisplay;          /* 0x5DB80 runtime.display for the object view */
    EditorDisplay ruleDisplay;           /* 0x5ED08 runtime.display while a rule argument is set */
    unsigned char textBuffer[0x5FEDC - 0x5FE90]; /* 0x5FE90 InitTextStringBuffer */
    void *resourceVtable;                /* 0x5FEDC third vtable (ConstructResourceHandle) */
} MicrogameEditor;
MICROGAME_EDITOR_FIELD(MicrogameEditor, sceneManager, 0x10);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control, 0x38);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control.flags, 0x58);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control.onFinish, 0xEC);
MICROGAME_EDITOR_FIELD(MicrogameEditor, sceneControlC84, 0xC84);
MICROGAME_EDITOR_FIELD(MicrogameEditor, sceneWidgetE14, 0xE14);
MICROGAME_EDITOR_FIELD(MicrogameEditor, idleTimer, 0x24C0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, words24C8, 0x24C8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, palettes, 0x24E8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, objectImages, 0x25F0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, tilemaps, 0x28E8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, soundEffects, 0x29D8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel29F0, 0x29F0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controls2AC8, 0x2AC8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel55E8, 0x55E8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, topBar, 0x6E98);
MICROGAME_EDITOR_FIELD(MicrogameEditor, firstTabPanel, 0x7BC8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control7D68, 0x7D68);
MICROGAME_EDITOR_FIELD(MicrogameEditor, objectPanel, 0xA9F8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, objectInfoPanel, 0xD8D0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, artPreview, 0xEAE8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, artPreview.art, 0xEBCC);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controlsEDB0, 0xEDB0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panelFE28, 0xFE28);
MICROGAME_EDITOR_FIELD(MicrogameEditor, listPanelA, 0x11C80);
MICROGAME_EDITOR_FIELD(MicrogameEditor, listPanelB, 0x12768);
MICROGAME_EDITOR_FIELD(MicrogameEditor, ruleButtons, 0x148B8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, ruleItemPanel, 0x15438);
MICROGAME_EDITOR_FIELD(MicrogameEditor, ruleItemButtons, 0x15510);
MICROGAME_EDITOR_FIELD(MicrogameEditor, artPanel, 0x18070);
MICROGAME_EDITOR_FIELD(MicrogameEditor, artButtons, 0x185A8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, artPlaybackPanel, 0x1B518);
MICROGAME_EDITOR_FIELD(MicrogameEditor, timeRangeControls, 0x1D538);
MICROGAME_EDITOR_FIELD(MicrogameEditor, positionPanel, 0x1EDE8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control118C8, 0x118C8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control11B10, 0x11B10);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controlsF8C0, 0xF8C0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, objectInfoControls, 0xD9A8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, artPlaybackButtons, 0x1B5F0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, speedButtons, 0x20A20);
MICROGAME_EDITOR_FIELD(MicrogameEditor, sprite10ED0, 0x10ED0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, option, 0x2B7F8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, referenceSprite, 0x1F428);
MICROGAME_EDITOR_FIELD(MicrogameEditor, directionPanel, 0x1F788);
MICROGAME_EDITOR_FIELD(MicrogameEditor, speedPanel, 0x20948);
MICROGAME_EDITOR_FIELD(MicrogameEditor, confirmPanel, 0x215A0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, confirmRowMarkers, 0x212C0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, timePanel, 0x1C450);
MICROGAME_EDITOR_FIELD(MicrogameEditor, timeRangePanel, 0x1D460);
MICROGAME_EDITOR_FIELD(MicrogameEditor, positionSprite, 0x1F310);
MICROGAME_EDITOR_FIELD(MicrogameEditor, areaPanel, 0x1F540);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controls21828, 0x21828);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel22F28, 0x22F28);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel27390, 0x27390);
MICROGAME_EDITOR_FIELD(MicrogameEditor, textWidget, 0x2ADE8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control2B2B4, 0x2B2B4);
MICROGAME_EDITOR_FIELD(MicrogameEditor, state, 0x2B730);
MICROGAME_EDITOR_FIELD(MicrogameEditor, tab, 0x2B744);
MICROGAME_EDITOR_FIELD(MicrogameEditor, objectOrder, 0x2B74D);
MICROGAME_EDITOR_FIELD(MicrogameEditor, example, 0x2B75C);
MICROGAME_EDITOR_FIELD(MicrogameEditor, cursorShown, 0x2B765);
MICROGAME_EDITOR_FIELD(MicrogameEditor, object, 0x2B768);
MICROGAME_EDITOR_FIELD(MicrogameEditor, editingRule, 0x2B770);
MICROGAME_EDITOR_FIELD(MicrogameEditor, editingRule.actions, 0x2B7A0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, conditionIndex, 0x2B7E8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, newRule, 0x2B7F0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, editingCondition, 0x2B7F3);
MICROGAME_EDITOR_FIELD(MicrogameEditor, pickedOption, 0x2B80C);
MICROGAME_EDITOR_FIELD(MicrogameEditor, previewArt, 0x2B7F4);
MICROGAME_EDITOR_FIELD(MicrogameEditor, item, 0x2B808);
MICROGAME_EDITOR_FIELD(MicrogameEditor, chosenObject, 0x2B814);
MICROGAME_EDITOR_FIELD(MicrogameEditor, motionPreview, 0x2B82C);
MICROGAME_EDITOR_FIELD(MicrogameEditor, savedArea, 0x2B800);
MICROGAME_EDITOR_FIELD(MicrogameEditor, chosenSpeed, 0x2B820);
MICROGAME_EDITOR_FIELD(MicrogameEditor, areaLeft, 0x2B82E);
MICROGAME_EDITOR_FIELD(MicrogameEditor, areaMoveStart, 0x2B836);
MICROGAME_EDITOR_FIELD(MicrogameEditor, areaMoving, 0x2B83E);
MICROGAME_EDITOR_FIELD(MicrogameEditor, previewX, 0x2B840);
MICROGAME_EDITOR_FIELD(MicrogameEditor, editingWinGroup, 0x2B848);
MICROGAME_EDITOR_FIELD(MicrogameEditor, savedListScroll, 0x2B850);
MICROGAME_EDITOR_FIELD(MicrogameEditor, pad2B854, 0x2B854);
MICROGAME_EDITOR_FIELD(MicrogameEditor, listScroll, 0x2B858);
MICROGAME_EDITOR_FIELD(MicrogameEditor, scrollTrackLength, 0x2B870);
MICROGAME_EDITOR_FIELD(MicrogameEditor, canvas2B878, 0x2B878);
MICROGAME_EDITOR_FIELD(MicrogameEditor, tileGraphics, 0x2B978);
MICROGAME_EDITOR_FIELD(MicrogameEditor, runtime, 0x2B99C);
MICROGAME_EDITOR_FIELD(MicrogameEditor, runtime.display, 0x2B9A0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, stageDisplay, 0x5DB80);
MICROGAME_EDITOR_FIELD(MicrogameEditor, stageDisplay.cursorX, 0x5ED00);
MICROGAME_EDITOR_FIELD(MicrogameEditor, ruleDisplay, 0x5ED08);
MICROGAME_EDITOR_FIELD(MicrogameEditor, ruleDisplay.sprites, 0x5ED20);
MICROGAME_EDITOR_FIELD(MicrogameEditor, textBuffer, 0x5FE90);
MICROGAME_EDITOR_FIELD(MicrogameEditor, resourceVtable, 0x5FEDC);

/* Editor image `index` (MicrogameEditor.images) as a CanvasSurface. */
#define EDITOR_IMAGE(editor, index) ((CanvasSurface *)(editor)->images[index])

#endif
