/* The tutorial (event) scripts: their commands, and the tutorial stage
 * scene (CEvent) that plays them between the editors.
 *
 * The files E/E/Tut*.E are arrays of 0x44-byte commands: an operation and
 * eight operands of 8 bytes. TutG1_1-TutG3_8 are the 22 game lessons,
 * TutR1_1 and TutM1_1 the record and the comic lesson, TutSDemo* the shop's
 * demos and the rest subroutines (TutEmuW "Wario's hand shows it",
 * TutUserTurnB "your turn", ...), numbered by gTutorialFileNames
 * (data_020b7d94; 86 files). The interpreter's state is TutorialScript
 * (wwdiy/microgame_engine.h) at gTutorialScript: StartTutorialFile loads a
 * file, AdvanceScriptCommand copies the next command to `current`.
 * EventProc (CEventProc, wwdiy/menu_ui.h) runs it: UpdateScriptInterpreter
 * calls ExecuteScriptCommand with `current.opcode`, one handler per
 * operation. The texts the scripts show are the message banks 0x23-0x33,
 * 0x3B (MesgEvent*.bmg) and bank 5.
 *
 * A handler returns 1 to let the next command run in the same frame and 0
 * to end the frame; while EventProc.waiting is set the same command runs
 * again every frame.
 *
 * The operation names and operand lists come from the handlers and from
 * how the 107 retail files use them. C and C++ compatible, plain C types;
 * it includes wwdiy/menu_ui.h. */
#ifndef WWDIY_EVENT_SCRIPT_H
#define WWDIY_EVENT_SCRIPT_H
#include "wwdiy/menu_ui.h"

/* ---- Commands ------------------------------------------------------------ */
#define EVENT_SCRIPT_OPERANDS 8
#define EVENT_SCRIPT_VARIABLES 8
#define EVENT_SCRIPT_FILES 0x56        /* files a call or jump accepts: 0-85 */
#define EVENT_SCRIPT_NO_LABEL 0xFF     /* a branch operand that does not branch */

/* EventScriptOperand.kind. */
enum EventOperandKind {
    EVENT_OPERAND_INT = 0,
    EVENT_OPERAND_INT_1 = 1,           /* read like 0; not seen in a file */
    EVENT_OPERAND_SHORT = 2,
    EVENT_OPERAND_CHAR = 3,            /* labels, part numbers, operators ('+', '<') */
    EVENT_OPERAND_BYTE = 4,            /* the files' booleans */
    EVENT_OPERAND_NONE = 5,            /* unused operand: the default value stays */
    EVENT_OPERAND_VARIABLE = 6         /* the value of variable signedByte (0-7) */
};

/* An operand, and also a variable of the interpreter (it keeps the kind it
 * was assigned). ReadScriptBoolean and the ResolveScriptVariableOperand*
 * functions read one, following variables; an unused or missing one leaves
 * the caller's default. */
typedef struct EventScriptOperand {
    unsigned int kind;                 /* enum EventOperandKind */
    union {
        int word;
        short half;
        signed char signedByte;
        unsigned char unsignedByte;
    } data;
} EventScriptOperand;
MENU_UI_CHECK(sizeof(EventScriptOperand) == 8);

typedef struct EventScriptCommand {
    int operation;                     /* enum EventScriptOp */
    EventScriptOperand operands[EVENT_SCRIPT_OPERANDS];
} EventScriptCommand;
MENU_UI_CHECK(sizeof(EventScriptCommand) == 0x44);

/* The interpreter (data_021cc990) is TutorialScript in
 * wwdiy/microgame_engine.h; this view names the parts the commands use.
 * Its operands and variables are also linked as symbols of their own. */
