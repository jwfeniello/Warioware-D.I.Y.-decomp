// Shared types for the microgame engine (ITCM) of WarioWare: D.I.Y.
//
// A microgame is loaded from its saved data (`game` below) into a
// MicrogameRuntime: up to 15 objects plus the decoded rule tables that drive
// them. Positions are 20.12 fixed point; the screen is 256 x 192.
//
// Layouts are checked at compile time, so a wrong field size fails the build
// instead of silently shifting offsets.
#ifndef WWDIY_MICROGAME_H
#define WWDIY_MICROGAME_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef u64 MaskRow;

// 64-bit values are 4-byte aligned on the DS (CodeWarrior); keep that layout
// when the engine is compiled natively (e.g. the PC player).
#ifndef __MWERKS__
#pragma pack(push, 4)
#endif

#define OFFSET_OF(type, field) ((int)&((type *)0)->field)
#define WWDIY_CHECK(name, condition) typedef char name[(condition) ? 1 : -1]

// Pixel coverage of one animation frame: 64 rows of 64 bits.
typedef struct ContactMask {
    MaskRow rows[64];
} ContactMask;

// Object motion (MicrogameObject.motion).
enum Motion {
    MOTION_STILL = 0,
    MOTION_ATTACHED = 1,    // follows `parent` at offsetX/offsetY
    MOTION_TRAVELLING = 2,  // moves towards targetX/targetY
    MOTION_WANDERING = 3,
    MOTION_FOLLOWING = 4,
    MOTION_LOCKED = 5       // ignores MoveObject actions
};

// The engine's random generator: a 64-bit linear congruential generator, or
// a fixed sequence (for replays and tests) when `sequence` is set.
typedef struct RandomState {
    u64 state, multiplier, increment;
    unsigned *sequence;
    int count, index;
} RandomState;

// Indexes into MicrogameObject.movementArgs.
enum MovementArg {
    MOVE_ROAM_STYLE = 0,         // enum RoamStyle (microgame_engine.h)
    MOVE_AVOID_OVERLAP = 1,
    MOVE_AREA_LEFT = 2,    // area the object moves in, whole pixels
    MOVE_AREA_TOP = 3,
    MOVE_AREA_RIGHT = 4,
    MOVE_AREA_BOTTOM = 5
};

// Positions are 20.12; objects parked off screen sit at this value.
#define OFF_SCREEN 0x10000000

// One microgame object (0x2a14 bytes).
typedef struct MicrogameObject {
    u8 active, tapped, reserved2, switchOn, previousSwitch, animationFlag,
        animationEnded, reserved7;
    int x, y;                      // 0x08: centre
    int offsetX, offsetY;          // 0x10: from the parent when attached
    int motion;                    // 0x18: enum Motion
    int speed;                     // 0x1c: index into the speed table
    int parent;                    // 0x20
    int targetX, targetY;          // 0x24: whole pixels
    int movementArgs[6];           // 0x2c: MoveInArea arguments (MOVE_*)
    u16 angle, reserved46;         // 0x44: 0x10000 = full turn
    int velocityX, velocityY;      // 0x48
    int index;                     // 0x50: object number (0-14)
    int art, playback, rate, frame, elapsed;  // 0x54
    u8 touching[6][6];             // 0x68: [rule][condition] contact now
    u8 touchStarted[6][6];         // 0x8c: contact began this tick
    // 0xb0: pixel margins of the art's contact mask (all frames), per art
    int contactRight[4], contactLeft[4], contactTop[4], contactBottom[4];
    ContactMask masks[4][5];       // 0xf0: [art][frame]; frame 4 is all frames ORed
    u16 hitFlags, reserved28f2;    // 0x28f0: cleared before each rule pass
    int randomDelay[6][6];         // 0x28f4: rolled delay per rule and condition
    u8 reserved2984[0x90];
} MicrogameObject;

WWDIY_CHECK(CheckObjectSize, sizeof(MicrogameObject) == 0x2a14);
WWDIY_CHECK(CheckObjectIndex, OFFSET_OF(MicrogameObject, index) == 0x50);
WWDIY_CHECK(CheckObjectFrame, OFFSET_OF(MicrogameObject, frame) == 0x60);
WWDIY_CHECK(CheckObjectTouching, OFFSET_OF(MicrogameObject, touching) == 0x68);
WWDIY_CHECK(CheckObjectBounds, OFFSET_OF(MicrogameObject, contactRight) == 0xb0);
WWDIY_CHECK(CheckObjectMasks, OFFSET_OF(MicrogameObject, masks) == 0xf0);
WWDIY_CHECK(CheckObjectHits, OFFSET_OF(MicrogameObject, hitFlags) == 0x28f0);
WWDIY_CHECK(CheckObjectDelay, OFFSET_OF(MicrogameObject, randomDelay) == 0x28f4);

