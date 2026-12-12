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
 * slots. data_020bfc00 holds the empty one; copying it clears a slot. */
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
    unsigned char pad22[0x2C - 0x22];
    unsigned char inputFlags;      /* 0x2C CONTROL_ENABLED */
    unsigned char pad2D[0x38 - 0x2D];
    short originX;                 /* 0x38 */
    short originY;                 /* 0x3A */
    unsigned char pad3C[0x5C - 0x3C];
    EditorCallback onTouch;        /* 0x5C probably run when touched */
    unsigned char pad64[0xB4 - 0x64];
    EditorCallback onFinish;       /* 0xB4 probably run when its animation ends */
    unsigned char padBC[0xD8 - 0xBC];
} EditorPanel;
MICROGAME_EDITOR_SIZE(EditorPanel, 0xD8);
MICROGAME_EDITOR_FIELD(EditorPanel, time, 0x0C);
MICROGAME_EDITOR_FIELD(EditorPanel, x, 0x14);
MICROGAME_EDITOR_FIELD(EditorPanel, flags, 0x20);
MICROGAME_EDITOR_FIELD(EditorPanel, inputFlags, 0x2C);
MICROGAME_EDITOR_FIELD(EditorPanel, originX, 0x38);
MICROGAME_EDITOR_FIELD(EditorPanel, onTouch, 0x5C);
MICROGAME_EDITOR_FIELD(EditorPanel, onFinish, 0xB4);

/* The 0x170-byte control used for buttons, labels and cursors (constructed
 * by ConstructWidgetList_02011758; the same size as MusicWidget in ov018). */
typedef struct EditorControl {
    void *vtable;                  /* 0x00 */
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    /* 0x1A, 0x1C Set to (128, 96), the screen centre, for control1F618 by
     * ResetEditorDragCursor; meaning unknown. */
    short x1A;
    short y1C;
    unsigned char pad1E[0x20 - 0x1E];
    unsigned char flags;           /* 0x20 CONTROL_VISIBLE, CONTROL_BUSY */
    unsigned char touchState;      /* 0x21 CONTROL_HELD */
    unsigned char pad22[0x24 - 0x22];
    unsigned char animation[0x2C - 0x24]; /* 0x24 UpdateAnimationTimer */
    unsigned char inputFlags;      /* 0x2C CONTROL_ENABLED */
    unsigned char pad2D[0x38 - 0x2D];
    short originX;                 /* 0x38 */
    short originY;                 /* 0x3A */
    unsigned char pad3C[0x50 - 0x3C];
    short pad50;
    short top52;                   /* 0x52 probably the top of the touch area */
    short pad54;
    short top56;                   /* 0x56 added to top52 (scroll bars) */
    unsigned char pad58[0x5C - 0x58];
    EditorCallback onTouch;        /* 0x5C */
    unsigned char pad64[0xB4 - 0x64];
    EditorCallback onFinish;       /* 0xB4 */
    /* 0xBC Number of a list button: SelectEditorListItemOnTouch makes it
     * the selected item. */
    unsigned char id;
    unsigned char padBD[0xC8 - 0xBD];
    /* 0xC8 Sprite image; GetSpriteTileNumber(&image) << 7 is the byte
     * offset of its tiles in sub-screen OBJ VRAM. */
    unsigned char image[0x164 - 0xC8];
    unsigned char pad164[0x170 - 0x164];
} EditorControl;
MICROGAME_EDITOR_SIZE(EditorControl, 0x170);
MICROGAME_EDITOR_FIELD(EditorControl, x1A, 0x1A);
MICROGAME_EDITOR_FIELD(EditorControl, flags, 0x20);
MICROGAME_EDITOR_FIELD(EditorControl, animation, 0x24);
MICROGAME_EDITOR_FIELD(EditorControl, inputFlags, 0x2C);
MICROGAME_EDITOR_FIELD(EditorControl, originX, 0x38);
MICROGAME_EDITOR_FIELD(EditorControl, top52, 0x52);
MICROGAME_EDITOR_FIELD(EditorControl, onTouch, 0x5C);
MICROGAME_EDITOR_FIELD(EditorControl, onFinish, 0xB4);
MICROGAME_EDITOR_FIELD(EditorControl, id, 0xBC);
MICROGAME_EDITOR_FIELD(EditorControl, image, 0xC8);