typedef struct EventScriptState {
    int unknown0;
    EventScriptCommand *commands;      /* 0x04 the loaded file */
    EventScriptCommand current;        /* 0x08 */
    /* 0x4C the script's variables, kept across subroutine calls.
     * Variable 0 gets the button of a choice window. */
    EventScriptOperand variables[EVENT_SCRIPT_VARIABLES];
    int callStack[8][2];               /* 0x8C */
    int depth;                         /* 0xCC subroutine calls in progress */
    int file;                          /* 0xD0 the running file (gTutorialFileNames) */
    int index;                         /* 0xD4 */
    int count;                         /* 0xD8 */
    int messageBank;                   /* 0xDC */
    int kind;                          /* 0xE0 enum SaveKind of the lesson */
    int series;                        /* 0xE4 */
    int level;                         /* 0xE8 the lesson in the series */
} EventScriptState;
MENU_UI_FIELD(EventScriptState, current, 0x08);
MENU_UI_FIELD(EventScriptState, variables, 0x4C);
MENU_UI_FIELD(EventScriptState, callStack, 0x8C);
MENU_UI_FIELD(EventScriptState, depth, 0xCC);
MENU_UI_FIELD(EventScriptState, level, 0xE8);

/* The current command's operands, &gTutorialScript.current.operands[0]. */
#define gScriptOperands target_021cc99c

/* The operations. Operands in order; [x] marks a boolean. "scene" is the
 * screen the event processor is attached to; a command for one screen does
 * nothing on another (it is cast with __dynamic_cast, see the type infos
 * below). "slot" is one of EventProc.slots: the controls the player may
 * use; everything else is blocked while `SCRIPT_OP_BLOCK_INPUT` is on. */