// Rule condition kinds (RuleCondition.kind). A rule fires when all of its
// conditions hold; the list ends at the first CONDITION_NONE.
enum ConditionKind {
    CONDITION_NONE = 0,
    CONDITION_TOUCH = 1,         // mode 0: object tapped, 1: screen touched
    CONDITION_TIME = 2,          // mode 0: at beat args[1], 1: random beat
    CONDITION_CONTACT = 3,       // mode 0: contact starts, 1: while touching
    CONDITION_SWITCH = 4,        // args[0]: object, args[1]: switch test
    CONDITION_ANIMATION = 5,     // mode 0: art is args[1], 1: animation ended
    CONDITION_OUTCOME = 6,       // win/lose state of the microgame
    // Not a kind the editor makes: GetRuleDescriptionMessage (ov019) shows
    // " " for it, and the decoder clamps kinds to 0-6, so it would run as
    // CONDITION_OUTCOME.
    CONDITION_BLANK = 7
};
// Saved bit fields of a switch condition (DecodeMicrogameRulesAndInitializeObjects,
// StartEditorSwitchPreview): the object tested (args[0]) and the test
// (args[1], enum SwitchTest in microgame_engine.h).
#define SWITCH_CONDITION_OBJECT_BIT 12
#define SWITCH_CONDITION_OBJECT_WIDTH 4
#define SWITCH_CONDITION_TEST_BIT 16
#define SWITCH_CONDITION_TEST_WIDTH 8
// Saved bit field of a contact condition that becomes args[6] (enum
// ContactShape in microgame_engine.h): 0 another object, 1 a rectangle.
// GetRuleDescriptionMessage picks its message by it.
#define CONTACT_CONDITION_SHAPE_BIT 50
#define CONTACT_CONDITION_SHAPE_WIDTH 2

// A decoded rule condition: kind plus up to seven arguments; args[0] is the
// mode for most kinds. Contact
// conditions use args[1] = other object, args[2..5] = rectangle and
// args[6] = 0 for an object, 1 for a rectangle.
typedef struct RuleCondition {
    int kind;
    int args[7];
} RuleCondition;

// A decoded rule action: kind, mode plus up to ten arguments.
typedef struct RuleAction {
    int kind;
    int mode;
    int args[10];
} RuleAction;

// One win condition, unpacked from a game byte (kind in the low nibble,
// object in the high one). The game is won when every condition of any one
// group of six holds; a group whose first slot is empty never wins, so a game
// without win conditions cannot be won.
enum WinConditionKind {
    WIN_NONE = 0,
    WIN_SWITCH_ON = 1,   // `object` has its switch on
    WIN_SWITCH_OFF = 2,  // `object` has its switch off
    // A condition still being made in the ov019 editor: the object is chosen
    // but not the test ("When <object> switch ...", message 0x14018b, with a
    // balloon over the gap). EvaluateMicrogameWinConditions treats it like
    // WIN_NONE.
    WIN_UNSET = 3
};
typedef struct WinCondition {
    int kind, object;
} WinCondition;

// Sounds queued by actions, with the x position of their source. The count
// keeps rising and wraps around the eight slots.
typedef struct SoundQueue {
    int count, soundIds[8], x[8];
} SoundQueue;

