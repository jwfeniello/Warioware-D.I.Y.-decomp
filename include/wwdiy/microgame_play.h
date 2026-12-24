/* The microgame play scene of ov020: the screen that plays microgames one
 * after another, speeds them up, counts lives and the score, and ends the
 * session. Its presentation (intro, result animations, boss and speed-up
 * screens) comes from a subclass in a slot B overlay (ov021-ov026), which
 * overrides the virtual slots listed in MicrogamePlayScene below. Flow and
 * field notes: docs/microgame_engine.md, "The play scene (ov020)".
 *
 * Two views of the same object: MicrogamePlay lays out the data fields
 * (plain C, at fixed offsets), and MicrogamePlayScene (C++ only) names the
 * virtual slots. The step routines take a MicrogamePlayScene * and read the
 * fields through PLAY(scene).
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. MICROGAME_PLAY_FIELD checks each named field's
 * offset when a source includes this header, so a wrong pad size fails to
 * compile. To add a field: split the pad that covers its offset and add a
 * check.
 *
 * C and C++ compatible. It includes wwdiy/microgame.h (for MicrogameRuntime
 * and RandomState), which defines u8, u16 and u64, and wwdiy/scene.h (the
 * scene base MicrogamePlay starts with, the callback type and the display
 * globals), and wwdiy/menu_ui.h (SceneFade); this header defines no basic
 * typedefs of its own. */
#ifndef WWDIY_MICROGAME_PLAY_H
#define WWDIY_MICROGAME_PLAY_H
#include "wwdiy/microgame.h"
#include "wwdiy/canvas.h"
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"

