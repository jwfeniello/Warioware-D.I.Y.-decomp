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
    MOVE_MODE = 0,         // movement pattern within the area
    MOVE_STYLE = 1,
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
    CONDITION_OUTCOME = 6        // win/lose state of the microgame
};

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
// group of six holds; a group whose first slot is empty never wins.
enum WinConditionKind {
    WIN_NONE = 0,
    WIN_SWITCH_ON = 1,   // `object` has its switch on
    WIN_SWITCH_OFF = 2   // `object` has its switch off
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
// sounds and effects. Unnamed slots are not used by the engine.
struct Display {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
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

#ifndef __MWERKS__
#pragma pack(pop)
#endif
#endif