#ifdef __cplusplus
// The screen that shows a running microgame: it reports touches and plays
// sounds and effects. The main display (vtable gMicrogameDisplayVtable, the
// MicrogameDisplay layout in microgame_engine.h) fills the slots with:
// 0 and 1 the destructors (DestructMicrogameDisplay, DeleteMicrogameDisplay),
// 2 InitMicrogameDisplay (loads its palettes and buffers), 3
// ResetMicrogameDisplay (resets the effects), 4 PrepareConfettiFall,
// 5 PauseMicrogameDisplay, 6 ResumeMicrogameDisplay, 7
// SetMicrogameDisplayTempo, 8 UpdateSceneFlashAndShake, 9
// DrawMicrogameDisplayBackground (draws the background), 10 DrawMicrogameDisplayObject,
// 11 SetMicrogameDisplayLayer, 12-14 IsTouchInPlayArea, GetMicrogameTouchX,
// GetMicrogameTouchY, 15 PlayMicrogameMusicStep, 16
// StopMicrogameDisplaySounds, 17 PlayMicrogameSound, 18
// StartMicrogameSceneEffect, 19 and 20 PlayMicrogameWonSound / 1182.
// The member names stay slotN where the meaning is unsure (player/host.cpp
// defines them).
struct Display {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    // Slot 7: probably sets the tempo. The main display's slot 7
    // (0x020338b8, SetMicrogameDisplayTempo) takes an int and gives every
    // particle widget (effect 2) a step of value * 0x1000 / 120 per frame.
    virtual void slot7();
    virtual void tick(int elapsed);  // slot 8: 0x1000 = one tick
    virtual void slot9();
    virtual void drawObject(int object, int art, int frame, int x, int y,
                            int switchOn);  // slot 10; art -1 hides it
    virtual void slot11();
    virtual int touched();           // slot 12: stylus is down
    virtual int touchX();
    virtual int touchY();
    virtual void update(int setting, int tempo, int flipX);  // slot 15
    virtual void timeout();          // slot 16: time ran out
    virtual void playSound(int sound, int x);
    virtual void effect(int kind, int tempo);  // slot 18
    virtual void won();
    virtual void lost();
};
#else
typedef struct Display Display;
#endif

// The state of a running microgame.
typedef struct MicrogameRuntime {
    u8 *game;                                // 0x00: loaded microgame data
    Display *display;                        // 0x04
    int clock[2];                            // 0x08: microgame timer
    u8 reserved10[4];
    int displaySetting;                      // 0x14: passed to Display::update
    u8 reserved18[8];
    u8 sendUpdates;                          // 0x20
    u8 reserved21[3];
    u8 untimed;                              // 0x24: no countdown; see microgame_engine.h
    u8 paused;                               // 0x25
    u8 wasFrozen;                            // 0x26: `frozen` at tick start
    u8 frozen;                               // 0x27: set by effect 3; rules stop
    u8 screenTouched;                        // 0x28
    u8 onceEffectPlayed;                     // 0x29
    u8 reserved2a[2];
    int time;                                // 0x2c: 20.12 ticks played
    int timeAfterResult;                     // 0x30
    int tickRemainder;                       // 0x34: 20.12, steps at 0x1000
    u8 reserved38[4];
    int tempo;                               // 0x3c: beats per minute
    u8 won, lost;                            // 0x40: final result
    u8 wonThisTick, lostThisTick;            // 0x42: Display::won/lost due
    u8 flipX, flipY;                         // 0x44
    u8 reserved46[2];
    int beat, firstBeat;                     // 0x48
    MicrogameObject objects[15];             // 0x50
    u16 ruleFlags[15];                       // 0x2777c: one bit per object
    u8 reserved2779a[2];
    RandomState random;                      // 0x2779c
    SoundQueue sounds;                       // 0x277c0
    RuleCondition conditions[15][6][6];      // 0x27804: [object][rule][slot]
    RuleAction actions[15][6][6];            // 0x2bb84: [object][rule][slot]
    WinCondition winConditions[6][6];        // 0x320c4: [group][slot]
} MicrogameRuntime;

WWDIY_CHECK(CheckRuntimeTime, OFFSET_OF(MicrogameRuntime, time) == 0x2c);
WWDIY_CHECK(CheckRuntimeTempo, OFFSET_OF(MicrogameRuntime, tempo) == 0x3c);
WWDIY_CHECK(CheckRuntimeWon, OFFSET_OF(MicrogameRuntime, won) == 0x40);
WWDIY_CHECK(CheckRuntimeBeat, OFFSET_OF(MicrogameRuntime, beat) == 0x48);
WWDIY_CHECK(CheckRuntimeFlags, OFFSET_OF(MicrogameRuntime, ruleFlags) == 0x2777c);
WWDIY_CHECK(CheckRuntimeObjects, OFFSET_OF(MicrogameRuntime, objects) == 0x50);
WWDIY_CHECK(CheckRuntimeRandom, OFFSET_OF(MicrogameRuntime, random) == 0x2779c);
WWDIY_CHECK(CheckRuntimeSounds, OFFSET_OF(MicrogameRuntime, sounds) == 0x277c0);
WWDIY_CHECK(CheckRuntimeConditions, OFFSET_OF(MicrogameRuntime, conditions) == 0x27804);
WWDIY_CHECK(CheckRuntimeActions, OFFSET_OF(MicrogameRuntime, actions) == 0x2bb84);
WWDIY_CHECK(CheckRuntimeWinConditions, OFFSET_OF(MicrogameRuntime, winConditions) == 0x320c4);