#define MICROGAME_PLAY_CAT2(a, b) a##b
#define MICROGAME_PLAY_CAT(a, b) MICROGAME_PLAY_CAT2(a, b)
#define MICROGAME_PLAY_FIELD(type, field, offset) \
    typedef char MICROGAME_PLAY_CAT(microgame_play_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MICROGAME_PLAY_CHECK(condition) \
    typedef char MICROGAME_PLAY_CAT(microgame_play_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Session globals (main binary bss) ---------------------------------
 * Set by the screen that starts a play session (ov004's
 * PlayTechniqueGame resets them all) and read by ov020 and the slot B
 * overlays. The names are proposals (renames file); the link names stay
 * target_XXXXXXXX. */
#define gPlayTempo target_020c0b70      /* data_020c0b70 */
#define gPlayList target_020c0b74       /* data_020c0b74 */
#define gPlayMode target_021a2c38       /* data_021a2c38, enum PlayMode */
#define gPlayMaxLives target_021a2c44   /* data_021a2c44 */
#define gPlayGame target_021a2c54       /* data_021a2c54 */
#define gPlayHighScores target_021a2c6c /* data_021a2c6c */
#define gPlayHighScoreCount target_021a2c70 /* data_021a2c70 */
#define gPlaySet target_021a2c78        /* data_021a2c78 */
#define gPlayRoundRule target_021a2c80  /* data_021a2c80 */
#define gPlayListLength target_021a2cac /* data_021a2cac */
#ifdef __cplusplus
extern "C" {
#endif
/* Play speed in beats per minute, 120 at the start of a session. Scene time
 * advances (gPlayTempo << 12) / 120 per frame, so every phase of a round
 * gets shorter as it rises. The round selectors raise it and clamp it
 * (ClampInt_021e4fac) to 120..220, 120..240, 120..260 or 120..300;
 * SetRuntimeTempo copies it into the runtime and SetPlayMusicTempo into
 * both music players. */
extern int gPlayTempo;
/* What kind of session this is (enum PlayMode). */
extern int gPlayMode;
/* The most lives: a won boss game gives a life back only below it, and 0
 * means lives are not counted (IsPlaySessionOver). StartPlaySession starts
 * the session with this many lives. */
extern int gPlayMaxLives;
/* Which round set a PLAY_MODE_SETS session plays: SelectNextRoundEntry
 * picks the selector by it. LeavePlayScene marks the ov002 menu entry
 * of this index cleared (SaveRecord.stageState = 2) when the scene
 * ends, so it is probably the menu entry the session was started from. */
extern int gPlaySet;
/* 0-4 pick the tempo rule of SelectSavedSetRound (sets of 11, 13, 12, 12
 * and 13 games, the rules of selectors 0-4) and its boss game (90 + it),
 * and make HasLevelUps true in PLAY_MODE_SETS; other values: +10 bpm
 * every 5 games, up to 220. ShowsRoundButtons compares it with gPlaySet
 * 9-13, and IsPlayIntroSkipped reads the menu entry state of this index. */
extern int gPlayRoundRule;
/* The best scores of this session's menu entry (u16 each, best first), or
 * null: InsertPlayHighScore inserts the score, StepPlayGameOver shows them.
 * gPlayHighScoreCount of them (3 on the score panel). */
extern unsigned short *gPlayHighScores;
extern int gPlayHighScoreCount;
/* The loaded microgame (MicrogameRuntime.game; LoadPlayRoundGame reads its
 * length byte and title). StartPlayRound clears it in the modes that play
 * a new game every round (0, 2, 3, 4, 10). */
extern unsigned char *gPlayGame;
/* PLAY_MODE_PLAYLIST: the save ids LoadPlayRoundGame loads, in turn
 * (gamesPlayed modulo gPlayListLength). */
extern int *gPlayList;
extern int gPlayListLength;
#ifdef __cplusplus
}
#endif

/* gPlayMode. Only the differences the ov020 code shows are named; what the
 * player sees each mode as is not confirmed. */
enum PlayMode {
    PLAY_MODE_TEMPO_RISE = 0,  /* tempo + 5 after every game (SelectNextRoundEntry) */
    PLAY_MODE_SINGLE = 1,      /* one microgame; a touch skips the outro */
    PLAY_MODE_SETS = 2,        /* round sets chosen by gPlaySet (SelectNextRoundEntry) */
    PLAY_MODE_THREE = 3,       /* three games, tempo + 60 after each */
    PLAY_MODE_PLAYLIST = 4,    /* games from gPlayList (LoadPlayRoundGame) */
    PLAY_MODE_5 = 5,           /* probably the same microgame every round (nothing loads a new one)
                                * until the lives run out */
    PLAY_MODE_UNTIL_WON = 6,   /* the same microgame until it is won (IsPlaySessionOver);
                                * the pause button does nothing (TogglePlayPause) */
    PLAY_MODE_7 = 7,           /* one microgame; ov020's init loads no round-button sprites */
    PLAY_MODE_SLOT_8 = 8,      /* one microgame; LoadPlayRoundGame loads it from save group 8
                                * at SaveManager.unknown28b54; ov004 sets this mode */
    PLAY_MODE_SLOT_9 = 9,      /* loads from save group 9 the same way, every round; unlike
                                * mode 8 it is not a one-game mode (IsPlaySessionOver) */
    PLAY_MODE_SETS_TO_BOSS = 10, /* like PLAY_MODE_SETS, ends after the boss game or the
                                  * last life; the pause menu has no quit button */
    PLAY_MODE_11 = 11          /* one microgame */
};
/* gPlaySet values the ov020 code tests directly. */
#define PLAY_SET_MUSIC_CUES 1      /* with PLAY_MODE_SETS: music cue per game, 13 games per level */
#define PLAY_SET_SAVED_FIRST 9     /* 9-13: games from the save's slots, 18 per set */
#define PLAY_SET_SAVED_LAST 13     /*       (SelectSavedSetRound) */
#define PLAY_SET_MIRRORED 20       /* with PLAY_MODE_SETS: LoadPlayRoundGame sets runtime flipX */

/* The display globals (gScreens, gPalettes, gBgLayers) are in
 * wwdiy/scene.h. */
/* gRandom (ITCM): the random state SeedMicrogameRandomState seeds at
 * start-up; NextMicrogameRandomValue and ShuffleIndexes draw from it. */
#define gRandom target_01ffe200
#ifdef __cplusplus
extern "C" {
#endif
extern RandomState gRandom;
#ifdef __cplusplus
}
#endif

/* ---- Time ----------------------------------------------------------------
 * The scene keeps its own clock, `time`, in 20.12 ticks like the engine.
 * Most phases add (gPlayTempo << 12) / 120 per frame (one tick at tempo
 * 120); the intros, the level-up and the score screens add one tick per
 * frame. A round:
 *
 *   0 .. 120              intro (PLAY_STEP_ROUND_INTRO, not matched; it calls
 *                         LoadPlayRoundGame). From 105 the command text
 *                         zooms in (PLAY_STEP_COMMAND_ZOOM) until 120.
 *   120 .. 130            the microgame starts; command shown (PLAY_STEP_COMMAND)
 *   130 ..                play until the runtime's time is up (PLAY_STEP_PLAY),
 *                         nominally at 120 + length; the command text is
 *                         hidden at 165
 *   .. length + 125       time up; the microgame still runs (PLAY_STEP_TIME_UP)
 *   .. length + 135       result (PLAY_STEP_RESULT)
 *   .. length + 240       outro (PLAY_STEP_OUTRO), then the next round
 *
 * where length is MicrogamePlay.playLength, all in ticks. */
#define PLAY_TICK 0x1000
#define PLAY_TEMPO_BASE 120
#define PLAY_TICKS_PER_FRAME(tempo) (((tempo) << 12) / PLAY_TEMPO_BASE)
#define PLAY_INTRO_TICKS 120         /* the microgame starts at this time */
#define PLAY_COMMAND_ZOOM_TICKS 105  /* the command text appears, at twice its size */
#define PLAY_COMMAND_HIDE_TICKS 165  /* the command text is hidden after this */
#define PLAY_COMMAND_TICKS 10
#define PLAY_TIME_UP_TICKS 5         /* time up .. result */
#define PLAY_RESULT_START_TICKS 125  /* playLength + this: result phase starts */
#define PLAY_RESULT_TICKS 10
#define PLAY_OUTRO_START_TICKS 135   /* playLength + this: outro animation time 0 */
#define PLAY_ROUND_END_TICKS 240     /* playLength + this: the round is over */
#define PLAY_GAME_OVER_TICKS 480     /* playLength + this: the score screen opens */
/* gPlayLengthTicks: playLength per length setting, in ticks: 240 and 480
 * (32 and 64 steps of 7.5 ticks). For an untimed microgame the play step
 * measures it when time runs out. */
#define PLAY_SHORT_LENGTH 240
#define PLAY_LONG_LENGTH 480
#define gPlayLengthTicks target_021e7610 /* data_ov020_021e7610 */
/* The speed-up and boss screens last 240 ticks, the level-up screen 480 at
 * one tick per frame. The score screen loops every 240 ticks. */
#define PLAY_SPEED_UP_TICKS 240
#define PLAY_BOSS_TICKS 240
#define PLAY_LEVEL_UP_TICKS 480
#define PLAY_SCORE_LOOP_TICKS 240
#define PLAY_SCORE_SETTLE_TICKS 10
/* The set intro (PLAY_STEP_SET_INTRO) lasts 182 ticks, 330 for the sets
 * with gPlayRoundRule above 4. */
#define PLAY_SET_INTRO_TICKS 182
/* Shown scores are capped to this; the counter itself to 99999999. */
#define PLAY_SHOWN_SCORE_MAX 999
#define PLAY_SCORE_MAX 99999999

/* ---- Step callbacks ----------------------------------------------------
 * The scene runs as a state machine: the widget list at stepList calls the
 * member function in its `step` every frame, and each step routine moves
 * to the next by storing another entry of the table gPlaySteps
 * there. Buttons and the fade use the same table for the callbacks they run
 * when pressed or when their animation ends. Each entry is a C++ pointer to
 * a member function of the scene: the function and the this adjustment,
 * which the ARM C++ ABI stores doubled. The table holds them for the scene
 * (adjustment 0); the callbacks run on the control at +0x38, so a stored
 * copy has the adjustment lowered by 2 * 0x38 = PLAY_CALLBACK_ADJUST (the
 * conversion __sinit_ov020_021e773c does for the button tables with a
 * static_cast). A null callback (gNoCallback, both words 0) stops the
 * steps.
 *
 * It is SceneCallback of wwdiy/scene.h, a union: as a plain struct, a C++
 * assignment of it compiles into a call to a generated operator=. */
typedef SceneCallback PlayCallback;
#define PLAY_CALLBACK_ADJUST SCENE_CALLBACK_ADJUST
#define gPlaySteps target_021e77e0       /* data_ov020_021e77e0 */
#define gNoCallback target_020bfc00      /* data_020bfc00 */
#ifdef __cplusplus
extern "C" {
#endif
extern PlayCallback gPlaySteps[];        /* enum PlayStep */
extern PlayCallback gNoCallback;
#ifdef __cplusplus
}
#endif
/* Stores entry `index` of the step table in a callback field. */
#define PLAY_SET_CALLBACK(callback, index) do { \
    PlayCallback entry_ = {gPlaySteps[index].function, \
                           gPlaySteps[index].adjust - PLAY_CALLBACK_ADJUST}; \
    (callback) = entry_; } while (0)
/* Entries of gPlaySteps (the routine each one calls). */
enum PlayStep {
    PLAY_STEP_BOSS_INTRO = 0,      /* 021e2544 */
    PLAY_STEP_LEAVE = 1,           /* 021e40cc LeavePlayScene */
    PLAY_STEP_TIME_UP = 2,         /* 021e1d5c */
    PLAY_STEP_OUTRO = 3,           /* 021e2020 */
    PLAY_STEP_SPEED_UP = 4,        /* 021e24c8 */
    PLAY_STEP_RESTART = 5,         /* 021e0c7c: starts a new session */
    PLAY_STEP_RESULT = 6,          /* 021e1e24 */
    PLAY_STEP_CONTINUE_BUTTON = 7, /* 021e0a54: press handler of pauseMenuItems[1]; its
                                    * animation then runs PLAY_STEP_RESUME */
    PLAY_STEP_LEVEL_UP = 8,        /* 021e25c0 */
    PLAY_STEP_COMMAND = 9,         /* 021e19b4 */
    PLAY_STEP_QUIT_BUTTON = 10,    /* 021e0ae0: press handler of scoreButtons[1] */
    PLAY_STEP_RESUME = 11,         /* 021e0ab8 ResumePlay: unlocks
                                    * input and ends the pause */
    PLAY_STEP_12 = 12,             /* 0200fc40 */
    PLAY_STEP_LEAVE_AFTER_FADE = 13, /* 021e40cc LeavePlayScene, as 1 */
    PLAY_STEP_RETRY_BUTTON = 14,   /* 021e0c08: press handler of scoreButtons[0] */
    PLAY_STEP_SESSION_INTRO = 15,  /* 021e2fb0 StepPlaySessionIntro */
    PLAY_STEP_PAUSE_QUIT_BUTTON = 16, /* 021e0ae0, as 10: press handler of pauseMenuItems[2] */
    PLAY_STEP_PLAY = 17,           /* 021e1a74 */
    PLAY_STEP_QUIT = 18,           /* 021e0b4c: fade out, then PLAY_STEP_LEAVE */
    PLAY_STEP_ROUND_INTRO = 19,    /* 021e11f0 (not matched), set by StartPlayRound */
    PLAY_STEP_GAME_OVER = 20,      /* 021e269c */
    PLAY_STEP_COMMAND_ZOOM = 21,   /* 021e3014 ZoomCommandText (commandText's callback) */
    PLAY_STEP_22 = 22,             /* 021e41ac: animation 2 on openingPictures[0] */
    PLAY_STEP_PAUSE_BUTTON = 23,   /* 021e0a30 PressPauseButton: press handler
                                    * of pauseButton; animation 14 on it, then pauses */
    PLAY_STEP_INTRO = 24,          /* 021e118c: waits for introDone, then StartPlaySession */
    PLAY_STEP_SET_INTRO = 25,      /* 021e0d74 (not matched): the scrolling screen before a
                                    * set (modes 2 and 10), then PLAY_STEP_INTRO */
    PLAY_STEP_SCORE_SCREEN_IDLE = 26, /* 021e2f4c */
    PLAY_STEP_SCORE_SCREEN = 27,   /* 021e2e28 */
    PLAY_STEP_SPEED_UP_AFTER_LEVEL = 28 /* 021e24c8, as 4 */
};
#define PLAY_STEPS 29

/* ---- The round list ----------------------------------------------------
 * The object at MicrogamePlay.rounds (0x814 bytes). SelectNextRoundEntry
 * clears the three flags, then the selector for the session (SelectSet1Round
 * and its relatives) picks the next microgame, sets the flags and changes
 * gPlayTempo. ResetPlayRoundList resets it. */
typedef struct PlayRoundEntry {
    unsigned short kind;           /* enum PlayRoundKind */
    unsigned short id;
} PlayRoundEntry;
/* PlayRoundEntry.kind: the save group LoadPlayRoundGame passes to
 * LoadWholeCreation with the id. */
enum PlayRoundKind {
    PLAY_ROUND_SAVED = 0,          /* the game in save slot `id` (GetShelfSlotEntry,
                                    * SaveRecord.groupSlots[0]) */
    PLAY_ROUND_BUILTIN = 1         /* built-in game `id`: 0-89 in sets of 18, 90-94 the
                                    * boss games */
};
#define PLAY_ROUND_SET_GAMES 18    /* built-in games per set (gPlaySet * 18 ...) */
#define PLAY_ROUND_BUILTIN_GAMES 90
#define PLAY_ROUND_BOSS_FIRST 90   /* boss game of set n: 90 + n */
#define PLAY_ROUND_ENTRIES 256
typedef struct PlayRoundList {
    struct MicrogamePlay *scene;   /* 0x000 set by RestartPlaySession */
    unsigned char speedUp;         /* 0x004 the tempo rose: the outro shows the speed-up screen */
    unsigned char boss;            /* 0x005 the boss game: the last game of a cycle, played
                                    *       20 bpm slower; the selectors then pick a game of
                                    *       90 and up; winning it gives a life back */
    unsigned char flag6;           /* 0x006 treated like boss by the life and level checks;
                                    *       no matched code sets it */
    unsigned char pad7;
    int order[PLAY_ROUND_ENTRIES]; /* 0x008 shuffled indexes into entries */
    int count;                     /* 0x408 */
    PlayRoundEntry entries[PLAY_ROUND_ENTRIES]; /* 0x40C */
    int selectedKind;              /* 0x80C what LoadPlayRoundGame loads next (enum PlayRoundKind) */
    int selectedId;                /* 0x810 */
} PlayRoundList;
MICROGAME_PLAY_FIELD(PlayRoundList, speedUp, 0x004);
MICROGAME_PLAY_FIELD(PlayRoundList, boss, 0x005);
MICROGAME_PLAY_FIELD(PlayRoundList, flag6, 0x006);
MICROGAME_PLAY_FIELD(PlayRoundList, count, 0x408);
MICROGAME_PLAY_FIELD(PlayRoundList, selectedKind, 0x80C);
MICROGAME_PLAY_CHECK(sizeof(PlayRoundList) == 0x814);

/* The built-in round sets 0-4 (gPlaySet; set n plays the built-in games
 * n * 18 .. n * 18 + 17 and boss game 90 + n). The first cycle of a set
 * brings in its games in three groups, at index 0, 4 and 8 of the cycle
 * (0, 4 and 7 in set 0); from the second cycle on all 18 are shuffled
 * together. These are the groups, ids within the set. SelectAllSetsRound
 * (set 5) plays the groups of all five sets, one group per cycle. */
#define gSet0Group0 target_021e7664      /* 4 games */
#define gSet0Group1 target_021e76d8      /* 5 */
#define gSet0Group2 target_021e76ce      /* 5 */
#define gSet1Group0 target_021e76c4      /* 5 */
#define gSet1Group1 target_021e76ba      /* 5 */
#define gSet1Group2 target_021e76b0      /* 5 */
#define gSet2Group0 target_021e7692      /* 5 */
#define gSet2Group1 target_021e769c      /* 5 */
#define gSet2Group2 target_021e765c      /* 4 */
#define gSet3Group0 target_021e7688      /* 5 */
#define gSet3Group1 target_021e767e      /* 5 */
#define gSet3Group2 target_021e766c      /* 4 */
#define gSet4Group0 target_021e76a6      /* 5 */
#define gSet4Group1 target_021e7674      /* 5 */
#define gSet4Group2 target_021e76e2      /* 5 */
/* gListedGames: 40 built-in game ids (round sets 6 and 19). */
#define gListedGames target_021e76ec
#define PLAY_LISTED_GAMES 40
#ifdef __cplusplus
extern "C" {
#endif
extern const unsigned short gSet0Group0[], gSet0Group1[], gSet0Group2[];
extern const unsigned short gSet1Group0[], gSet1Group1[], gSet1Group2[];
extern const unsigned short gSet2Group0[], gSet2Group1[], gSet2Group2[];
extern const unsigned short gSet3Group0[], gSet3Group1[], gSet3Group2[];
extern const unsigned short gSet4Group0[], gSet4Group1[], gSet4Group2[];
extern const unsigned short gListedGames[PLAY_LISTED_GAMES];
#ifdef __cplusplus
}
#endif

/* ---- Controls ------------------------------------------------------------
 * The scene's widgets, lists and labels share a control base class: a
 * vtable, the position at 0x14, flags at 0x20, and a receiver with two
 * callbacks at 0x58 (the same classes as SceneSprite and SceneList in
 * wwdiy/scene.h and those of wwdiy/graphics_editor.h). */

/* The 0x170-byte widget (DestructSprite): a control with a
 * sprite image at 0xC8. */
typedef struct PlayWidget {
    void *vtable;
    unsigned char pad4[0x8 - 0x4];
    void *parent;                  /* 0x08 the list it is attached to (MenuSprite.parent) */
    int timer;                     /* 0x0C probably its animation time; a quit button clears it */
    unsigned char pad10[0x14 - 0x10];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    short touchWidth;              /* 0x1A probably the touch area: 0x18 and 8 for the */
    short touchHeight;             /* 0x1C        pause button */
    unsigned char pad1E[0x20 - 0x1E];
    unsigned char flags;           /* 0x20 bit PLAY_WIDGET_VISIBLE_BIT (SetControlVisibility) */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[8];       /* 0x24 its animation (UpdateAnimationTimer) */
    unsigned char pad2C[0x58 - 0x2C];
    void *receiver;                /* 0x58 the object the callbacks run on: the scene's control */
    PlayCallback step;             /* 0x5C called every frame while set */
    unsigned char pad64[0x6C - 0x64];
    PlayCallback press;            /* 0x6C press handler */
    unsigned char pad74[0xB4 - 0x74];
    PlayCallback done;             /* 0xB4 called when its animation ends */
    unsigned char id;              /* 0xBC */
    unsigned char padBD[0xC8 - 0xBD];
    /* 0xC8 the sprite image (SetSpriteAnimationIndex, UpdateSpriteImageMatrix). */
    unsigned char image[0xC];
    int scaleX;                    /* 0xD4 image + 0xC: 0x1000 is full size, negative mirrors */
    int scaleY;                    /* 0xD8 image + 0x10 */
    unsigned char padDC[0xDF - 0xDC];
    unsigned char scaled : 1;      /* 0xDF image + 0x17, bit 0: set where the scale is used,
                                    *      probably enables it */
    unsigned char flagsDF : 7;
    unsigned char padE0[0xF4 - 0xE0];
    int imageF4;                   /* 0xF4 image + 0x2C, cleared for widget27DC */
    unsigned char padF8[0x164 - 0xF8];
    /* 0x164 sprite attributes: the scene puts PLAY_WIDGET_PALETTE in bits
     * 12-15 (probably the OAM palette number). */
    unsigned short attributes;
    unsigned char pad166[0x16C - 0x166];
    short target;                  /* 0x16C the engine that shows it, as MenuSprite.target:
                                    *       0x18 the main screen, 0x28 the sub screen */
    unsigned char pad16E[2];
} PlayWidget;
MICROGAME_PLAY_FIELD(PlayWidget, timer, 0x0C);
MICROGAME_PLAY_FIELD(PlayWidget, x, 0x14);
MICROGAME_PLAY_FIELD(PlayWidget, motion, 0x24);
MICROGAME_PLAY_FIELD(PlayWidget, touchWidth, 0x1A);
MICROGAME_PLAY_FIELD(PlayWidget, flags, 0x20);
MICROGAME_PLAY_FIELD(PlayWidget, receiver, 0x58);
MICROGAME_PLAY_FIELD(PlayWidget, step, 0x5C);
MICROGAME_PLAY_FIELD(PlayWidget, press, 0x6C);
MICROGAME_PLAY_FIELD(PlayWidget, done, 0xB4);
MICROGAME_PLAY_FIELD(PlayWidget, id, 0xBC);
MICROGAME_PLAY_FIELD(PlayWidget, image, 0xC8);
MICROGAME_PLAY_FIELD(PlayWidget, scaleX, 0xD4);
MICROGAME_PLAY_FIELD(PlayWidget, imageF4, 0xF4);
MICROGAME_PLAY_FIELD(PlayWidget, attributes, 0x164);
MICROGAME_PLAY_FIELD(PlayWidget, target, 0x16C);
MICROGAME_PLAY_CHECK(sizeof(PlayWidget) == 0x170);
/* Widget flag bit 3: visible (SetControlVisibility). */
#define PLAY_WIDGET_VISIBLE_BIT 3
#define PLAY_WIDGET_PALETTE_MASK 0xF000
#define PLAY_WIDGET_PALETTE 0x9000
#define PLAY_SPRITE_FULL_SCALE 0x1000

/* The 0x174-byte button (DestructShelfMedia). */
typedef struct PlayButton {
    PlayWidget widget;
    unsigned char pad170[2];
    unsigned char flags172;        /* 0x172 bit 6 set when StartPlayRound shows a round button */
    unsigned char pad173;
} PlayButton;
MICROGAME_PLAY_FIELD(PlayButton, flags172, 0x172);
MICROGAME_PLAY_CHECK(sizeof(PlayButton) == 0x174);

/* The 0xD8-byte widget list (DestructDisplayContainer): it draws and
 * updates the controls attached to it (AddDisplayChild). */
typedef struct PlayList {
    void *vtable;
    unsigned char pad4[0xC - 0x4];
    int timer;                     /* 0x0C probably its animation time (GraphicsWidgetList.timer);
                                    *      cleared for the score panel on retry */
    unsigned char pad10[0x24 - 0x10];
    unsigned char motion[0x1C];    /* 0x24 its animation, which moves the whole list */
    unsigned char pad40[0x58 - 0x40];
    void *receiver;                /* 0x58 the scene's control at +0x38 */
    PlayCallback step;             /* 0x5C called every frame while set */
    unsigned char pad64[0xB4 - 0x64];
    PlayCallback done;             /* 0xB4 called when its animation ends */
    unsigned char padBC[0xD8 - 0xBC];
} PlayList;
MICROGAME_PLAY_FIELD(PlayList, timer, 0x0C);
MICROGAME_PLAY_FIELD(PlayList, motion, 0x24);
MICROGAME_PLAY_FIELD(PlayList, receiver, 0x58);
MICROGAME_PLAY_FIELD(PlayList, step, 0x5C);
MICROGAME_PLAY_FIELD(PlayList, done, 0xB4);
MICROGAME_PLAY_CHECK(sizeof(PlayList) == 0xD8);

/* A 0xDC-byte text label (freed with DestructActiveMessage; its
 * text is drawn with BuildTextGlyphs). */
typedef struct PlayLabel {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0xD8 - 0x18];
    /* 0xD8 set by StartPlaySession for the headings, PLAY_LABEL_7 and
     * the score, and by StepPlayGameOver for the high score rows the
     * session's score matches. */
    int highlighted;
} PlayLabel;
MICROGAME_PLAY_FIELD(PlayLabel, x, 0x14);
MICROGAME_PLAY_FIELD(PlayLabel, highlighted, 0xD8);
MICROGAME_PLAY_CHECK(sizeof(PlayLabel) == 0xDC);

