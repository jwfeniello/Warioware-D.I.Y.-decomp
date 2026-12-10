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
typedef unsigned long long MaskRow;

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
    int movementArgs[6];           // 0x2c: MoveInArea arguments
    u16 angle, reserved46;         // 0x44: 0x10000 = full turn
    int velocityX, velocityY;      // 0x48
    int index;                     // 0x50: object number (0-14)
    int art, playback, rate, frame, elapsed;  // 0x54
    u8 animationTiming[0x88];
    ContactMask masks[4][5];       // 0xf0: [art][frame]; frame 4 is all frames ORed
    u8 reserved28f0[4];
    int randomDelay[6][6];         // 0x28f4: rolled delay per rule and condition
    u8 reserved2984[0x90];
} MicrogameObject;

WWDIY_CHECK(CheckObjectSize, sizeof(MicrogameObject) == 0x2a14);
WWDIY_CHECK(CheckObjectIndex, OFFSET_OF(MicrogameObject, index) == 0x50);
WWDIY_CHECK(CheckObjectFrame, OFFSET_OF(MicrogameObject, frame) == 0x60);
WWDIY_CHECK(CheckObjectMasks, OFFSET_OF(MicrogameObject, masks) == 0xf0);
WWDIY_CHECK(CheckObjectDelay, OFFSET_OF(MicrogameObject, randomDelay) == 0x28f4);

// A decoded rule condition: kind plus up to seven arguments.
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

// Six (low, high) pairs per group, unpacked from game bytes 0xe5b9-0xe5dc.
typedef struct NibblePair {
    int low, high;
} NibblePair;

// Sounds queued by actions, with the x position of their source. The count
// keeps rising and wraps around the eight slots.
typedef struct SoundQueue {
    int count, soundIds[8], x[8];
} SoundQueue;

#ifdef __cplusplus
// The screen object that plays microgame effects; only the slot used by the
// engine is named.
struct Display {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void effect(int kind, int argument);  // slot 18
};
#else
typedef struct Display Display;
#endif

// The state of a running microgame.
typedef struct MicrogameRuntime {
    u8 *game;                                // 0x00: loaded microgame data
    Display *display;                        // 0x04
    int clock[2];                            // 0x08: microgame timer
    u8 reserved10[0x17];
    u8 effectShown;                          // 0x27
    u8 reserved28;
    u8 onceEffectPlayed;                     // 0x29
    u8 reserved2a[0x12];
    int effectArgument;                      // 0x3c
    u8 won, lost, reserved42, loseRequested; // 0x40
    u8 reserved44[0x0c];
    MicrogameObject objects[15];             // 0x50
    u8 reserved2777c[0x20];
    u8 random[0x24];                         // 0x2779c: random generator state
    SoundQueue sounds;                       // 0x277c0
    RuleCondition conditions[15][6][6];      // 0x27804: [object][rule][slot]
    RuleAction actions[15][6][6];            // 0x2bb84: [object][rule][slot]
    NibblePair pairs[6][6];                  // 0x320c4
} MicrogameRuntime;

WWDIY_CHECK(CheckRuntimeWon, OFFSET_OF(MicrogameRuntime, won) == 0x40);
WWDIY_CHECK(CheckRuntimeObjects, OFFSET_OF(MicrogameRuntime, objects) == 0x50);
WWDIY_CHECK(CheckRuntimeRandom, OFFSET_OF(MicrogameRuntime, random) == 0x2779c);
WWDIY_CHECK(CheckRuntimeSounds, OFFSET_OF(MicrogameRuntime, sounds) == 0x277c0);
WWDIY_CHECK(CheckRuntimeConditions, OFFSET_OF(MicrogameRuntime, conditions) == 0x27804);
WWDIY_CHECK(CheckRuntimeActions, OFFSET_OF(MicrogameRuntime, actions) == 0x2bb84);
WWDIY_CHECK(CheckRuntimePairs, OFFSET_OF(MicrogameRuntime, pairs) == 0x320c4);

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
#define GAME_PAIRS 0xe5b9
#define GAME_LENGTH_SETTING 0xe605     // 0 short, 1 long

#endif