// Saved microgame data. Each of the 15 objects owns 720 bytes of rules: six
// rules of 120 bytes. A rule packs six conditions (8 bytes each) and then six
// actions (12 bytes each) as little-endian bit fields. Rule 0 has no
// conditions and holds the object's starting animation and position.
#define GAME_TIMER_SETTING 0xb95a      // microgame length
#define GAME_RULES 0xbb89
#define GAME_RULES_PER_OBJECT 720
#define GAME_RULE_SIZE 120
#define GAME_CONDITION_SIZE 8
#define GAME_ACTION_SIZE 12
#define GAME_WIN_CONDITIONS 0xe5b9  // 6 groups of 6 bytes
#define GAME_LENGTH_SETTING 0xe605     // 0 short, 1 long
// The command shown before the game starts, such as "Dodge!".
#define GAME_COMMAND 0xe5dd
#define GAME_COMMAND_BYTES 25
// The object order: 15 object numbers, front first. GetObjectInOrder
// reads it for the draw layers; CopyMicrogameObjectRules and
// StoreObjectRule shift it down and put a new object first,
// ClearObjectRule takes one out. RebuildObjectOrder keeps the inverse,
// each object's place in the list, at GAME_OBJECT_RANK.
#define GAME_OBJECT_ORDER 0xe5f6
#define GAME_OBJECT_RANK 0xe606        // 15 bytes, per object
// Nonzero locks every rule part in the editor: the ov019 lock checks
// (0x022063dc, 0x02206430, ...) report locked when it is set and the
// editor mode is not 0 or 1.
#define GAME_LOCKED 0xe615
// The same bytes from GAME_RULES on: the game's AI, which the code handles as
// an object of its own (it keeps a pointer to it and adds these offsets).
typedef struct GameProgram {
    u8 rules[15][GAME_RULES_PER_OBJECT];
    u8 winConditions[6][6];              // 0x2a30
    u8 command[GAME_COMMAND_BYTES];      // 0x2a54
    u8 objectOrder[15];                  // 0x2a6d
    u8 length;                           // 0x2a7c: GAME_LENGTH_SETTING
    u8 objectRank[15];                   // 0x2a7d
    u8 locked;                           // 0x2a8c
} GameProgram;

WWDIY_CHECK(CheckProgramWins, GAME_RULES + OFFSET_OF(GameProgram, winConditions) == GAME_WIN_CONDITIONS);
WWDIY_CHECK(CheckProgramCommand, GAME_RULES + OFFSET_OF(GameProgram, command) == GAME_COMMAND);
WWDIY_CHECK(CheckProgramOrder, GAME_RULES + OFFSET_OF(GameProgram, objectOrder) == GAME_OBJECT_ORDER);
WWDIY_CHECK(CheckProgramLength, GAME_RULES + OFFSET_OF(GameProgram, length) == GAME_LENGTH_SETTING);
WWDIY_CHECK(CheckProgramRank, GAME_RULES + OFFSET_OF(GameProgram, objectRank) == GAME_OBJECT_RANK);
WWDIY_CHECK(CheckProgramLocked, GAME_RULES + OFFSET_OF(GameProgram, locked) == GAME_LOCKED);
// Bit fields of rule 0, action 1 (the start position), as ReadRuleBits reads
// them in IsObjectFollowChainClear: the placement (1 = attached to the
// parent; RuleAction.mode once decoded) and the parent object (args[2]).
#define START_PLACEMENT_BIT 4
#define START_PLACEMENT_WIDTH 3
#define START_PLACEMENT_ATTACHED 1
#define START_PARENT_BIT 13
#define START_PARENT_WIDTH 4
// The rest of rule 0 as DecodeMicrogameRulesAndInitializeObjects reads it.
// Action 0 is an animation action (kind 4): the start art (bits 12-19),
// playback (bits 20-27; the ov019 editor calls it the option) and rate
// (bits 28-35). Action 1 is kind 7 (start position): x and y are signed
// 10-bit fields at bits 17 and 27 (whole pixels).
#define START_ART_BIT 12
#define START_PLAYBACK_BIT 20
#define START_RATE_BIT 28
#define START_ANIMATION_WIDTH 8
#define START_X_BIT 17
#define START_Y_BIT 27
#define START_POSITION_WIDTH 10