enum EventScriptOp {
    SCRIPT_OP_NONE = 0x00,             /* as SCRIPT_OP_END */
    SCRIPT_OP_FADE = 0x01,             /* [in], frames, unknown, [unknown]: the scene's fade */
    /* [press], [release], [balloon], [fade], frames: waits until any of
     * the ones chosen happened (ScriptCmdWait). */
    SCRIPT_OP_WAIT = 0x02,
    /* mode 0 hide the balloon panel, 1 show, 2 / 3 both speakers come /
     * go, 4 / 5 the left one (Penny), 6 / 7 the right one (Wario) */
    SCRIPT_OP_PANEL = 0x03,
    SCRIPT_OP_MOVE_PANEL = 0x04,       /* x, y, frames, curve */
    SCRIPT_OP_MESSAGE = 0x05,          /* message (-1 clears): types it in the balloon, waits until it ended */
    SCRIPT_OP_BALLOON_PARTS = 0x06,    /* [show], part: see ScriptCmdShowBalloonParts */
    SCRIPT_OP_HAND = 0x07,             /* enum ScriptHandCommand */
    SCRIPT_OP_MOVE_HAND = 0x08,        /* x, y, frames, curve */
    /* [open], frames, scale, [no shape]: opens or closes the spotlight
     * (EventProc.mask) around what the text is about */
    SCRIPT_OP_MASK = 0x09,
    SCRIPT_OP_SHOW_MASK = 0x0A,        /* [visible]; not used */
    SCRIPT_OP_MASK_WINDOW = 0x0B,      /* screen (16 main, 32 sub), window bit (SelectMaskWindow) */
    SCRIPT_OP_MASK_SHAPE = 0x0C,       /* half width, half height, radius, enum MaskShape */
    SCRIPT_OP_MOVE_MASK = 0x0D,        /* x, y, frames, curve */
    /* slot, x, y, label, [locked], [wait until there is one]: lets the
     * player use the control at (x, y); its use jumps to label. x = y = -1
     * changes the label and lock of the control already there. */
    SCRIPT_OP_HOLD_CONTROL = 0x0E,
    SCRIPT_OP_SLOT_FLAGS = 0x0F,       /* slot, five booleans (EventProcSlot.flags) */
    SCRIPT_OP_RELEASE_SLOT = 0x10,     /* slot */
    /* [any touch ends it]: waits until the control of a slot is used, or
     * something else is touched with SCRIPT_OP_MISS_LABEL set */
    SCRIPT_OP_WAIT_CONTROL = 0x11,
    SCRIPT_OP_MISS_LABEL = 0x12,       /* label jumped to by a touch elsewhere (slot 4 gets it); 0xFF none */
    SCRIPT_OP_BLOCK_INPUT = 0x13,      /* [block]: the processor covers the screen and takes every touch */
    SCRIPT_OP_SLOT_POSITION = 0x14,    /* slot, variable for x, for y (screen position) */
    SCRIPT_OP_WAIT_RELEASE = 0x15,     /* slot: waits until the pen is up, then releases the slot */
    SCRIPT_OP_PROMPT = 0x16,           /* message: a prompt window with one button */
    SCRIPT_OP_CHOICE_2 = 0x17,         /* message, label of button 1, of button 2 */
    SCRIPT_OP_CHOICE_3 = 0x18,         /* message, three labels */
    SCRIPT_OP_WAIT_PROMPT = 0x19,      /* waits until no prompt is open */
    SCRIPT_OP_TOUCH_FLAG = 0x1A,       /* [on]: gTouchInput byte 0x812; not used */
    /* recording, x, y: plays a .TP pen recording (gTouchRecordings) moved by
     * x, y, as if the player drew */
    SCRIPT_OP_PLAY_TOUCH = 0x1B,
    SCRIPT_OP_PLAY_DRAG = 0x1C,        /* x0, y0, x1, y1, [drag]: the same, made up on the spot */
    SCRIPT_OP_READ_TOUCH = 0x1D,       /* variables for x, y, [down] */
    /* four variables: the corners of the rectangle being drawn (graphics
     * editor) or of the area being set (microgame editor) */
    SCRIPT_OP_READ_RECT = 0x1E,
    SCRIPT_OP_READ_TRACK = 0x1F,       /* variable: gMusicEditTrack */
    SCRIPT_OP_CALLBACK_2F8 = 0x20,     /* EventProc.callback2F8 */
    SCRIPT_OP_LEAVE = 0x21,            /* stops the music, EventProc.callback2E0: the lesson part is over */
    SCRIPT_OP_REPLACE_SCENE = 0x22,    /* enum SceneMode, three parameters: go to another screen */
    SCRIPT_OP_REQUEST_SCENE = 0x23,    /* the same on top of this one (ship screen) */
    SCRIPT_OP_LABEL = 0x24,            /* label number (0x63 is the end by custom) */
    SCRIPT_OP_JUMP = 0x25,             /* label */
    SCRIPT_OP_RETURN = 0x26,
    SCRIPT_OP_CALL = 0x27,             /* file: run it as a subroutine */
    SCRIPT_OP_RUN_FILE = 0x28,         /* file: run it instead of this one */
    SCRIPT_OP_ASSIGN = 0x29,           /* variable, value */
    SCRIPT_OP_CALCULATE = 0x2A,        /* variable, a, operator, b */
    SCRIPT_OP_IF_COMPARE = 0x2B,       /* a, operator (= ! < >), b, [expected], label */
    SCRIPT_OP_IF_TOUCH = 0x2C,         /* [this frame only], [down], label */
    SCRIPT_OP_IF_SLOT = 0x2D,          /* slot, [filled], label */
    SCRIPT_OP_IF_IN_SLOT = 0x2E,       /* slot, x, y, [inside], label */
    /* graphics editor: [expected], label */
    SCRIPT_OP_IF_LAYER_COVERED = 0x2F, /* IsGraphicsLayerCovered */
    SCRIPT_OP_IF_STAMP_SELECTED = 0x30, /* CheckGraphicsSelectionBytes */
    SCRIPT_OP_IF_EFFECT_RUNNING = 0x31, /* GraphicsEditor.effectRunning: a fill is still running */
    SCRIPT_OP_IF_PHRASE = 0x32,        /* music editor: track, [..], [expected], label (CompareTrackPhrase) */
    /* microgame editor: [expected], label */
    SCRIPT_OP_IF_PREVIEW_WON = 0x33,   /* the last preview was won */
    SCRIPT_OP_IF_MOTION_PREVIEW = 0x34, /* MicrogameEditor.motionPreview */
    SCRIPT_OP_IF_RECORD_DRAG = 0x35,   /* record music: bytes 0x22456 / 0x22457, a bar is dragged */
    SCRIPT_OP_PAUSE = 0x36,            /* waits until a screen starts the script again (ResumeTutorialScript) */
    SCRIPT_OP_SAVE_CANVAS = 0x37,      /* graphics editor: SaveFrameBuffersToBackup */
    SCRIPT_OP_RESTORE_CANVAS = 0x38,
    SCRIPT_OP_FINISH_WORK = 0x39,      /* [ship it]: fills in what the player was to make, saves progress */
    SCRIPT_OP_PREPARE_WORK = 0x3A,     /* kind, record: loads the lesson's creation and removes the parts to make */
    /* sample (0-2), what (0 background, 1 animation, 2 music, 3 a frame),
     * two numbers: loads a part of G/TS/TS00-02.GP as a guide */
    SCRIPT_OP_LOAD_GUIDE = 0x3B,
    SCRIPT_OP_MUSIC = 0x3C,            /* [start], [menu]: scene virtual slots 14-17, then waits 8 frames */
    SCRIPT_OP_SHOW_GUIDE = 0x3D,       /* [show], [drawing], [piece]: the guide under the drawing or the notes */
    SCRIPT_OP_STAGE_PICTURE = 0x3E,    /* CEvent: [sub screen], picture, palette (ShowEventPicture) */
    SCRIPT_OP_PULSE_CONTROL = 0x3F,    /* x, y, [on], a value for SetSpritePulse: makes the control at (x, y) flash */
    SCRIPT_OP_EDITOR_PANEL = 0x40,     /* enum ScriptPanelCommand */
    SCRIPT_OP_REFRESH_INSTRUMENTS = 0x41, /* music editor: StopSongForTutorial */
    SCRIPT_OP_PREVIEW_RANDOM = 0x42,   /* sequence 0-1, else none: fixes the preview's random values */
    SCRIPT_OP_LOCK_BARS = 0x43,        /* record music: [locked] */
    SCRIPT_OP_EDITOR_FLAG = 0x44,      /* microgame editor: [off] SetEditorFlagAndResetCursor */
    SCRIPT_OP_HIDE_CONTROL_9208 = 0x45, /* graphics editor: [hidden] the control at 0x9208 */
    SCRIPT_OP_WINDOW_MESSAGE = 0x46,   /* message: types it in the scene's message window (shop demos) */
    /* shop: picture, [at once]: who stands at the counter (0 Abby, 4 Wario;
     * Conductor.NCGR.P, SetShopkeeper), then waits 60 frames */
    SCRIPT_OP_SHOP_SPEAKER = 0x47,
    SCRIPT_OP_ENTER_NAME = 0x48,       /* shop: the keyboard for the player's name */
    SCRIPT_OP_BLOCK_KEYS = 0x49,       /* [blocked]: the buttons */
    SCRIPT_OP_END = 0x4A,
    SCRIPT_OP_NOP = 0x4B
};