/* The screen fade (SceneFade, wwdiy/menu_ui.h): StartDisplayFade(fade,
 * 2, 1 or 16, 1, 1) starts it when the session ends; its animation-end
 * callback is `done`. */

/* The label indexes in MicrogamePlay.labels. */
enum PlayLabelIndex {
    PLAY_LABEL_TITLE = 0,          /* game data + 0x1c (LoadPlayRoundGame) */
    PLAY_LABEL_SUBTITLE = 1,       /* game data + 0x48 */
    PLAY_LABEL_BEST_HEADING = 2,   /* message 21 */
    PLAY_LABEL_SCORE_HEADING = 3,  /* message 20 */
    PLAY_LABEL_RANK_1 = 4,         /* messages 23, 24, 25 */
    PLAY_LABEL_RANK_2 = 5,
    PLAY_LABEL_RANK_3 = 6,
    PLAY_LABEL_7 = 7,              /* message 22 */
    PLAY_LABEL_BEST_1 = 8,         /* the three high scores */
    PLAY_LABEL_BEST_2 = 9,
    PLAY_LABEL_BEST_3 = 10,
    PLAY_LABEL_SCORE = 11          /* this session's score */
};
#define PLAY_LABELS 12

/* Sizes, for __cxa_vec_cleanup. */
#define PLAY_WIDGET_SIZE 0x170
#define PLAY_BUTTON_SIZE 0x174
#define PLAY_LIST_SIZE 0xD8
#define PLAY_SOUND_SIZE 8
/* Scene control flag byte (MicrogamePlay.controlFlags), bit 7: set while a
 * pressed button animates, cleared when a session starts and on resume;
 * probably locks touch input. */