// The lesson state of a condition or action: a 2-bit field at bits 52-53 of
// a condition and 68-69 of an action. 0 for an ordinary entry. A lesson
// template sets 1, which disables the entry: the decoder ends the condition
// list there and skips the action (rules 1-5). When the player makes the
// item in a lesson, the ov019 editor (OpenEditorModePanel) rewrites 1 to 2.
// RemoveRuleCondition and RemoveRuleAction do not delete an entry whose state
// is nonzero; they set it back to 1.
#define RULE_CONDITION_LOCK_BIT 52
#define RULE_ACTION_LOCK_BIT 68
#define RULE_LOCK_WIDTH 2
#define RULE_LOCK_NONE 0
#define RULE_LOCK_DISABLED 1
#define RULE_LOCK_OPEN 2
// The kind of every condition, action and win condition: bits 0-3.
#define RULE_KIND_BIT 0
#define RULE_KIND_WIDTH 4

// More of the saved microgame, a 0x10000-byte creation whose first 0x100
// bytes are a CreationHeader (wwdiy/save.h).
#define GAME_SIZE 0x10000              // AreGamesEqual, InitMicrogameArchive
// The background: 192 x 128 pixels in 4-bit 8x8 tiles, 24 tiles a row. Pixel
// 0 is empty (0x0202c934 draws it as colour 0xe); HasBackgroundPixels counts
// every word other than 0 and 0xeeeeeeee as drawn.
#define GAME_BACKGROUND 0x100
#define GAME_BACKGROUND_WORDS 0xc00
// 1 while the game has no background: ClearGameBackground (a new game, or the
// background deleted) sets it, StartGameBackground (opening the paint screen)
// and CopyGameBackground clear it. HasBackgroundPixels tells a background
// painted blank from none by it.
#define GAME_NO_BACKGROUND 0x3101
// The art blocks: 256 blocks of 16 x 16 4-bit pixels (0x80 bytes). A frame of
// an object is GetObjectFrameTileCount = (size + 1)^2 consecutive blocks from
// SavedArt.frameTiles[frame] (CopyObjectFrameTiles, FindEndOfObjectTiles).
#define GAME_ART_BLOCKS 0x3104
#define GAME_ART_BLOCK_SIZE 0x80
#define GAME_ART_BLOCK_COUNT 256
// SavedObject[15] (below). The per-object lock bytes of the graphics editor
// follow at 0xb8fc (docs/graphics_editor.md).
#define GAME_OBJECT_RECORDS 0xb104
#define GAME_OBJECT_RECORD_SIZE 0x88
// Nonzero probably allows win-condition edits in a lesson: IsWinConditionsLocked
// (ov019) reports the feature locked in a lesson while it is 0, and
// PrepareLessonTemplateRules sets it for the win-condition lessons (8, 16,
// 24, 32), which also clear every win condition.
#define GAME_LESSON_WIN_EDIT 0xe619
// Editing statistics, five words (docs/microgame_editor.md): [0]-[2] count
// the frames spent in the graphics, music and microgame editors (capped at
// 648000, 216000 and 648000), the halfword at +0xe counts preview plays
// (capped at 800).
#define GAME_EDIT_STATS 0xea6c
// The thumbnail: 96 x 64 pixels, 12 x 8 4-bit tiles (BuildGamePreviewTiles
// draws the start state at half size and copies the canvas here).
#define GAME_PREVIEW 0xea80
#define GAME_PREVIEW_SIZE 0xc00
#define GAME_PREVIEW_WIDTH_TILES 12
#define GAME_PREVIEW_HEIGHT_TILES 8
// One byte per part of a job's game (GAME_PARTS), 1 while the part is
// unpainted: InitMicrogameArchive sets them to 1, 0x0202ed64 clears one when
// the part is first painted, 0x020307e8 sets it again after a delete and
// 0x02030b08 tests it (ov015, the graphics job editor).
#define GAME_PART_UNPAINTED 0xf680
#define GAME_PARTS 5