/* SCRIPT_OP_HAND's operand: the pointing hand (EventProc.control120, its
 * layout gEventHandLayout and the pictures of Hand.NCGR). */
enum ScriptHandCommand {
    SCRIPT_HAND_SHOW = 0,
    SCRIPT_HAND_HIDE = 1,
    SCRIPT_HAND_UP = 2,                /* frame 0: the pen off the screen */
    SCRIPT_HAND_DOWN = 3,              /* frame 1: touching */
    SCRIPT_HAND_TAP = 4,               /* down for 8 frames, then up */
    SCRIPT_HAND_STOP = 5,              /* stops the animation */
    SCRIPT_HAND_FOLLOW_PEN = 6,        /* on: the hand follows the pen being played back */
    SCRIPT_HAND_FOLLOW_OFF = 7,
    SCRIPT_HAND_SHOW_PENNY = 8,        /* shown up, with the tiles of one of three hands */
    SCRIPT_HAND_SHOW_WARIO = 9,
    SCRIPT_HAND_SHOW_PLAYER = 10       /* frame 2 */
};
#define SCRIPT_HAND_TAP_FRAMES 8

/* SCRIPT_OP_EDITOR_PANEL's operand. 2-4 work on every screen (the panel
 * slides for 16 frames), 5-10 only in the music editor. */
enum ScriptPanelCommand {
    SCRIPT_PANEL_SLOT_18 = 0,          /* scene virtual slot 18 */
    SCRIPT_PANEL_SLOT_19 = 1,          /* scene virtual slot 19 */
    SCRIPT_PANEL_SLOT_21 = 2,          /* scene virtual slot 21 */
    SCRIPT_PANEL_OPEN_FLAG = 3,        /* sets SceneBase.unknown24C4 */
    SCRIPT_PANEL_CLOSED_FLAG = 4,      /* clears it */
    SCRIPT_PANEL_BUTTON_ON = 5,        /* SetSoundPanelButtonState */
    SCRIPT_PANEL_BUTTON_OFF = 6,
    SCRIPT_PANEL_BUTTON_FREE = 7,      /* SetSoundEditorFlagAndControlVisibility 0 */
    SCRIPT_PANEL_BUTTON_HIDDEN = 8,    /* ... 1 */
    SCRIPT_PANEL_BUTTON_FREE_NOW = 9,  /* the same without the slide */
    SCRIPT_PANEL_BUTTON_HIDDEN_NOW = 10
};