/* The 0x118-byte sprite control (InitSceneSprite): object previews and the
 * art preview. */
typedef struct EditorSprite {
    unsigned char pad0[0xC];
    int padC;                      /* 0x0C cleared before a motion preview */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 as in EditorControl */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 CONTROL_VISIBLE */
    unsigned char pad21[0xE4 - 0x21];
    int art;                       /* 0xE4 probably the art shown (0xEBCC in the art preview) */
    unsigned char padE8[0x118 - 0xE8];
} EditorSprite;
MICROGAME_EDITOR_SIZE(EditorSprite, 0x118);
MICROGAME_EDITOR_FIELD(EditorSprite, flags, 0x20);
MICROGAME_EDITOR_FIELD(EditorSprite, art, 0xE4);

#define EDITOR_OBJECTS 15

/* The screen a running preview draws on (ConstructSceneRecordWidget,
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
    EDITOR_PICK_WIN_CONDITION = 66,  /* probably the grid of win-condition kinds */
    EDITOR_EDIT_WIN_CONDITION = 68   /* closing it moves to the next win condition */
};

/* Rule items: conditions are items 0-5, actions items 6-11. */
#define EDITOR_FIRST_ACTION_ITEM 6

/* data_021a2c24 is the edit permission shared with the music editor: 0 lets
 * everything be edited, 1 nothing; 4 is a lesson, where the lesson's rule
 * bits decide (CheckLessonObjectivesOnExit, the lock tests near 0x022064a0). */
#define EDIT_SESSION_LESSON 4