#define PLAY_INPUT_LOCKED 0x80

/* Two files loaded together by the scene's init (021df314):
 * LoadCellBankFile stores the cell bank (.NCER) in `cells` and returns
 * the file's heap block, LoadAnimationBankFile likewise the animation bank
 * (.NANR) in `animations`. Widgets take the pair in SetSpriteAnimParams. */
typedef struct PlaySpriteSet {
    void *files[2];                /* +0x0 heap blocks freed by ShutdownSceneThread */
    int cells;                   /* +0x8 */
    int animations;                /* +0xC */
} PlaySpriteSet;
MICROGAME_PLAY_CHECK(sizeof(PlaySpriteSet) == 0x10);
/* MicrogamePlay.sprites. */
enum PlaySpriteSetIndex {
    PLAY_SPRITES_SCENE = 0,        /* widget27DC, countdown, widgets2D04, the panels */
    PLAY_SPRITES_TEXT = 1,         /* commandText; `cells` goes to every BuildTextGlyphs */
    PLAY_SPRITES_SETS = 2,         /* openingPictures (modes 2 and 10) */
    PLAY_SPRITES_ROUND_BUTTONS = 3 /* roundButtons; not loaded in PLAY_MODE_7 */
};

typedef struct MicrogamePlay {
    void **vtable;
    unsigned char pad4[0x10 - 0x4];
    /* 0x10 probably the scene manager: LeavePlayScene passes it to
     * ReturnToPreviousScene when the scene ends, as other scenes do. */
    void *manager;
    unsigned char pad14[0x38 - 0x14];
    /* 0x38 the scene control: a base class with its own vtable (widget
     * list methods). The step list's receiver points here. */
    unsigned char control[0x20];
    unsigned char controlFlags;                    /* 0x58 PLAY_INPUT_LOCKED */
    unsigned char pad59[0x24C8 - 0x59];
    PlaySpriteSet sprites[4];                      /* 0x24C8 enum PlaySpriteSetIndex */
    CanvasSurface surfaces[4];                     /* 0x2508 [2] the BG canvas, [3] OBJ */
    /* 0x25A8 DestructPalette in the destructor. [0] and [1] are the BG and
     * OBJ palettes (CopyPalette). */
    unsigned char resources[6][0xC];
    unsigned char bgResources[3][0x14];            /* 0x25F0 DestructImageBufferC; [2] feeds the BGs */
    PlayList list262C;                             /* 0x262C */
    PlayList stepList;                             /* 0x2704 its `step` is the current step */
    PlayWidget widget27DC;                         /* 0x27DC hidden at round start and at the result */
    /* 0x294C the "3", "2", "1" countdown: its image grows from scale 0 to
     * 0x1000 by 0x200 a frame after each cue; animations 3, 4, 5. */
    PlayWidget countdown;
    /* 0x2ABC the microgame's command text (DrawRemappedSpriteText in
     * LoadPlayRoundGame); its `step` zooms it (PLAY_STEP_COMMAND_ZOOM). */
    PlayWidget commandText;
    PlayList list2C2C;                             /* 0x2C2C holds widgets2D04 */
    PlayWidget widgets2D04[40];                    /* 0x2D04 animation 15, id = index */
    PlayList pauseMenu;                            /* 0x6684 shown while paused (TogglePlayPause) */
    /* 0x675C the pause menu's items (table data_ov020_021e7a94): [1]
     * continue (PLAY_STEP_CONTINUE_BUTTON), [2] quit
     * (PLAY_STEP_PAUSE_QUIT_BUTTON), hidden in PLAY_MODE_SETS_TO_BOSS. */
    PlayWidget pauseMenuItems[3];
    PlayList gameOverPanel;                        /* 0x6BAC shown when a session with lives ends */
    /* 0x6C84 the score panel (StepPlayGameOver): the labels from
     * PLAY_LABEL_BEST_HEADING on and scoreButtons. */
    PlayList scorePanel;
    /* 0x6D5C the score panel's buttons (table data_ov020_021e790c): [0]
     * retry (PLAY_STEP_RETRY_BUTTON), [1] quit (PLAY_STEP_QUIT_BUTTON). */
    PlayWidget scoreButtons[2];
    PlayList openingList;                             /* 0x703C the round buttons; hidden while paused */
    PlayWidget openingPictures[5];                     /* 0x7114 sprites[PLAY_SPRITES_SETS] */
    /* 0x7844 the games of the set, which fall past the screens before it
     * starts: a copy for each of the two screens. */
    PlayButton cartridges[2][24];
    /* 0xBE04 up to 8 of cartridges, copied and shown at random x by
     * StartPlayRound for some round sets (ShowsRoundButtons). */
    PlayButton roundButtons[8];
    PlayLabel labels[PLAY_LABELS];                 /* 0xC9A4 enum PlayLabelIndex */
    /* 0xD3F4 the pause button: shown during rounds, hidden at game over;
     * pressing it runs PLAY_STEP_PAUSE_BUTTON. */
    PlayWidget pauseButton;
    SceneFade fade;                                 /* 0xD564 */
    MicrogameRuntime runtime;                      /* 0xD640 */
    /* 0x3F824 the runtime's Display (MicrogameRuntime.display points here):
     * draws the objects, plays their sounds. Its object list starts at +0x18
     * (15 entries of 0x118, attached to stepList by StartPlaySession); its
     * sound handle at +0x10D0 is stopped on pause. */
    unsigned char display[0x409AC - 0x3F824];
    PlayRoundList rounds;                          /* 0x409AC */
    unsigned char effectSounds[PLAY_SOUND_SIZE];   /* 0x411C0 countdown, pause and other effects */
    unsigned char music[PLAY_SOUND_SIZE];          /* 0x411C8 tempo and pitch follow gPlayTempo */
    unsigned char music2[PLAY_SOUND_SIZE];         /* 0x411D0 likewise */
    unsigned char paused;                          /* 0x411D8 toggled by TogglePlayPause;
                                                    *         every step calls whilePaused instead */
    unsigned char pad411D9[3];
    int savedLayers[2];                            /* 0x411DC ScreenSettings.layers kept while paused */
    int time;                                      /* 0x411E4 scene clock, 20.12 ticks */
    int previousTime;                              /* 0x411E8 */
    int loadTime;                                  /* 0x411EC time when LoadPlayRoundGame ran */
    int unknown411F0;
    int lives;                                     /* 0x411F4 lost one per failed game, one back for a won boss */
    int gamesPlayed;                               /* 0x411F8 games started this session: the score,
                                                    *         and the round index of the selectors */
    int level;                                     /* 0x411FC levels completed (StartPlayLevelUp) */
    int playLength;                                /* 0x41200 ticks the microgame lasts (PLAY_SHORT_LENGTH ...) */
    int paletteCycleTime;                          /* 0x41204 UpdatePlayPaletteCycle's clock */
    unsigned char newHighScore;                    /* 0x41208 set by InsertPlayHighScore */
    unsigned char pad41209[3];
    int gamesInLevel;                              /* 0x4120C games started since the last level up */
    int roundButtonCount;                          /* 0x41210 cartridges entries StartPlayRound shuffles */
    void *buffer41214;                             /* 0x41214 freed by ShutdownSceneThread */
    unsigned char fontLarge[8];                    /* 0x41218 BuildTextGlyphs font, 32 px text */
    void *buffer41220;                             /* 0x41220 freed by ShutdownSceneThread */
    unsigned char fontSmall[8];                    /* 0x41224 BuildTextGlyphs font, 16 px text */
    unsigned char thread[0x422EC - 0x4122C];       /* 0x4122C OSThread and its data */
    /* 0x422EC the virtual base, in ov020's own objects only: a subclass
     * puts it elsewhere, so the code finds it through vtable[-3]. */
} MicrogamePlay;
MICROGAME_PLAY_FIELD(MicrogamePlay, manager, 0x10);
MICROGAME_PLAY_FIELD(MicrogamePlay, controlFlags, 0x58);
MICROGAME_PLAY_FIELD(MicrogamePlay, sprites, 0x24C8);
MICROGAME_PLAY_FIELD(MicrogamePlay, sprites[1].cells, 0x24E0);
MICROGAME_PLAY_FIELD(MicrogamePlay, surfaces, 0x2508);
MICROGAME_PLAY_FIELD(MicrogamePlay, resources, 0x25A8);
MICROGAME_PLAY_FIELD(MicrogamePlay, bgResources, 0x25F0);
MICROGAME_PLAY_FIELD(MicrogamePlay, list262C, 0x262C);
MICROGAME_PLAY_FIELD(MicrogamePlay, stepList, 0x2704);
MICROGAME_PLAY_FIELD(MicrogamePlay, stepList.receiver, 0x275C);
MICROGAME_PLAY_FIELD(MicrogamePlay, stepList.step, 0x2760);
MICROGAME_PLAY_FIELD(MicrogamePlay, widget27DC, 0x27DC);
MICROGAME_PLAY_FIELD(MicrogamePlay, countdown, 0x294C);
MICROGAME_PLAY_FIELD(MicrogamePlay, countdown.flags, 0x296C);
MICROGAME_PLAY_FIELD(MicrogamePlay, countdown.image, 0x2A14);
MICROGAME_PLAY_FIELD(MicrogamePlay, countdown.scaleX, 0x2A20);
MICROGAME_PLAY_FIELD(MicrogamePlay, commandText, 0x2ABC);
MICROGAME_PLAY_FIELD(MicrogamePlay, commandText.step, 0x2B18);
MICROGAME_PLAY_FIELD(MicrogamePlay, list2C2C, 0x2C2C);
MICROGAME_PLAY_FIELD(MicrogamePlay, widgets2D04, 0x2D04);
MICROGAME_PLAY_FIELD(MicrogamePlay, pauseMenu, 0x6684);
MICROGAME_PLAY_FIELD(MicrogamePlay, pauseMenuItems, 0x675C);
MICROGAME_PLAY_FIELD(MicrogamePlay, gameOverPanel, 0x6BAC);
MICROGAME_PLAY_FIELD(MicrogamePlay, scorePanel, 0x6C84);
MICROGAME_PLAY_FIELD(MicrogamePlay, scorePanel.timer, 0x6C90);
MICROGAME_PLAY_FIELD(MicrogamePlay, scorePanel.done, 0x6D38);
MICROGAME_PLAY_FIELD(MicrogamePlay, scoreButtons, 0x6D5C);
MICROGAME_PLAY_FIELD(MicrogamePlay, openingList, 0x703C);
MICROGAME_PLAY_FIELD(MicrogamePlay, openingPictures, 0x7114);
MICROGAME_PLAY_FIELD(MicrogamePlay, cartridges, 0x7844);
MICROGAME_PLAY_FIELD(MicrogamePlay, roundButtons, 0xBE04);
MICROGAME_PLAY_FIELD(MicrogamePlay, labels, 0xC9A4);
MICROGAME_PLAY_FIELD(MicrogamePlay, pauseButton, 0xD3F4);
MICROGAME_PLAY_FIELD(MicrogamePlay, fade, 0xD564);
MICROGAME_PLAY_FIELD(MicrogamePlay, fade.done, 0xD618);
MICROGAME_PLAY_FIELD(MicrogamePlay, fade.sound, 0xD624);
MICROGAME_PLAY_FIELD(MicrogamePlay, runtime, 0xD640);
MICROGAME_PLAY_FIELD(MicrogamePlay, display, 0x3F824);
MICROGAME_PLAY_FIELD(MicrogamePlay, rounds, 0x409AC);
MICROGAME_PLAY_FIELD(MicrogamePlay, effectSounds, 0x411C0);
MICROGAME_PLAY_FIELD(MicrogamePlay, music, 0x411C8);
MICROGAME_PLAY_FIELD(MicrogamePlay, music2, 0x411D0);
MICROGAME_PLAY_FIELD(MicrogamePlay, paused, 0x411D8);
MICROGAME_PLAY_FIELD(MicrogamePlay, savedLayers, 0x411DC);
MICROGAME_PLAY_FIELD(MicrogamePlay, time, 0x411E4);
MICROGAME_PLAY_FIELD(MicrogamePlay, previousTime, 0x411E8);
MICROGAME_PLAY_FIELD(MicrogamePlay, loadTime, 0x411EC);
MICROGAME_PLAY_FIELD(MicrogamePlay, lives, 0x411F4);
MICROGAME_PLAY_FIELD(MicrogamePlay, gamesPlayed, 0x411F8);
MICROGAME_PLAY_FIELD(MicrogamePlay, level, 0x411FC);
MICROGAME_PLAY_FIELD(MicrogamePlay, playLength, 0x41200);
MICROGAME_PLAY_FIELD(MicrogamePlay, paletteCycleTime, 0x41204);
MICROGAME_PLAY_FIELD(MicrogamePlay, newHighScore, 0x41208);
MICROGAME_PLAY_FIELD(MicrogamePlay, gamesInLevel, 0x4120C);
MICROGAME_PLAY_FIELD(MicrogamePlay, roundButtonCount, 0x41210);
MICROGAME_PLAY_FIELD(MicrogamePlay, buffer41214, 0x41214);
MICROGAME_PLAY_FIELD(MicrogamePlay, fontLarge, 0x41218);
MICROGAME_PLAY_FIELD(MicrogamePlay, buffer41220, 0x41220);
MICROGAME_PLAY_FIELD(MicrogamePlay, fontSmall, 0x41224);
MICROGAME_PLAY_FIELD(MicrogamePlay, thread, 0x4122C);
MICROGAME_PLAY_CHECK(sizeof(MicrogamePlay) == 0x422EC);

