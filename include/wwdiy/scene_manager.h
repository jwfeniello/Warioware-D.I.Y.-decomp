/* The game's scene factory, the scene modes, the overlays of each mode, the
 * application object and its main loop, the lid (sleep) handling and the
 * scene heap (main 0x0202695c-0x02028050). Field notes: docs/engine.md
 * (from the core notes, "Scene manager").
 *
 * The scene manager itself (SceneManager, the stack of scene modes) is in
 * wwdiy/system.h. It asks its factory for the scene of a mode: the factory
 * is CGameSceneFactory (RTTI string at 0x020c0bec; base ISceneFactory), a
 * 4-byte object holding only its vtable (vtable_CGameSceneFactory):
 *   slot 0 CreateScene (0x02026e10)          load the overlays, build the scene
 *   slot 1 LeaveSceneMode (0x020273c0) a scene left: mode 7 runs
 *          ov005's 0x021e0aa8 first, then slot 2
 *   slot 2 UnloadSceneOverlays (0x0202740c)  a scene was suspended
 *   slot 3 0x020273f0                         a scene comes back
 * CreateSceneManager (0x02027ff8) builds the factory and the manager.
 *
 * The application object is CGameApp (RTTI string at 0x020c0ba4,
 * ConstructGameApp 0x02027bb8, vtable gGameAppVtable). RunSceneLoop
 * (0x02027d34) runs it forever: the soft reset, its update and draw, then
 * after the VBlank the display, DMA, palette, BG, OAM, key, wireless, lid,
 * touch and sound services.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. SCENE_MANAGER_FIELD checks each named field's
 * offset when a source includes this header. C and C++ compatible, plain C
 * types only; it includes wwdiy/system.h. */
#ifndef WWDIY_SCENE_MANAGER_H
#define WWDIY_SCENE_MANAGER_H
#include "wwdiy/system.h"