/* EventProcSlot.flags (SCRIPT_OP_HOLD_CONTROL, SCRIPT_OP_SLOT_FLAGS). */
typedef struct EventSlotBits {
    unsigned char locked : 1;          /* bit 0: the control does not react itself */
    unsigned char stopPulse : 1;       /* bit 1: its flashing ends when it is used */
    unsigned char keep : 1;            /* bit 2: releasing the slot does nothing */
    unsigned char withParent : 1;      /* bit 3: its parent is locked and released with it */
    unsigned char slideOnto : 1;       /* bit 4: sliding the pen onto it counts as use too */
    unsigned char onRelease : 1;       /* bit 5: it counts as used on the release, else on the press */
    unsigned char bits6 : 2;
} EventSlotBits;

/* RTTI type infos of the classes the commands cast the scene to with
 * __dynamic_cast(object, &gTypeInfoCDisplayObject, &..., -1). */
#define gTypeInfoCDisplayObject target_020c0544  /* 14CDisplayObject */
#define gTypeInfoIMenuBase target_020c165c       /* 9IMenuBase: SceneBase */
#define gTypeInfoCTutorialBalloon target_020c213c /* 16CTutorialBalloon */
#define gTypeInfoCGTHome target_020c2798         /* 7CGTHome: ov012, the game maker */
#define gTypeInfoCGTCEditor target_020c27b0      /* 10CGTCEditor: ov019 MicrogameEditor */
#define gTypeInfoCGTSEditor target_020c27c8      /* 10CGTSEditor: ov018 NoteEditor */
#define gTypeInfoCGTOEditor target_020c27e0      /* 10CGTOEditor: ov017, the object editor */
#define gTypeInfoCGTGEditor target_020c27f8      /* 10CGTGEditor: ov017 GraphicsEditor */
#define gTypeInfoCEvent target_020c2810          /* 6CEvent: EventScene below */
#define gTypeInfoCShop target_020c2828           /* 5CShop: ov002 ShopScene */
#define gTypeInfoCRTEditor target_020c2840       /* 9CRTEditor: ov018 ArrangementScene */
#define DYNAMIC_CAST_NO_HINT (-1)      /* __dynamic_cast's last argument */

/* ---- The tutorial stage (CEvent) -------------------------------------------
 * SCENE_MODE_TUTORIAL (29): the stage where Penny and Wario explain, with
 * pictures (objects) that the speech itself moves: the message tags 19-21
 * of the tutorial balloon call HandleEventMessageTag.
 * Graphics Menu/EP/Event*. Built by ConstructEventScene (0x0204d474),
 * vtables 020c2afc, 020c2b5c (control) and 020c2bcc (virtual base). */
#define EVENT_SPRITES 100
#define EVENT_OBJECTS 91               /* 0x5B */
#define EVENT_OBJECT_SPRITES 3
#define EVENT_ALL_OBJECTS 0x7F         /* message tag 19's object number for all of them */

/* EventObject.sprites. */
enum EventObjectSprite {
    EVENT_SPRITE_SHADE = 0,            /* objects 0-2 only; its own picture set */
    EVENT_SPRITE_PICTURE = 1,
    EVENT_SPRITE_EFFECT = 2            /* played once when the object appears or leaves */
};

/* A picture on the stage (C++ class CEvent::CEventObj, vtable 020c29cc). */
typedef struct EventObject {
    void *vtable;
    /* 0x04 when set, sprites[0] shows frame 1 whatever `frame` is
     * (DrawEventObjectFrame). */
    unsigned char marked;
    unsigned char pad5[3];
    int animation;                     /* 0x08 0-2, an index into MenuLayout.animations */
    int frame;                         /* 0x0C 0-1 */
    MenuSprite *sprites[EVENT_OBJECT_SPRITES]; /* 0x10 enum EventObjectSprite; null when it has none */
} EventObject;
MENU_UI_CHECK(sizeof(EventObject) == 0x1C);
#define EVENT_OBJECT_ANIMATIONS 3
#define EVENT_OBJECT_FRAMES 2