/* The display's object list (MicrogamePlay.display + 0x18): 15 entries of
 * 0x118 bytes, one per microgame object. */
#define PLAY_DISPLAY_OBJECTS 0x18
#define PLAY_DISPLAY_OBJECT_SIZE 0x118
#define PLAY_DISPLAY_OBJECT_COUNT 15
#define PLAY_DISPLAY_SOUND 0x10D0

/* The field +0x1C of the virtual base, found through the offset in
 * vtable[-3]: passed to the control's slot 3 (CallVirtualSlot3OnMember) and
 * to UpdatePlayPaletteCycle; probably the frame time. */
#define PLAY_VIRTUAL_BASE_OFFSET(play) (((int *)((MicrogamePlay *)(play))->vtable)[-3])
#define PLAY_VIRTUAL_BASE_TIME 0x1C

#ifdef __cplusplus
/* The virtual slots of the scene. Slots 0-44 come from the scene and widget
 * list base classes; 43-78 are the hooks a stage (ov021-ov026) overrides. In
 * ov020's own vtable (gMicrogamePlayVtable) every hook is empty except
 * introDone (time >= 600 ticks), sessionIntroDone (time >= 240 ticks),
 * startIntro and onSessionStart (both StartPlaySession). The `time`
 * argument is the phase time in 20.12 ticks. */