#define SCENE_MANAGER_CAT2(a, b) a##b
#define SCENE_MANAGER_CAT(a, b) SCENE_MANAGER_CAT2(a, b)
#define SCENE_MANAGER_FIELD(type, field, offset) \
    typedef char SCENE_MANAGER_CAT(scene_manager_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define SCENE_MANAGER_CHECK(condition) \
    typedef char SCENE_MANAGER_CAT(scene_manager_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Scene modes -------------------------------------------------------
 * The mode numbers of SceneManager (nextMode, modes[], previousMode) and
 * CreateScene. docs/game_menus.md "Scene modes" has the screens. */
enum SceneMode {
    SCENE_MODE_BOOT = 0,               /* main ConstructBootScene, 0x5C bytes; probably CBoot (RTTI 0x020c0d30) */
    SCENE_MODE_TITLE = 1,              /* ov000 CTitle */
    SCENE_MODE_MAIN_MENU = 2,          /* ov001 CMainMenu */
    SCENE_MODE_MAKERMATIC = 3,         /* ov008 CStudio, Super MakerMatic 21 */
    SCENE_MODE_SHOP = 4,               /* ov002 + ov029 CShop */
    SCENE_MODE_DIY_STUDIO = 5,         /* ov003 CHouse */
    SCENE_MODE_COMPANY = 6,            /* ov004 CCompany, WarioWare, Inc. */
    SCENE_MODE_CENTER = 7,             /* ov005 CCenter (+ ov030, the network libraries) */
    SCENE_MODE_CENTER_8 = 8,           /* a 0x5C-byte object with ov005's vtables; no overlay of its own */
    SCENE_MODE_FACTORY = 9,            /* ov006 CFactory */
    SCENE_MODE_GAME_MAKER = 10,        /* ov012 game maker home */
    SCENE_MODE_PAINT = 11,             /* ov017 paint screen (graphics editor) */
    SCENE_MODE_GAME_MUSIC = 12,        /* ov018 music editor on a game's song */
    SCENE_MODE_MICROGAME_EDITOR = 13,  /* ov019 assembly */
    SCENE_MODE_OBJECT_EDITOR = 14,     /* ov017 object screen (graphics editor) */
    SCENE_MODE_JOB_EDITOR = 15,        /* ov015 CGTBeit */
    SCENE_MODE_RECORD_MAKER = 16,      /* ov013 CRTHome */
    SCENE_MODE_RECORD_MUSIC = 17,      /* ov018 music editor on a record */
    SCENE_MODE_COMIC_MAKER = 18,       /* ov014 CMTHome */
    SCENE_MODE_PLAY = 19,              /* ov020 + ov026 CGPTv */
    SCENE_MODE_PLAY_MONA = 20,         /* ov020 + ov021 CGPMn, shop stage 0 */
    SCENE_MODE_PLAY_JIMMY = 21,        /* ov020 + ov022 CGPJm, stage 1 */
    SCENE_MODE_PLAY_ASHLEY = 22,       /* ov020 + ov023 CGPAs, stage 2 */
    SCENE_MODE_PLAY_ORBULON = 23,      /* ov020 + ov024 CGPOb, stage 3 */
    SCENE_MODE_PLAY_NINE_VOLT = 24,    /* ov020 + ov025 CGPNv, stage 4 */
    SCENE_MODE_RECORD_DJ = 25,         /* ov027 CRPlay */
    SCENE_MODE_RECORD_ROOM = 26,       /* ov007 CRRoom */
    SCENE_MODE_COMIC_PLAYER = 27,      /* ov028 CMPlay */
    SCENE_MODE_SHIP = 28,              /* ov016 + ov029 CShip */
    SCENE_MODE_TUTORIAL = 29,          /* main ConstructEventScene (0x0204d474) */
    SCENE_MODE_MESSAGE_BOARD = 30,     /* ov009 CBrowser */
    SCENE_MODE_DIY_DATA = 31,          /* ov010 COData */
    SCENE_MODE_STAFF_ROLL = 32         /* ov011 CStaff */
};

/* Bytes CreateScene allocates for the scene of each mode. */
#define SCENE_SIZE_BOOT 0x5C
#define SCENE_SIZE_TITLE 0x9860
#define SCENE_SIZE_MAIN_MENU 0x44C8
#define SCENE_SIZE_MAKERMATIC 0x3B1C0
#define SCENE_SIZE_SHOP 0x2EA88
#define SCENE_SIZE_DIY_STUDIO 0x4C8C
#define SCENE_SIZE_COMPANY 0x23EC8
#define SCENE_SIZE_CENTER 0x4BBC0
#define SCENE_SIZE_CENTER_8 0x5C
#define SCENE_SIZE_FACTORY 0x11C14
#define SCENE_SIZE_GAME_MAKER 0x29ED0
#define SCENE_SIZE_PAINT 0x23E80
#define SCENE_SIZE_GAME_MUSIC 0x3056C
#define SCENE_SIZE_MICROGAME_EDITOR 0x5FF00
#define SCENE_SIZE_OBJECT_EDITOR 0x1B254
#define SCENE_SIZE_JOB_EDITOR 0x21ACC
#define SCENE_SIZE_RECORD_MAKER 0x18670
#define SCENE_SIZE_RECORD_MUSIC 0x22480
#define SCENE_SIZE_COMIC_MAKER 0x12990
#define SCENE_SIZE_PLAY 0x43E8C
#define SCENE_SIZE_PLAY_MONA 0x461D4
#define SCENE_SIZE_PLAY_JIMMY 0x44474
#define SCENE_SIZE_PLAY_ASHLEY 0x46090
#define SCENE_SIZE_PLAY_ORBULON 0x4632C
#define SCENE_SIZE_PLAY_NINE_VOLT 0x45020
#define SCENE_SIZE_RECORD_DJ 0xD200
#define SCENE_SIZE_RECORD_ROOM 0x19078
#define SCENE_SIZE_COMIC_PLAYER 0x3290
#define SCENE_SIZE_SHIP 0x17D64
#define SCENE_SIZE_TUTORIAL 0xCA78
#define SCENE_SIZE_MESSAGE_BOARD 0x112DC
#define SCENE_SIZE_DIY_DATA 0x274B8
#define SCENE_SIZE_STAFF_ROLL 0x150F4

/* The scene of SCENE_MODE_CENTER_8 as CreateScene builds it in place: the
 * minimal scene object (wwdiy/system.h SCENE_OBJECT_*_OFFSET) with its
 * Task as a virtual base at 0x38. */
typedef struct SceneObjectBase {
    void *vtable;
    unsigned char pad4[0x10 - 0x4];
    SceneManager *manager;         /* 0x10 SCENE_OBJECT_MANAGER_OFFSET */
    int mode;                      /* 0x14 SCENE_OBJECT_MODE_OFFSET */
    int parameters[SCENE_PARAMETERS]; /* 0x18 SCENE_OBJECT_PARAMETERS_OFFSET */
    Task task;                     /* 0x38 the virtual base */
} SceneObjectBase;
SCENE_MANAGER_FIELD(SceneObjectBase, manager, 0x10);
SCENE_MANAGER_FIELD(SceneObjectBase, parameters, 0x18);
SCENE_MANAGER_FIELD(SceneObjectBase, task, 0x38);
SCENE_MANAGER_CHECK(sizeof(SceneObjectBase) == SCENE_SIZE_CENTER_8);

/* CGameSceneFactory: only a vtable (see the top of this file). system.h
 * declares the tag. */
struct SceneFactory {
    const void *vtable;            /* vtable_CGameSceneFactory */
};
SCENE_MANAGER_CHECK(sizeof(struct SceneFactory) == 4);
#define SCENE_MANAGER_SIZE 0xA8    /* sizeof(SceneManager), AttachSceneResource's allocation */

/* ---- Overlays ----------------------------------------------------------
 * NitroSDK's FS_OVERLAY_ID(name) is the address of the linker symbol
 * SDK_OVERLAY_<name>_ID, so the retail code loads each overlay number as a
 * relocated address. The build links those symbols as target_000000NN;
 * these names keep the relocations. Which overlays each mode loads:
 *   1 ov000, 2 ov001, 3 ov008, 4 ov002 + ov029, 5 ov003, 6 ov004,
 *   7 ov005 (+ ov030), 9 ov006, 10 ov012, 11 and 14 ov017, 12 and 17
 *   ov018, 13 ov019, 15 ov015, 16 ov013, 18 ov014, 19 ov020 + ov026,
 *   20-24 ov020 + ov021-ov025, 25 ov027, 26 ov007, 27 ov028,
 *   28 ov016 + ov029, 30 ov009, 31 ov010, 32 ov011; 0, 8 and 29 none. */
#define SDK_OVERLAY_ov000_ID target_00000000
#define SDK_OVERLAY_ov001_ID target_00000001
#define SDK_OVERLAY_ov002_ID target_00000002
#define SDK_OVERLAY_ov003_ID target_00000003
#define SDK_OVERLAY_ov004_ID target_00000004
#define SDK_OVERLAY_ov005_ID target_00000005
#define SDK_OVERLAY_ov006_ID target_00000006
#define SDK_OVERLAY_ov007_ID target_00000007
#define SDK_OVERLAY_ov008_ID target_00000008
#define SDK_OVERLAY_ov009_ID target_00000009
#define SDK_OVERLAY_ov010_ID target_0000000a
#define SDK_OVERLAY_ov011_ID target_0000000b
#define SDK_OVERLAY_ov012_ID target_0000000c
#define SDK_OVERLAY_ov013_ID target_0000000d
#define SDK_OVERLAY_ov014_ID target_0000000e
#define SDK_OVERLAY_ov015_ID target_0000000f
#define SDK_OVERLAY_ov016_ID target_00000010
#define SDK_OVERLAY_ov017_ID target_00000011
#define SDK_OVERLAY_ov018_ID target_00000012
#define SDK_OVERLAY_ov019_ID target_00000013
#define SDK_OVERLAY_ov020_ID target_00000014
#define SDK_OVERLAY_ov021_ID target_00000015
#define SDK_OVERLAY_ov022_ID target_00000016
#define SDK_OVERLAY_ov023_ID target_00000017
#define SDK_OVERLAY_ov024_ID target_00000018
#define SDK_OVERLAY_ov025_ID target_00000019
#define SDK_OVERLAY_ov026_ID target_0000001a
#define SDK_OVERLAY_ov027_ID target_0000001b
#define SDK_OVERLAY_ov028_ID target_0000001c
#define SDK_OVERLAY_ov029_ID target_0000001d
#define SDK_OVERLAY_ov030_ID target_0000001e
#ifdef __cplusplus
extern "C" {
#endif
extern char SDK_OVERLAY_ov000_ID, SDK_OVERLAY_ov001_ID, SDK_OVERLAY_ov002_ID,
    SDK_OVERLAY_ov003_ID, SDK_OVERLAY_ov004_ID, SDK_OVERLAY_ov005_ID,
    SDK_OVERLAY_ov006_ID, SDK_OVERLAY_ov007_ID, SDK_OVERLAY_ov008_ID,
    SDK_OVERLAY_ov009_ID, SDK_OVERLAY_ov010_ID, SDK_OVERLAY_ov011_ID,
    SDK_OVERLAY_ov012_ID, SDK_OVERLAY_ov013_ID, SDK_OVERLAY_ov014_ID,
    SDK_OVERLAY_ov015_ID, SDK_OVERLAY_ov016_ID, SDK_OVERLAY_ov017_ID,
    SDK_OVERLAY_ov018_ID, SDK_OVERLAY_ov019_ID, SDK_OVERLAY_ov020_ID,
    SDK_OVERLAY_ov021_ID, SDK_OVERLAY_ov022_ID, SDK_OVERLAY_ov023_ID,
    SDK_OVERLAY_ov024_ID, SDK_OVERLAY_ov025_ID, SDK_OVERLAY_ov026_ID,
    SDK_OVERLAY_ov027_ID, SDK_OVERLAY_ov028_ID, SDK_OVERLAY_ov029_ID,
    SDK_OVERLAY_ov030_ID;
#ifdef __cplusplus
}
#endif
#define FS_OVERLAY_ID(name) ((unsigned)&SDK_OVERLAY_##name##_ID)
#define MI_PROCESSOR_ARM9 0        /* FS_LoadOverlay / FS_UnloadOverlay's target */

/* ---- The application ---------------------------------------------------
 * CGameApp, 0x24 bytes and its Task as a virtual base at 0x20 (the Task
 * vtable gGameAppTaskVtable). Vtable slots seen: 2 InitGameStartup (start),
 * 7 0x02001604 (the base update), 8 UpdateGameApp (update), 10
 * 0x02001750, 11 DrawGameApp (draw: calls slot 10). */
typedef struct GameApp {
    void *vtable;                  /* 0x00 gGameAppVtable */
    unsigned char pad4[0x10 - 0x4];
    /* 0x10 the scene manager, a child of the app (CreateSceneManager). */
    SceneManager *manager;
    int unknown14;                 /* 0x14 0 at construction and in InitGameStartup */
    unsigned int frames;           /* 0x18 updates counted while countFrames is set */
    unsigned char countFrames;     /* 0x1C 0 at construction */
    /* 0x1D RunSceneLoop sets it after the draw, before it waits for the
     * VBlank; ClearGameAppFrameReady (0x02027d28) clears it. Probably "a frame is
     * ready" for code that runs in between. */
    unsigned char frameReady;
    unsigned char resetEnabled;    /* 0x1E 1 at construction: the soft reset keys work */
    unsigned char pad1F;
    Task task;                     /* 0x20 the virtual base */
} GameApp;
SCENE_MANAGER_FIELD(GameApp, manager, 0x10);
SCENE_MANAGER_FIELD(GameApp, frames, 0x18);
SCENE_MANAGER_FIELD(GameApp, countFrames, 0x1C);
SCENE_MANAGER_FIELD(GameApp, frameReady, 0x1D);
SCENE_MANAGER_FIELD(GameApp, resetEnabled, 0x1E);
SCENE_MANAGER_FIELD(GameApp, task, 0x20);
SCENE_MANAGER_CHECK(sizeof(GameApp) == 0x44);

/* The soft reset: L + R + START + SELECT (PAD_BUTTON_* bits of gKeyInput). */
#define SCENE_RESET_KEYS 0x30C
#define SCENE_FRAME_TIME 0x1000    /* one frame, 1.0 in 20.12, passed to the app's update */

/* ---- The lid -----------------------------------------------------------
 * gLid (data_021a2b3c, 0x20 bytes): InitLidCallbacks builds it at start-up
 * (InitGameStartup) and UpdateLidState runs once a frame from
 * RunSceneLoop. When the lid closes the game goes to sleep (PM_GoSleepMode,
 * woken by opening the lid or the card), or, while powerOffOnClose or
 * blankOnClose is set, only turns the screens off and keeps running. */
typedef struct LidState {
    /* 0x00 frames until the game sleeps once the lid is closed; -1 while
     * the screens are only turned off (TurnScreensOffForLid). */
    int sleepDelay;
    /* 0x04 the screens are off: TurnScreensOffForLid and the pre-sleep
     * callback set it, HandleOpenLid and the post-sleep callback clear it. */
    unsigned char screensOff;
    unsigned char awake : 1;       /* 0x05 bit 0 cleared on sleep or screens off, set again on opening */
    unsigned char opened : 1;      /* bit 1 set for the frame the lid opened (cleared every update) */
    /* bit 2: sleep is allowed. RunSceneLoop also needs it for the soft
     * reset; probably cleared while the card is written. */
    unsigned char canSuspend : 1;
    unsigned char powerOffOnClose : 1; /* bit 3 turn the LCDs off (PM_SetLCDPower) instead of sleeping */
    unsigned char lcdOff : 1;      /* bit 4 the LCDs were powered off */
    unsigned char blankOnClose : 1; /* bit 5 turn the screens and backlights off instead of sleeping */
    unsigned char muteSound : 1;   /* bit 6 mute gSound around it (0x02006238) */
    /* bit 7: while the screens are off the app's update is skipped
     * (RunSceneLoop); set at start. */
    unsigned char pauseWhenOff : 1;
    unsigned char topBacklight;   /* 0x06 the backlight states saved by HandleLidStateChange */
    unsigned char bottomBacklight;    /* 0x07 */
} LidState;
SCENE_MANAGER_FIELD(LidState, screensOff, 0x04);
SCENE_MANAGER_FIELD(LidState, topBacklight, 0x06);
SCENE_MANAGER_CHECK(sizeof(LidState) == 8);
#define LID_SHOW_SCREENS (-1)      /* LidState.sleepDelay while the screens are off without sleep */

/* NitroSDK PMSleepCallbackInfo. */
typedef struct LidSleepCallback {
    void (*callback)(void *);
    void *arg;
    struct LidSleepCallback *next;
} LidSleepCallback;
typedef struct LidHolder {
    LidState lid;                  /* 0x00 */
    LidSleepCallback beforeSleep;  /* 0x08 OnBeforeLidSleep(&lid.screensOff) */
    LidSleepCallback afterSleep;   /* 0x14 OnAfterLidSleep(&lid.screensOff) */
} LidHolder;
SCENE_MANAGER_FIELD(LidHolder, beforeSleep, 0x08);
SCENE_MANAGER_FIELD(LidHolder, afterSleep, 0x14);
SCENE_MANAGER_CHECK(sizeof(LidHolder) == 0x20);

/* The lid bit of the ARM7's extended keys word in shared memory (PAD's
 * PAD_DetectFold reads the same bit). */
#define LID_KEYS_ADDRESS 0x027FFFA8
#define LID_CLOSED_BIT 15
/* REG_DISPCNT_SUB (0x04001000) bit 16: the sub engine's display on. */
#define LID_SUB_DISPCNT 0x04001000
#define LID_SUB_DISPLAY_ON 0x10000
/* PM_GoSleepMode trigger: PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD. */
#define LID_WAKE_TRIGGERS 12
#define LID_MUTE_WAIT_MS 10        /* EnterLidSleep waits this long after muting */
/* PM_SetBackLight (0x0209bb10) arguments. */
#define LID_LCD_TOP 0
#define LID_LCD_BOTTOM 1
#define LID_LCD_ALL 2
#define LID_BACKLIGHT_OFF 0
#define LID_BACKLIGHT_ON 1

/* ---- The scene heap ----------------------------------------------------
 * AllocateSceneMemory and FreeSceneMemory reach two variables through the
 * base address of a bss block at 0x021a2b5c (named gCompanyDoor after its
 * first byte, which ov004 uses): the code of one file addresses its
 * statics from one base. Only the two used here are laid out. */
typedef struct SceneHeap {         /* the NNSFndHeapHead of an expanded heap */
    unsigned char pad0[0x1C];
    unsigned char *end;            /* 0x1C heapEnd */
} SceneHeap;
SCENE_MANAGER_FIELD(SceneHeap, end, 0x1C);
typedef struct SceneHeapGlobals {
    unsigned char pad0[0x18];
    /* 0x18 (0x021a2b74) the end the next large block comes from; flips
     * on every allocation of SCENE_HEAP_LARGE bytes or more, so large
     * blocks alternate between the bottom and the top of the heap. */
    unsigned char largeFromTop;
    unsigned char pad19[0x40 - 0x19];
    SceneHeap *heap;               /* 0x40 (0x021a2b9c) */
} SceneHeapGlobals;
SCENE_MANAGER_FIELD(SceneHeapGlobals, largeFromTop, 0x18);
SCENE_MANAGER_FIELD(SceneHeapGlobals, heap, 0x40);
#define SCENE_HEAP_MIN_BLOCK 64
#define SCENE_HEAP_LARGE 0x4800
#define SCENE_HEAP_ALIGN 32        /* negative: from the top of the heap */

#endif