/* One icon in editor image 2: 20 4-bit tiles (UpdateRuleTypeIconSprite). */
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
    /* 0xC84 A control built by ConstructSceneBaseControls. Many functions
     * pass it to SetAnimationActive (which writes inputFlags bit 0);
     * UpdateRegionPopupButtons tests that bit. */
    EditorControl sceneControlC84;
    unsigned char padDF4[0x24C0 - 0xDF4];
    int idleTimer;                       /* 0x24C0 ResetEditorIdleTimer */
    int pad24C4;
    /* 0x24C8 Cleared by the constructor; [0] is a heap block that the
     * destructor frees. */
    int words24C8[8];
    unsigned char palettes[2][0xC];      /* 0x24E8 ConstructPaletteResource */
    /* 0x2500 CanvasSurface objects (ConstructImageBuffer), kept as bytes
     * because the constructor's source passes them as such; use
     * EDITOR_IMAGE. [2] holds icons of EDITOR_ICON_BYTES each that are
     * copied into control sprites; [4] and [5] are filled from rows of [3]
     * and sent to VRAM (LoadEditorPanelTiles_Surface25A0/25C8). */
    unsigned char images[6][0x28];
    unsigned char objectImages[EDITOR_OBJECTS][0x28]; /* 0x25F0 */
    unsigned char images2848[4][0x28];   /* 0x2848 */
    /* 0x28E8 Tilemap buffers (ConstructSceneControlBase, 0x14 bytes each):
     * [2] is copied to the sub screen by LoadEditorPanelTilemaps, [4] and [8]
     * are loaded by LoadEditorFrameTilemap and LoadEditorBufferedTilemap. */
    unsigned char tilemaps[12][0x14];
    unsigned char soundEffects[8];       /* 0x29D8 PlaySoundEffect player */
    unsigned char sound29E0[8];          /* 0x29E0 sound handle */
    unsigned char sound29E8[8];          /* 0x29E8 sound handle */
    EditorPanel panel29F0;
    /* 0x2AC8 Probably the toolbar. Indexes seen: [3]-[8] and [19]-[25]
     * change with the view (HandleEditorInputModeButton), [9]-[12] are the
     * popup arrows (UpdatePopupSideArrows), [20]/[21] move the selected win
     * condition earlier/later (RefreshEditorListEntryButtons), [17] is reset
     * when a set-up panel is cancelled. */
    EditorControl controls2AC8[30];
    EditorPanel panel55E8;
    EditorControl controls56C0[9];       /* 0x56C0 */
    EditorPanel panel63B0;
    EditorControl controls6488[7];       /* 0x6488 [6] hidden by ResetEditorPreviewControls */
    EditorPanel topBar;                  /* 0x6E98 slides in at y 0, out at y -32 */
    EditorControl topBarButtons[6];      /* 0x6F70 */
    EditorPanel panel7810;
    EditorControl controls78E8[2];       /* 0x78E8 */
    EditorPanel firstTabPanel;           /* 0x7BC8 shown while tab is 0 */
    unsigned char widget7CA0[0xC8];      /* 0x7CA0 ConstructWidget_0200dcd0 */
    EditorControl control7D68;           /* 0x7D68 */
    EditorControl controls7ED8[EDITOR_OBJECTS]; /* 0x7ED8 */
    EditorControl controls9468[EDITOR_OBJECTS]; /* 0x9468 */
    EditorPanel objectPanel;             /* 0xA9F8 */
    /* 0xAAD0 [1 + object] shows the preview of each object
     * (DrawAllObjectSlotPreviews). */
    EditorControl objectButtons[32];
    EditorPanel objectInfoPanel;         /* 0xD8D0 moved by PositionSelectedObjectSlotMarker */
    EditorControl objectInfoControls[12]; /* 0xD9A8 [2] shows the art name */
    EditorSprite artPreview;             /* 0xEAE8 SetObjectAnimationPreviewParams */
    EditorPanel panelEC00;
    EditorPanel panelECD8;
    EditorControl controlsEDB0[4];       /* 0xEDB0 */
    EditorPanel panelF370;
    EditorControl controlF448;           /* 0xF448 */
    EditorSprite spriteF5B8;             /* 0xF5B8 */
    EditorSprite spriteF6D0;             /* 0xF6D0 */
    EditorPanel panelF7E8;
    EditorControl controlsF8C0[3];       /* 0xF8C0 */
    EditorSprite spriteFD10;             /* 0xFD10 */
    EditorPanel panelFE28;
    EditorControl controlsFF00[11];      /* 0xFF00 */
    EditorSprite sprite10ED0;            /* 0x10ED0 */
    EditorPanel panel10FE8;
    EditorControl controls110C0[5];      /* 0x110C0 */
    EditorPanel panel117F0;
    EditorControl control118C8;          /* 0x118C8 */
    EditorPanel panel11A38;
    EditorControl control11B10;          /* 0x11B10 */
    /* 0x11C80, 0x12768 The two list panels. They follow the list scroll
     * (SetEditorScrollToControlPosition). */
    EditorPanel listPanelA;
    EditorControl listControlsA[7];      /* 0x11D58 */
    EditorPanel listPanelB;              /* 0x12768 */
    EditorControl listControlsB[22];     /* 0x12840 */
    EditorPanel rulePanel;               /* 0x147E0 */
    /* 0x148B8 [rule - 1] is the button of rule `rule`; [6] is the cursor
     * (MoveEditorRuleEarlier). */
    EditorControl ruleButtons[8];
    EditorPanel ruleItemPanel;           /* 0x15438 originY follows the list scroll */
    /* 0x15510 [item] for the 12 rule items; [12] is the cursor. */
    EditorControl ruleItemButtons[13];
    EditorPanel panel167C0;
    EditorControl controls16898[11];     /* 0x16898 */
    EditorPanel panel17868;
    EditorControl controls17940[5];      /* 0x17940 */
    EditorPanel artPanel;                /* 0x18070 */
    EditorSprite artSlotPreviews[4];     /* 0x18148 one per art */
    /* 0x185A8 [art * 4 + frame] frame buttons, [20 + art] colour,
     * [24 + art] empty-art marker, [32] the art cursor
     * (RefreshEditorObjectAnimationSlots). */
    EditorControl artButtons[33];
    EditorPanel panel1B518;
    EditorControl controls1B5F0[10];     /* 0x1B5F0 */
    EditorPanel panel1C450;
    EditorControl controls1C528[5];      /* 0x1C528 */
    EditorPanel panel1CC58;
    EditorControl controls1CD30[5];      /* 0x1CD30 */
    EditorPanel panel1D460;
    EditorControl controls1D538[6];      /* 0x1D538 [5] blocks HandleEditorButtonPress while held */
    EditorPanel panel1DDD8;
    EditorControl controls1DEB0[5];      /* 0x1DEB0 */
    EditorPanel panel1E5E0;
    EditorControl controls1E6B8[5];      /* 0x1E6B8 */
    EditorPanel panel1EDE8;
    EditorControl controls1EEC0[3];      /* 0x1EEC0 */
    EditorSprite sprite1F310;            /* 0x1F310 */
    EditorSprite dragCursor;             /* 0x1F428 visibility toggled by ToggleEditorFlagBit */
    EditorPanel panel1F540;
    EditorControl control1F618;          /* 0x1F618 */
    EditorPanel panel1F788;
    EditorSprite sprite1F860;            /* 0x1F860 */
    EditorControl controls1F978[11];     /* 0x1F978 */
    EditorPanel panel20948;
    EditorControl controls20A20[6];      /* 0x20A20 */
    EditorControl controls212C0[2];      /* 0x212C0 */
    EditorPanel panel215A0;
    EditorPanel panel21678;
    EditorPanel panel21750;
    EditorControl controls21828[EDITOR_OBJECTS]; /* 0x21828 */
    EditorControl control22DB8;          /* 0x22DB8 */
    EditorPanel panel22F28;
    EditorControl controls23000[2];      /* 0x23000 */
    EditorControl controls232E0[EDITOR_OBJECTS]; /* 0x232E0 */
    EditorControl controls24870[EDITOR_OBJECTS]; /* 0x24870 */
    EditorControl controls25E00[EDITOR_OBJECTS]; /* 0x25E00 */
    EditorPanel panel27390;
    EditorControl controls27468[40];     /* 0x27468 */
    unsigned char textWidget[0x2B1D8 - 0x2ADE8]; /* 0x2ADE8 ConstructSceneTextWidget */
    unsigned char listControl[0x2B2B4 - 0x2B1D8]; /* 0x2B1D8 ConstructListControl */
    EditorControl control2B2B4;          /* 0x2B2B4 */
    unsigned char promptSprite[0x2B730 - 0x2B424]; /* 0x2B424 InitPromptSprite */
    EditorStateMachine state;            /* 0x2B730 */
    int tab;                             /* 0x2B744 0 or 1 (SelectFirstEditorTab, SelectSecondEditorTab) */
    int playbackSpeed;                   /* 0x2B748 0-2, starts at 1 */
    signed char toggle2B74C;             /* 0x2B74C flipped by a button */
    signed char objectOrder[EDITOR_OBJECTS]; /* 0x2B74D */
    int pad2B75C;
    int pad2B760;                        /* 0x2B760 starts at 0x7F, changed in steps of 4 */
    signed char pad2B764;
    signed char cursorShown;             /* 0x2B765 SetEditorFlagAndResetCursor; starts at 1 */
    unsigned char pad2B766[2];
    int object;                          /* 0x2B768 selected object, -1 for none */
    int rule;                            /* 0x2B76C selected rule, or win-condition group */
    /* 0x2B770 Copy of the rule being edited; CopyCurrentEditorCellData
     * writes it back into the game. */
    SavedRule editingRule;
    int conditionIndex;                  /* 0x2B7E8 condition (or win condition) being edited */
    int actionIndex;                     /* 0x2B7EC action being edited */
    signed char conditionChanged;        /* 0x2B7F0 probably */
    signed char pad2B7F1;
    signed char actionChanged;           /* 0x2B7F2 set when an action argument changes */
    signed char pad2B7F3;
    int previewSpeed;                    /* 0x2B7F4 SubmitMicrogameObjectPosition; starts at 4 */
    int option;                          /* 0x2B7F8 picks the option tilemap; starts at 2 */
    int choice;                          /* 0x2B7FC starts at 2 */
    /* 0x2B800 Probably an area (left, top, right, bottom); starts as
     * (96, 64, 96, 64). */
    short savedArea[4];
    int item;                            /* 0x2B808 selected rule item (EDITOR_RULE_ITEM) */
    int pad2B80C;
    int pad2B810;
    int chosenObject;                    /* 0x2B814 object picked for an argument, -1 for none */
    int chosenArt;                       /* 0x2B818 art of that object, 0-3 */
    int angle;                           /* 0x2B81C direction of previewX/previewY steps */
    int pad2B820;
    int pad2B824;
    int pad2B828;
    unsigned char motionPreview;         /* 0x2B82C a motion preview is placed */
    unsigned char pad2B82D;
    /* 0x2B82E The area of a motion preview (PlaceMicrogameObjectAndUpdate). */
    short areaLeft;
    short areaTop;
    short areaRight;
    short areaBottom;
    short pad2B836[4];
    signed char pad2B83E;
    unsigned char pad2B83F;
    int previewX;                        /* 0x2B840 20.12 position of sprite 0xF5B8 */
    int previewY;                        /* 0x2B844 */
    SavedWinConditionGroup editingWinGroup; /* 0x2B848 copy of the group being edited */
    unsigned char pad2B84E[0x2B850 - 0x2B84E];
    /* 0x2B850 The scrolling list, in tile rows of 8 pixels. The largest
     * scroll is listRows - (listRowOffset + listVisibleRows)
     * (GetEditorRemainingSpace). */
    int savedListScroll;
    signed char pad2B854;
    unsigned char pad2B855[0x2B858 - 0x2B855];
    int listScroll;                      /* 0x2B858 row shown */
    int listScrollTarget;                /* 0x2B85C row asked for */
    int listRows;                        /* 0x2B860 */
    int listRowOffset;                   /* 0x2B864 */
    int listVisibleRows;                 /* 0x2B868 */
    int scrollDragStart;                 /* 0x2B86C listScrollTarget when a scroll-bar drag began */
    int scrollTrackLength;               /* 0x2B870 pixels of scroll-bar travel */
    int pad2B874;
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
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel1B518, 0x1B518);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controls1D538, 0x1D538);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel1EDE8, 0x1EDE8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, dragCursor, 0x1F428);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel1F788, 0x1F788);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel20948, 0x20948);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel215A0, 0x215A0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, controls21828, 0x21828);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel22F28, 0x22F28);
MICROGAME_EDITOR_FIELD(MicrogameEditor, panel27390, 0x27390);
MICROGAME_EDITOR_FIELD(MicrogameEditor, textWidget, 0x2ADE8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, control2B2B4, 0x2B2B4);
MICROGAME_EDITOR_FIELD(MicrogameEditor, state, 0x2B730);
MICROGAME_EDITOR_FIELD(MicrogameEditor, tab, 0x2B744);
MICROGAME_EDITOR_FIELD(MicrogameEditor, objectOrder, 0x2B74D);
MICROGAME_EDITOR_FIELD(MicrogameEditor, cursorShown, 0x2B765);
MICROGAME_EDITOR_FIELD(MicrogameEditor, object, 0x2B768);
MICROGAME_EDITOR_FIELD(MicrogameEditor, editingRule, 0x2B770);
MICROGAME_EDITOR_FIELD(MicrogameEditor, editingRule.actions, 0x2B7A0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, conditionIndex, 0x2B7E8);
MICROGAME_EDITOR_FIELD(MicrogameEditor, conditionChanged, 0x2B7F0);
MICROGAME_EDITOR_FIELD(MicrogameEditor, previewSpeed, 0x2B7F4);
MICROGAME_EDITOR_FIELD(MicrogameEditor, item, 0x2B808);
MICROGAME_EDITOR_FIELD(MicrogameEditor, chosenObject, 0x2B814);
MICROGAME_EDITOR_FIELD(MicrogameEditor, motionPreview, 0x2B82C);
MICROGAME_EDITOR_FIELD(MicrogameEditor, savedArea, 0x2B800);
MICROGAME_EDITOR_FIELD(MicrogameEditor, pad2B820, 0x2B820);
MICROGAME_EDITOR_FIELD(MicrogameEditor, areaLeft, 0x2B82E);
MICROGAME_EDITOR_FIELD(MicrogameEditor, pad2B83E, 0x2B83E);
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