struct MicrogamePlayScene {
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
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void setUp();                    /* 43 the end of the scene's set-up (021df314): loads the stage's
                                              *    graphics and places its widgets */
    virtual void startIntro();               /* 44 StartPlayIntro, with PLAY_STEP_INTRO;
                                              *    ov020: CallSetupSceneObjectsA */
    virtual int introDone(int time);         /* 45 PLAY_STEP_INTRO */
    virtual void prepareSession();           /* 46 StartPlaySession: the stage as it stands before a session */
    virtual void onRoundStart();             /* 47 StartPlayRound */
    virtual void updateRoundStart(int time); /* 48 every frame of the round's start */
    virtual void showScore();                /* 49 15 ticks into it: the new score (up to 999) */
    virtual void onCommand();                /* 50 the command text comes and the microgame opens */
    virtual void updateCommand(int time);    /* 51 time from the microgame start */
    virtual void onPlay();                   /* 52 the command phase is over */
    virtual void updatePlay(int time);       /* 53 */
    virtual void onTimeUp();                 /* 54 */
    virtual void updateTimeUp(int time);     /* 55 */
    virtual void onResult();                 /* 56 */
    virtual void updateResult(int time);     /* 57 */
    virtual void onWon();                    /* 58 */
    virtual void onLost();                   /* 59 */
    virtual void onWonLife();                /* 60 won the boss (or flag6) with a life to regain */
    virtual void updateWonOutro(int time);   /* 61 */
    virtual void updateLostOutro(int time);  /* 62 */
    virtual void updateWonLifeOutro(int time); /* 63 */
    virtual void onSpeedUp();                /* 64 */
    virtual void updateSpeedUp(int time);    /* 65 */
    virtual void onBoss();                   /* 66 */
    virtual void updateBoss(int time);       /* 67 */
    virtual void onLevelUp();                /* 68 StartPlayLevelUp */
    virtual void updateLevelUp(int time);    /* 69 */
    virtual void onGameOver();               /* 70 */
    virtual void updateGameOver(int time);   /* 71 */
    virtual void onScoreScreen();            /* 72 */
    virtual void updateScoreScreen(int time); /* 73 */
    virtual void onSessionStart();           /* 74 StartPlaySessionIntro;
                                              *    ov020: CallSetupSceneObjectsB */
    virtual int sessionIntroDone(int time);  /* 75 PLAY_STEP_SESSION_INTRO */
    virtual void onPause();                  /* 76 TogglePlayPause */
    virtual void onResume();                 /* 77 */
    virtual void whilePaused();              /* 78 every frame a step sees `paused` */
};
#define PLAY(scene) ((MicrogamePlay *)(scene))
#endif

#endif