// The packed rule tables as stored at GAME_RULES. Conditions and actions are
// little-endian bit fields read with ReadRuleBits: bits 0-3 hold the kind
// (ConditionKind / ActionKind) and the rest depend on it; see
// DecodeMicrogameRulesAndInitializeObjects for every field. A 2-bit field set
// to 1 disables an entry: bits 52-53 of a condition, bits 68-69 of an action.
typedef struct SavedCondition {
    u8 bits[GAME_CONDITION_SIZE];
} SavedCondition;
typedef struct SavedAction {
    u8 bits[GAME_ACTION_SIZE];
} SavedAction;
typedef struct SavedRule {
    SavedCondition conditions[6];  // empty in rule 0
    SavedAction actions[6];
} SavedRule;
typedef struct SavedObjectRules {
    SavedRule rules[6];
} SavedObjectRules;
typedef struct SavedWinCondition {
    u8 bits;                       // kind in the low nibble, object in the high
} SavedWinCondition;
typedef struct SavedWinConditionGroup {
    SavedWinCondition conditions[6];
} SavedWinConditionGroup;
typedef struct SavedRules {
    SavedObjectRules objects[15];
    SavedWinConditionGroup winConditions[6];
} SavedRules;

WWDIY_CHECK(CheckSavedRuleSize, sizeof(SavedRule) == GAME_RULE_SIZE);
WWDIY_CHECK(CheckSavedObjectSize, sizeof(SavedObjectRules) == GAME_RULES_PER_OBJECT);
WWDIY_CHECK(CheckSavedWinOffset, GAME_RULES + OFFSET_OF(SavedRules, winConditions) == GAME_WIN_CONDITIONS);

// One art (animation) of a saved object. Starts at byte 0x15 of the object
// record; GetSavedArtRate and GetSavedArtFrameCount (0x0202e5f0,
// 0x0202e664) read its first two bytes.
typedef struct SavedArt {
    u8 rate;           // index into the frame-time tables (gAnimationFrameTimes, gDisplayFrameTimes)
    u8 frameCount;     // 0-4; 0 = art not drawn
    u8 frameTiles[4];  // first GAME_ART_BLOCKS block of each frame (GetSavedArtFrameBlock)
    u8 name[18];       // the art's name, "ART" + A-D by default (GetObjectArtName)
    u8 reserved18[4];
} SavedArt;

// One object of a saved microgame (GAME_OBJECT_RECORDS + object * 0x88).
typedef struct SavedObject {
    u8 size;           // 0x00: art is (size + 1) * 16 pixels square (GetObjectSize)
    u8 used;           // 0x01: IsObjectSlotUsed; DeleteObjectArt clears it
    // 0x02: the object's name, a UTF-8 string: IsMicrogameObjectNameTaken
    // compares it with strcmp. The name copiers (CopyNameWithCyclingSuffix)
    // copy 19 bytes, probably this field.
    u8 name[19];
    SavedArt arts[4];  // 0x15
    // 0x85: where the art stands over the background in the graphics editor
    // (ov017), as signed offsets in pixels from the stage's centre (96, 64).
    // The AI editor (ov019) offers it as the object's first start position.
    u8 stageOffsetX;
    u8 stageOffsetY;
    u8 reserved87;
} SavedObject;

WWDIY_CHECK(CheckSavedArtSize, sizeof(SavedArt) == 0x1c);
WWDIY_CHECK(CheckSavedObjectName, OFFSET_OF(SavedObject, name) == 0x02);
WWDIY_CHECK(CheckSavedObjectArts, OFFSET_OF(SavedObject, arts) == 0x15);
WWDIY_CHECK(CheckSavedObjectStageOffset, OFFSET_OF(SavedObject, stageOffsetX) == 0x85);
WWDIY_CHECK(CheckSavedObjectSize, sizeof(SavedObject) == GAME_OBJECT_RECORD_SIZE);
WWDIY_CHECK(CheckArtBlocksEnd, GAME_ART_BLOCKS + GAME_ART_BLOCK_COUNT * GAME_ART_BLOCK_SIZE == GAME_OBJECT_RECORDS);
WWDIY_CHECK(CheckBackgroundEnd, GAME_BACKGROUND + GAME_BACKGROUND_WORDS * 4 == 0x3100);
WWDIY_CHECK(CheckPreviewEnd, GAME_PREVIEW + GAME_PREVIEW_SIZE == GAME_PART_UNPAINTED);

#ifndef __MWERKS__
#pragma pack(pop)
#endif
#endif