/* ShowEventPicture's pictures: 1 Event, 2 Event01 (data_020b86c0);
 * any other number shows the empty stage. */
#define EVENT_STAGE_PICTURES 2

typedef struct EventScene {
    SceneBase base;
    SceneSpriteSet spriteSet;          /* 0x24C8 Event.NCER and Event.NANR */
    BgLayer promptFrame;               /* 0x24D8 MBaseWindow1.NSCR, the prompt window's frame */
    MenuList spriteList;               /* 0x24EC */
    MenuSprite sprites[EVENT_SPRITES]; /* 0x25C4 layouts gEventSpriteLayouts */
    MenuPromptSprite savingSprite;     /* 0xB584 shown while the progress is saved */
    MenuSprite hand;                   /* 0xB714 EventProc.control120 */
    MenuMask mask;                     /* 0xB884 */
    SceneFade fade;                    /* 0xBC74 */
    EventProc script;                  /* 0xBD50 */
    /* 0xC05C the lesson that follows the one that ended
     * (GetNextLessonFile), -1 none. */
    int nextLesson;
    EventObject objects[EVENT_OBJECTS]; /* 0xC060 */
    unsigned char task[0x24];          /* 0xCA54 the virtual base, Task (wwdiy/system.h) */
} EventScene;
MENU_UI_FIELD(EventScene, spriteSet, 0x24C8);
MENU_UI_FIELD(EventScene, promptFrame, 0x24D8);
MENU_UI_FIELD(EventScene, spriteList, 0x24EC);
MENU_UI_FIELD(EventScene, sprites, 0x25C4);
MENU_UI_FIELD(EventScene, savingSprite, 0xB584);
MENU_UI_FIELD(EventScene, hand, 0xB714);
MENU_UI_FIELD(EventScene, mask, 0xB884);
MENU_UI_FIELD(EventScene, fade, 0xBC74);
MENU_UI_FIELD(EventScene, script, 0xBD50);
MENU_UI_FIELD(EventScene, nextLesson, 0xC05C);
MENU_UI_FIELD(EventScene, objects, 0xC060);
MENU_UI_FIELD(EventScene, task, 0xCA54);
MENU_UI_CHECK(sizeof(EventScene) == 0xCA78);  /* SCENE_SIZE_TUTORIAL */

/* The tutorial stage's callbacks (gEventSceneCallbacks), in table order. */
#define gEventSceneCallbacks target_020c28d0
enum EventSceneCallback {
    EVENT_CB_STEP_SCRIPT_0 = 0,        /* 0204e800 StepEventScript (also 6, 11) */
    EVENT_CB_EFFECT_SHOWN = 1,         /* 0204eacc HideEventObjectEffect (also 2) */
    EVENT_CB_MESSAGE_TAG = 3,          /* 0204e9a8 HandleEventMessageTag: the balloon's callbackA4 */
    EVENT_CB_REQUEST_SCENE = 4,        /* 0204ed0c */
    EVENT_CB_SAVED = 5,                /* 0204eafc closes the saving window */
    EVENT_CB_STEP_SCRIPT_6 = 6,
    EVENT_CB_LEAVE = 7,                /* 0204ecfc FreeField10 (also 13) */
    EVENT_CB_REPLACE_SCENE = 8,        /* 0204ed20 */
    EVENT_CB_START_NEXT_LESSON = 9,    /* 0204ec60 StartNextLesson */
    EVENT_CB_FADE_AND_LEAVE = 10,      /* 0204eb08 */
    EVENT_CB_STEP_SCRIPT = 11,
    EVENT_CB_FADE_AND_REPEAT = 12,     /* 0204ebe8 */
    EVENT_CB_LEAVE_AFTER_FADE = 13,
    EVENT_CB_FADE_AND_CONTINUE = 14,   /* 0204eb70 */
    EVENT_CB_SAVE_PROGRESS = 15,       /* 0204e84c SaveLessonProgress */
    EVENT_CB_RESTART = 16              /* 0204eca4 UpdateControlCallbacks */
};

#endif
