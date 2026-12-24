/* The record player (ov007): the screen that plays records (songs) from
 * the save data. It has a bank row (ten banks of 18 records; the banks'
 * discs can be dragged into a play order), the playlist of the chosen bank
 * with a scroll bar and draggable rows, the transport buttons (play/pause,
 * stop, previous, next, repeat, shuffle, volume and position knobs), a clock
 * and the record's length, and the card of the record that plays (title,
 * texts, tempo), drawn on the sub engine. Notes: the ov007 notes file
 * (later docs/game_menus.md).
 *
 * The scene object derives from SceneBase (wwdiy/scene.h). Its members
 * come from the constructor (ConstructRecordPlayer, not matched yet) and the
 * destructors (DestructRecordPlayer/_021debfc). Only fields that
 * matched code uses are named; the gaps are padding named after their
 * start offset. RECORD_PLAYER_FIELD checks each named field's offset when a
 * source includes this header. C and C++ compatible, plain C types only.
 * Song data: wwdiy/music.h; MusicTiming: wwdiy/music_editor.h. */
#ifndef WWDIY_RECORD_PLAYER_H
#define WWDIY_RECORD_PLAYER_H
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"
#include "wwdiy/music_editor.h"

#define RECORD_PLAYER_CAT2(a, b) a##b
#define RECORD_PLAYER_CAT(a, b) RECORD_PLAYER_CAT2(a, b)
#define RECORD_PLAYER_FIELD(type, field, offset) \
    typedef char RECORD_PLAYER_CAT(record_player_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define RECORD_PLAYER_CHECK(condition) \
    typedef char RECORD_PLAYER_CAT(record_player_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- The loaded record ---------------------------------------------------
 * LoadPlaylistRecord loads a record (SAVE_KIND_RECORD) into the save
 * manager's first work buffer (gSaveManager + 0x3000, data_021a5d24) and
 * keeps a pointer to it in RecordPlayer.record. The first 0x100 bytes are
 * the CreationHeader of wwdiy/save.h; the texts in its title, brand and author fields are
 * named here. */
typedef struct RecordFile {
    unsigned char header0[0x1C];
    /* 0x1C the title, drawn on the card (DrawRecordCardLabels clears byte
     * 0x34 first, so at most 24 bytes). */
    char title[0x35 - 0x1C];
    /* 0x35 a text drawn through FormatCaseBrand on card[3], only when
     * unknownA5 is 0; probably the brand name. 0x47 is cleared first. */
    char text35[0x48 - 0x35];
    /* 0x48 a text drawn on card[1]; probably the creator's name. 0x5A is
     * cleared first. */
    char text48[0x5B - 0x48];
    /* 0x5B a text the DJ screen draws on the sub screen as two lines
     * (SetUpRecordDj); probably the description. 0xA3 is cleared first. */
    char text5B[0xA4 - 0x5B];
    unsigned char padA4;
    /* 0xA5 CreationHeader.state: the animation of card[2], and card[3]
     * (text35) is hidden when it is set. */
    unsigned char unknownA5;
    unsigned char padA6[0x100 - 0xA6];
    MusicSong song;                /* 0x100 */
} RecordFile;
RECORD_PLAYER_FIELD(RecordFile, title, 0x1C);
RECORD_PLAYER_FIELD(RecordFile, text35, 0x35);
RECORD_PLAYER_FIELD(RecordFile, text48, 0x48);
RECORD_PLAYER_FIELD(RecordFile, unknownA5, 0xA5);
RECORD_PLAYER_FIELD(RecordFile, song, 0x100);
RECORD_PLAYER_FIELD(RecordFile, song.tempo, 0x101);
RECORD_PLAYER_FIELD(RecordFile, song.patterns, 0x107);
/* Byte offsets in a record, for code that reads it as bytes. */
#define RECORD_SONG_OFFSET 0x100
#define RECORD_SONG_OPTION_OFFSET 0x100
#define RECORD_SONG_TEMPO_OFFSET 0x101
#define RECORD_SONG_PATTERN_COUNT_OFFSET 0x102
#define RECORD_SONG_PATTERNS_OFFSET 0x107

/* BPM of a record: 60 + 10 * tempo, or 120 for tempo 0xFF. The code reads
 * the tempo unsigned, so the 0xFF test never holds; it is kept as written. */
#define RECORD_DEFAULT_BPM 120

/* ---- Banks and the playlist ---------------------------------------------
 * The records are in ten banks of 18. InitRecordPlayerBanks gives banks 0-4
 * source 0 and pages 0-4, banks 5-9 source 1 and pages 0-4. A record is
 * loaded with StartCreationLoad(gSaveManager, buffer, SAVE_KIND_RECORD,
 * source == 1, page * 18 + slot). */
#define RECORD_BANKS 10
#define RECORD_BANK_SLOTS 18           /* SAVE_ITEM_ROW */
#define RECORD_PLAYLIST_MAX 180        /* RECORD_BANKS * RECORD_BANK_SLOTS */
enum RecordSource {
    RECORD_SOURCE_SAVED = 0,       /* probably the player's own records */
    RECORD_SOURCE_BUILTIN = 1      /* probably the built-in records: 90 = SAVE_ITEMS of them,
                                    * 5 rows of 18 (wwdiy/save.h) */
};
/* Animation of a row's bank icon: page + one of these. */
#define RECORD_ICON_SAVED 108
#define RECORD_ICON_BUILTIN 113

typedef struct RecordBank {
    int source;                    /* +0 enum RecordSource; -1 at construction */
    int page;                      /* +4 0-4 */
    /* +8 the bank's place in the play order of the bank row, 0 first;
     * -1 for a bank that is not shown. Its disc shows place + 1. */
    int position;
} RecordBank;
RECORD_PLAYER_CHECK(sizeof(RecordBank) == 12);

/* What the bank code knows of each record slot (filled by the scene's
 * setup, SetUpRecordPlayer). */
typedef struct RecordSlotInfo {
    char title[0x19];              /* +0x00 RecordFile.title */
    char author[0x13];             /* +0x19 RecordFile.text48 */
    unsigned char length;          /* +0x2C CreationHeader.length in seconds; 0 for an empty slot */
} RecordSlotInfo;
RECORD_PLAYER_CHECK(sizeof(RecordSlotInfo) == 45);

typedef struct RecordEntry {
    int bank;
    int slot;
} RecordEntry;

/* RecordPlayer.selectedBank: 0 plays every shown bank in bank row order,
 * 1-10 only bank n - 1 (BuildRecordBankPlaylist). */
#define RECORD_ALL_BANKS 0

/* RecordPlayer.repeatMode, cycled by CycleRecordRepeatMode (button
 * animations 1, 3, 5). */
enum RecordRepeatMode {
    RECORD_REPEAT_OFF = 0,         /* stop after the last record */
    RECORD_REPEAT_ALL = 1,         /* start the list again */
    RECORD_REPEAT_ONE = 2          /* play the same record again */
};

/* The pause between two records, in 20.12 frames (3 seconds at 60 frames
 * a second); the clock counts it down. */
#define RECORD_GAP_TIME 0xB4000
/* The previous button restarts the record instead when it has played at
 * least this far (timing.position). */
#define RECORD_RESTART_POSITION 0x3C000

/* ---- The list ------------------------------------------------------------ */
#define RECORD_ROW_WIDGETS 6           /* rows drawn: 5 visible and one scrolling in */
#define RECORD_VISIBLE_ROWS 5
#define RECORD_ROW_HEIGHT 16
#define RECORD_LIST_TOP 90             /* y of the first row */
#define RECORD_MARKER_X 124            /* x of list[RECORD_LIST_PLAY_MARKER] */
#define RECORD_SCROLL_FRAMES 8         /* frames of a scroll animation */
#define RECORD_PAGE_SCROLL 80          /* RECORD_VISIBLE_ROWS * RECORD_ROW_HEIGHT */
#define RECORD_REPEAT_DELAY 16         /* frames before a held page scroll repeats */
#define RECORD_ARROW_REPEAT_DELAY 8
/* The scroll bar: the thumb is drawn from up to 9 pieces of 8 pixels
 * starting at y 85, and moves over 151 - (thumbHeight + 2) pixels. */
#define RECORD_THUMB_PIECES 9
#define RECORD_THUMB_TOP 85
#define RECORD_THUMB_BOTTOM 151
#define RECORD_THUMB_PIECE 8
/* The touch area of the list (StartRecordRowDrag, DragRecordListRow). */
#define RECORD_LIST_TOUCH_TOP 0x50
#define RECORD_LIST_TOUCH_BOTTOM 0xA0

/* The sliders: the volume knob moves from x 197 to 243, the position knob
 * from 15 to 119. */
#define RECORD_VOLUME_LEFT 197
#define RECORD_VOLUME_RIGHT 243
#define RECORD_POSITION_LEFT 15
#define RECORD_POSITION_RIGHT 119
#define RECORD_POSITION_WIDTH 104

/* Animation numbers. */
#define RECORD_DIGIT_ANIMATION 80      /* + digit, clock and length digits */
#define RECORD_SLOT_DIGIT_ANIMATION 118 /* + digit, slot numbers in the list */
#define RECORD_TEMPO_ANIMATION 52      /* + tempo, card[4] */
#define RECORD_KNOB_STOPPED 92         /* display[RECORD_DISPLAY_KNOB] */
#define RECORD_KNOB_PLAYING 94
#define RECORD_BEAT_ANIMATION 147      /* beatLights on each beat */
#define RECORD_BEAT_SKIP_ANIMATION 149 /* a light showing this one keeps it */

/* Sound effects (PlaySoundEffect on RecordPlayer.sound). Names say where they
 * are played. */
#define RECORD_SOUND_SCROLL 5
#define RECORD_SOUND_BANK 14
#define RECORD_SOUND_THUMB_RELEASE 45
#define RECORD_SOUND_THUMB_MOVE 46
#define RECORD_SOUND_THUMB_GRAB 44
#define RECORD_SOUND_ROW_GRAB 50
#define RECORD_SOUND_ROW_DROP 51
#define RECORD_SOUND_ON 52             /* shuffle on, repeat on, next, previous */
#define RECORD_SOUND_OFF 53            /* shuffle off, repeat off */
#define RECORD_SOUND_KNOB_GRAB 56
#define RECORD_SOUND_KNOB_RELEASE 57
#define RECORD_SOUND_KNOB_TICK 58      /* a knob passes a mark */
#define RECORD_SOUND_BANK_GRAB 238     /* on soundB; the drop stops it (StopSoundEffect) */
#define RECORD_SOUND_BANK_MOVE 239     /* a dragged disc takes another place */
#define RECORD_SOUND_BANK_DROP 240

/* ---- Callbacks -----------------------------------------------------------
 * gRecordPlayerCallbacks (data_ov007_021e5260): pointers to member
 * functions of the scene, stored in a widget with the adjustment lowered by
 * SCENE_CALLBACK_ADJUST. The entries the matched code stores: */
enum RecordPlayerCallback {
    RECORD_CB_DRAG_VOLUME = 0,      /* 021e2140 DragRecordVolumeSlider */
    RECORD_CB_DRAG_BANK = 3,        /* 021e08f4 HandleRecordTouchInput */
    RECORD_CB_DRAG_POSITION = 7,    /* 021e234c DragRecordPlaybackPosition */
    RECORD_CB_END_SCROLL_UP = 10,   /* 021e1848 ActivateControlResetMotionA */
    RECORD_CB_PLAY = 11,            /* 021e0158 ActivateRecordControls */
    RECORD_CB_PLAY_B = 13,          /* 021e0158, as 11 */
    RECORD_CB_RELEASE_VOLUME = 19,  /* 021e2224 ActivateControlWithSound */
    RECORD_CB_REPEAT_PAGE = 20,     /* 021e1f7c RepeatRecordListPageScroll */
    RECORD_CB_CLEAR = 21,           /* 021e2058 ClearThreeCallbackSlots */
    RECORD_CB_REPEAT_DOWN = 24,     /* 021e1984 ScrollPreviewPageForward */
    RECORD_CB_END_SCROLL_DOWN = 26, /* 021e19ec ActivateControlResetMotionB */
    RECORD_CB_END_SCROLL_DOWN_B = 27, /* 021e19ec */
    RECORD_CB_REPEAT_UP = 28,       /* 021e17e4 ScrollPreviewPageBackward */
    RECORD_CB_END_SCROLL_UP_B = 29, /* 021e1848 */
    RECORD_CB_DRAG_ROW = 31,        /* 021e10e8 HandleRecordLayoutTouch */
    RECORD_CB_DROP_ROW = 32,        /* 021e12f4 (not matched) */
    RECORD_CB_DROP_BANK = 33,       /* 021e0c18 HandleSceneSoundInput */
    RECORD_CB_EXIT = 34,            /* 021e264c ShutdownSceneAndExit */
    RECORD_CB_PAUSE = 36,           /* 021e0218 UpdateSceneControls_021e0218 */
    RECORD_CB_RELEASE_THUMB = 37,   /* 021e1d68 ReleaseRecordListDrag */
    RECORD_CB_DRAG_THUMB = 39,      /* 021e1b84 DragRecordScrollThumb */
    RECORD_CB_RELEASE_POSITION = 41, /* 021e24d0 ActivateMenuButtonWithSound */
    RECORD_CB_CLEAR_B = 44          /* 021e2058, as 21 */
};
#define RECORD_PLAYER_CALLBACKS 63
#define gRecordPlayerCallbacks target_021e5260
/* Stores entry `index` of gRecordPlayerCallbacks in a callback field. */
#define RECORD_SET_CALLBACK(field, index) do { \
    SceneCallback entry_ = gRecordPlayerCallbacks[index]; \
    entry_.adjust -= SCENE_CALLBACK_ADJUST; \
    (field) = entry_; } while (0)

/* ---- Widgets -------------------------------------------------------------
 * The 0x170-byte sprite widget (SceneSprite of wwdiy/scene.h, MusicWidget
 * of wwdiy/music_editor.h), with the callback fields this screen uses. */
typedef struct RecordSprite {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[8];       /* 0x24 */
    unsigned char pad2C[0x58 - 0x2C];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C called every frame while set (drags, held buttons) */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback press;           /* 0x6C press handler */
    SceneCallback release;         /* 0x74 run when the stylus is lifted; the handlers clear
                                    *      step and release */
    /* 0x7C the scroll arrows and the page area set it with release;
     * probably run when the stylus slides off the widget. */
    SceneCallback leave;
    unsigned char pad84[0xB4 - 0x84];
    SceneCallback done;            /* 0xB4 */
    unsigned char id;              /* 0xBC index of the widget in its array */
    unsigned char padBD[0xC8 - 0xBD];
    unsigned char image[0xDE - 0xC8]; /* 0xC8 the sprite image (SetSpriteAnimationIndex) */
    /* 0xDE MusicWidget.priority: the bank discs get their play position + 1,
     * a dragged disc 0; probably a draw priority. */
    unsigned char priority;
    unsigned char padDF[0xFC - 0xDF];
    /* 0xFC probably the time per frame of the image's animation (20.12, 0x1000
     * normal); SetRecordBeatSpeed scales it by the record's BPM / 120. */
    int animationSpeed;
    unsigned char pad100[0x140 - 0x100];
    short animation;               /* 0x140 the image's animation index */
    unsigned char pad142[0x164 - 0x142];
    unsigned short attributes;     /* 0x164 bits 12-15 the palette */
    unsigned char pad166[0x170 - 0x166];
} RecordSprite;
RECORD_PLAYER_FIELD(RecordSprite, x, 0x14);
RECORD_PLAYER_FIELD(RecordSprite, y, 0x16);
RECORD_PLAYER_FIELD(RecordSprite, step, 0x5C);
RECORD_PLAYER_FIELD(RecordSprite, press, 0x6C);
RECORD_PLAYER_FIELD(RecordSprite, release, 0x74);
RECORD_PLAYER_FIELD(RecordSprite, leave, 0x7C);
RECORD_PLAYER_FIELD(RecordSprite, done, 0xB4);
RECORD_PLAYER_FIELD(RecordSprite, id, 0xBC);
RECORD_PLAYER_FIELD(RecordSprite, image, 0xC8);
RECORD_PLAYER_FIELD(RecordSprite, priority, 0xDE);
RECORD_PLAYER_FIELD(RecordSprite, animationSpeed, 0xFC);
RECORD_PLAYER_FIELD(RecordSprite, animation, 0x140);
RECORD_PLAYER_FIELD(RecordSprite, attributes, 0x164);
RECORD_PLAYER_CHECK(sizeof(RecordSprite) == 0x170);
#define RECORD_SPRITE_PALETTE_MASK 0xF000

/* Layout records of the widget arrays (as ArrangementLayout in
 * wwdiy/music_editor.h): 0x40 bytes, x at +2 and y at +4. The code reads
 * the tables through symbols inside them as well (StartRecordRowDrag_data_021e5f02,
 * _021e5f04, _021e6000 ...), so a source declares the symbol the retail
 * code loads. */
typedef struct RecordLayout {
    short unknown0;                /* 0x0 16 */
    short x;                       /* 0x2 */
    short y;                       /* 0x4 */
    short unknown6;
    short animation;               /* 0x8 */
    unsigned char padA[0x40 - 0xA];
} RecordLayout;
RECORD_PLAYER_CHECK(sizeof(RecordLayout) == 0x40);
/* x of each place of the bank row, by number of shown banks:
 * gRecordBankX[count - 1][position] (data_ov007_021e5478, ten pointers
 * into 021e4178-021e41dc). */
#define gRecordBankX target_021e5478
/* Layouts: the transport buttons (021e57c0), the clock (021e59c0), the
 * bank row (021e5c00) and the list (021e5f00). */
#define gRecordButtonLayout target_021e57c0
#define gRecordClockLayout target_021e59c0
#define gRecordBankLayout target_021e5c00
#define gRecordListLayout target_021e5f00
/* NNS_SndPlayerSetTrackPan values of the pan indexes 0-4, and
 * NNS_SndPlayerSetVolume values of the volume indexes 0-4. */
#define gRecordPanValues target_021e41f0      /* -64, -32, 0, 32, 64 */
#define gRecordVolumeValues target_021e41f8   /* 0, 32, 64, 96, 127 */

/* buttons (table gRecordButtonLayout), with their press handlers. */
enum RecordButton {
    RECORD_BUTTON_EXIT = 0,        /* StartFadeAndSetCursor_021e03ac */
    RECORD_BUTTON_PLAY = 1,        /* ActivateRecordControls; pause while playing */
    RECORD_BUTTON_STOP = 2,        /* ResetSceneObjectAndRefresh */
    RECORD_BUTTON_NEXT = 3,        /* ResetSceneObjectAndPlaySound */
    RECORD_BUTTON_PREVIOUS = 4,    /* ActivateRecordButtonAndRefresh */
    RECORD_BUTTON_REPEAT = 5,      /* HandleRecordButtonSound */
    RECORD_BUTTON_SHUFFLE = 6,     /* ToggleRecordShuffle */
    RECORD_BUTTON_VOLUME = 7,      /* HandleTouchButtonPress: the volume knob */
    RECORD_BUTTONS = 8
};
/* display (table gRecordClockLayout). */
enum RecordDisplay {
    RECORD_DISPLAY_CLOCK = 0,      /* 0-2: minutes, tens and ones of seconds played */
    RECORD_DISPLAY_LENGTH = 3,     /* 3-5: the same for the record's length */
    RECORD_DISPLAY_POSITION_BAR = 6, /* SetRecordPlaybackPosition */
    RECORD_DISPLAY_KNOB = 7,       /* position knob, x RECORD_POSITION_LEFT-RIGHT */
    RECORD_DISPLAY_GAP = 8,        /* shown while the gap before the next record runs */
    RECORD_DISPLAYS = 9
};
/* banks (table gRecordBankLayout). */
#define RECORD_BANK_ALL 0              /* the "all banks" tab */
#define RECORD_BANK_DISC 1             /* 1-10: the disc of bank n - 1 */
#define RECORD_BANK_CURSOR 11          /* moved to the chosen tab */
#define RECORD_BANK_WIDGETS 12
#define RECORD_BANK_Y 44               /* y of the discs in the bank row */
/* list (table gRecordListLayout); row is 0-5, the row widget. */
#define RECORD_LIST_ICON 0             /* + row: the bank icon */
#define RECORD_LIST_TENS 6             /* + 2 * row: the slot number's tens */
#define RECORD_LIST_ONES 7             /* + 2 * row */
#define RECORD_LIST_TITLE_A 18         /* + row: three pieces of the title */
#define RECORD_LIST_TITLE_B 24
#define RECORD_LIST_TITLE_C 30
#define RECORD_LIST_HIGHLIGHT 36       /* on the current record's row */
#define RECORD_LIST_PLAY_MARKER 37     /* likewise, at x RECORD_MARKER_X */
#define RECORD_LIST_ROW_TOUCH 38       /* 38-42: touch areas of the 5 rows */
#define RECORD_LIST_DRAG_LABEL 43      /* 43-45: the dragged row */
#define RECORD_LIST_DROP_MARKER 46     /* where a dragged row would go */
#define RECORD_LIST_PAGE_AREA 47       /* StartRecordListPageScroll */
#define RECORD_LIST_UP 48              /* ScrollListUp */
#define RECORD_LIST_DOWN 49            /* ScrollListDown */
#define RECORD_LIST_THUMB 50           /* 50-58: the scroll thumb's pieces */
#define RECORD_LIST_THUMB_TOP 59
#define RECORD_LIST_THUMB_BOTTOM 60
#define RECORD_LIST_WIDGETS 61
/* card: the current record's card (sub engine). */
enum RecordCard {
    RECORD_CARD_TITLE = 0,         /* DrawSpriteText of RecordFile.title */
    RECORD_CARD_TEXT48 = 1,        /* RecordFile.text48 */
    RECORD_CARD_A5 = 2,            /* animation RecordFile.unknownA5 */
    RECORD_CARD_TEXT35 = 3,        /* RecordFile.text35, hidden when unknownA5 is set */
    RECORD_CARD_TEMPO = 4,         /* animation RECORD_TEMPO_ANIMATION + tempo */
    RECORD_CARD_OPTION = 5,        /* animation 71 and shown when the song's option
                                    * byte is set, 72 and hidden otherwise */
    RECORD_CARDS = 6
};
#define RECORD_LEVEL_BARS 4            /* bars per track in the level meters */

/* ---- The scene -------------------------------------------------------- */
typedef struct RecordPlayer {
    SceneBase base;
    /* 0x24C8 freed by ShutdownSceneResources_021e009c. */
    SceneSpriteSet spriteFiles;
    unsigned char tiles[0x14];     /* 0x24D8 ReleaseTilemapCells, DestructImageBufferC */
    SceneList buttonList;          /* 0x24EC */
    RecordSprite buttons[RECORD_BUTTONS]; /* 0x25C4 enum RecordButton */
    SceneList displayList;         /* 0x3144 */
    RecordSprite display[RECORD_DISPLAYS]; /* 0x321C enum RecordDisplay */
    SceneList bankList;            /* 0x3F0C */
    RecordSprite banks[RECORD_BANK_WIDGETS]; /* 0x3FE4 RECORD_BANK_* */
    SceneList listList;            /* 0x5124 */
    RecordSprite list[RECORD_LIST_WIDGETS]; /* 0x51FC RECORD_LIST_* */
    SceneList speakerList;         /* 0xA9AC */
    /* 0xAA84 lit when a note plays: [0] for pan 0-2 (left), [1] for 2-4. */
    RecordSprite speakers[2];
    SceneList beatList;            /* 0xAD64 */
    /* 0xAE3C animated while playing, at the record's tempo (animationSpeed);
     * restarted on every beat. */
    RecordSprite beatSprites[2];
    SceneList playingList;         /* 0xB11C */
    RecordSprite playingSprite;    /* 0xB1F4 animation 1 while playing, 0 when stopped */
    SceneList lightList;           /* 0xB364 */
    RecordSprite beatLights[16];   /* 0xB43C RECORD_BEAT_ANIMATION on each beat */
    SceneList meterList;           /* 0xCB3C */
    /* 0xCC14 level meters, [track][bar]: bar b shows while
     * levels[track] >> 12 >= b (UpdateRecordLevelMeters). */
    RecordSprite meters[MUSIC_TRACKS][RECORD_LEVEL_BARS];
    SceneList cardList;            /* 0xE8D4 */
    RecordSprite card[RECORD_CARDS]; /* 0xE9AC enum RecordCard */
    /* 0xF24C the screen fade: the exit button shows it and its `done`
     * runs ShutdownSceneAndExit. */
    SceneFade fade;
    /* 0xF328 sound handles of the four melodic tracks (sequence players
     * 11-14) and of the rhythm track (player 15). */
    unsigned char voices[MUSIC_MELODIC_TRACKS][8];
    unsigned char drumVoice[8];    /* 0xF348 */
    unsigned char sound[8];        /* 0xF350 the screen's sound effects */
    unsigned char soundB[8];       /* 0xF358 bank drags */
    RecordBank recordBanks[RECORD_BANKS]; /* 0xF360 */
    int shownBanks;                /* 0xF3D8 banks with a position (gRecordBankX row) */
    RecordSlotInfo slots[RECORD_BANKS][RECORD_BANK_SLOTS]; /* 0xF3DC */
    int selectedBank;              /* 0x11380 RECORD_ALL_BANKS or bank + 1 */
    int playlistCount;             /* 0x11384 */
    RecordEntry playlist[RECORD_PLAYLIST_MAX]; /* 0x11388 the records of selectedBank */
    int unknown11928;              /* 0x11928 cleared when a bank is chosen */
    /* 0x1192C the list's scroll in pixels: UpdateRecordList moves it
     * from scrollFrom to scrollTarget in scrollFrames frames. */
    int scroll;
    int scrollTarget;              /* 0x11930 */
    int scrollFrom;                /* 0x11934 */
    int scrollMax;                 /* 0x11938 (playlistCount - 5) * 16, at least 0 */
    int scrollFrames;              /* 0x1193C frames left of the scroll animation */
    int firstRow;                  /* 0x11940 scroll / 16 when the rows were assigned */
    int rowItems[RECORD_ROW_WIDGETS]; /* 0x11944 the list position each row widget shows */
    int dragItem;                  /* 0x1195C list position of the dragged row */
    int dropItem;                  /* 0x11960 where it would go; -1 nowhere */
    int thumbHeld;                 /* 0x11964 the scroll thumb is being dragged */
    /* 0x11968 per list position, a y offset in pixels that shrinks to 0 over
     * rowSettleFrames (rows moving after a drop). */
    int rowOffsets[RECORD_PLAYLIST_MAX];
    int rowSettleFrames;           /* 0x11C38 */
    unsigned char playing;         /* 0x11C3C */
    unsigned char pad11C3D[3];
    int current;                   /* 0x11C40 index into order of the record playing */
    /* 0x11C44 the play order: order[i] is the playlist index (list row)
     * played i-th. BuildRecordPlayOrder resets it to the identity; shuffle
     * reorders the playlist itself. Probably changed by dropping a dragged
     * row (func_ov007_021e12f4, not matched). */
    int order[RECORD_PLAYLIST_MAX];
    MusicTiming timing;            /* 0x11F14 option, BPM, step, position of the record */
    int gapTime;                   /* 0x11F30 RECORD_GAP_TIME counting down; 0 none */
    int volume;                    /* 0x11F34 0-0x1000 */
    int repeatMode;                /* 0x11F38 enum RecordRepeatMode */
    unsigned char shuffle;         /* 0x11F3C */
    unsigned char pad11F3D[3];
    /* 0x11F40 per track, the level the meters show (20.12, at most 4): the
     * volume index of a note when it plays, then falling 0x400 a frame. */
    int levels[MUSIC_TRACKS];
    int touchX;                    /* 0x11F54 where the current drag started */
    int touchY;                    /* 0x11F58 */
    int volumeKnobX;               /* 0x11F5C the volume knob's x when its drag started */
    int positionKnobX;             /* 0x11F60 likewise for the position knob */
    unsigned char positionHeld;    /* 0x11F64 the position knob is being dragged */
    unsigned char pad11F65[3];
    int thumbY;                    /* 0x11F68 the thumb's y when its drag started */
    int dragLabelX;                /* 0x11F6C the dragged row's start position */
    int dragLabelY;                /* 0x11F70 */
    int bankX;                     /* 0x11F74 the dragged disc's start position */
    int bankY;                     /* 0x11F78 */
    int repeatDelay;               /* 0x11F7C frames until a held scroll repeats */
    int thumbHeight;               /* 0x11F80 8 + 64 * min(5 / playlistCount, 1) */
    int thumbPieces;               /* 0x11F84 thumbHeight / 8 */
    int thumbPieceY[RECORD_THUMB_PIECES]; /* 0x11F88 y of each piece at scroll 0 */
    int thumbRange;                /* 0x11FAC pixels the thumb moves */
    RecordFile *record;            /* 0x11FB0 the loaded record; null none */
    unsigned char unknown11FB4;
    /* 0x11FB5 set when a record is loaded, cleared at the start of each
     * update: the list rows are not redrawn in that frame. */
    unsigned char recordLoaded;
    unsigned char pad11FB6[2];
    /* 0x11FB8 per record (bank * 18 + slot), its title drawn in three
     * pieces for the list rows and once for the card. */
    CanvasSurface rowTitles[3][RECORD_PLAYLIST_MAX];
    CanvasSurface cardTitles[RECORD_PLAYLIST_MAX]; /* 0x17418 */
    /* 0x19038 set when the thumb stops moving and the move sound was
     * stopped (StopSoundEffect 1), cleared when it moves again. */
    unsigned char thumbStill;
    unsigned char pad19039[3];
    int dragLastX;                 /* 0x1903C the dragged row's last position */
    int dragLastY;                 /* 0x19040 */
    int dragLastScroll;            /* 0x19044 the scroll at the last drag frame */
    unsigned char unknown19048;    /* 0x19048 cleared when a row drag starts */
    unsigned char pad19049[3];
    int positionTickX;             /* 0x1904C the position knob's last x; -1 none */
    unsigned char rowHeld;         /* 0x19050 a list row is being dragged */
    unsigned char pad19051[3];
    /* 0x19054 the virtual base: a subclass would put it elsewhere, so the
     * code finds it through vtable[-3]. */
} RecordPlayer;
RECORD_PLAYER_FIELD(RecordPlayer, spriteFiles, 0x24C8);
RECORD_PLAYER_FIELD(RecordPlayer, tiles, 0x24D8);
RECORD_PLAYER_FIELD(RecordPlayer, buttonList, 0x24EC);
RECORD_PLAYER_FIELD(RecordPlayer, buttons, 0x25C4);
RECORD_PLAYER_FIELD(RecordPlayer, buttons[RECORD_BUTTON_PLAY].press, 0x27A0);
RECORD_PLAYER_FIELD(RecordPlayer, displayList, 0x3144);
RECORD_PLAYER_FIELD(RecordPlayer, display, 0x321C);
RECORD_PLAYER_FIELD(RecordPlayer, display[RECORD_DISPLAY_KNOB].x, 0x3C40);
RECORD_PLAYER_FIELD(RecordPlayer, display[RECORD_DISPLAY_KNOB].image, 0x3CF4);
RECORD_PLAYER_FIELD(RecordPlayer, display[RECORD_DISPLAY_GAP], 0x3D9C);
RECORD_PLAYER_FIELD(RecordPlayer, bankList, 0x3F0C);
RECORD_PLAYER_FIELD(RecordPlayer, banks, 0x3FE4);
RECORD_PLAYER_FIELD(RecordPlayer, banks[1].priority, 0x4232);
RECORD_PLAYER_FIELD(RecordPlayer, banks[RECORD_BANK_CURSOR], 0x4FB4);
RECORD_PLAYER_FIELD(RecordPlayer, listList, 0x5124);
RECORD_PLAYER_FIELD(RecordPlayer, list, 0x51FC);
RECORD_PLAYER_FIELD(RecordPlayer, list[RECORD_LIST_PLAY_MARKER], 0x872C);
RECORD_PLAYER_FIELD(RecordPlayer, list[RECORD_LIST_DRAG_LABEL].x, 0x8FE0);
RECORD_PLAYER_FIELD(RecordPlayer, list[RECORD_LIST_DROP_MARKER], 0x941C);
RECORD_PLAYER_FIELD(RecordPlayer, list[RECORD_LIST_THUMB].y, 0x99F2);
RECORD_PLAYER_FIELD(RecordPlayer, list[RECORD_LIST_THUMB_TOP], 0xA6CC);
RECORD_PLAYER_FIELD(RecordPlayer, list[RECORD_LIST_THUMB_BOTTOM], 0xA83C);
RECORD_PLAYER_FIELD(RecordPlayer, speakerList, 0xA9AC);
RECORD_PLAYER_FIELD(RecordPlayer, speakers, 0xAA84);
RECORD_PLAYER_FIELD(RecordPlayer, beatList, 0xAD64);
RECORD_PLAYER_FIELD(RecordPlayer, beatSprites, 0xAE3C);
RECORD_PLAYER_FIELD(RecordPlayer, beatSprites[0].animationSpeed, 0xAF38);
RECORD_PLAYER_FIELD(RecordPlayer, playingList, 0xB11C);
RECORD_PLAYER_FIELD(RecordPlayer, playingSprite, 0xB1F4);
RECORD_PLAYER_FIELD(RecordPlayer, lightList, 0xB364);
RECORD_PLAYER_FIELD(RecordPlayer, beatLights, 0xB43C);
RECORD_PLAYER_FIELD(RecordPlayer, meterList, 0xCB3C);
RECORD_PLAYER_FIELD(RecordPlayer, meters, 0xCC14);
RECORD_PLAYER_FIELD(RecordPlayer, cardList, 0xE8D4);
RECORD_PLAYER_FIELD(RecordPlayer, card, 0xE9AC);
RECORD_PLAYER_FIELD(RecordPlayer, card[RECORD_CARD_OPTION].image, 0xF1A4);
RECORD_PLAYER_FIELD(RecordPlayer, fade, 0xF24C);
RECORD_PLAYER_FIELD(RecordPlayer, fade.done, 0xF300);
RECORD_PLAYER_FIELD(RecordPlayer, voices, 0xF328);
RECORD_PLAYER_FIELD(RecordPlayer, drumVoice, 0xF348);
RECORD_PLAYER_FIELD(RecordPlayer, sound, 0xF350);
RECORD_PLAYER_FIELD(RecordPlayer, soundB, 0xF358);
RECORD_PLAYER_FIELD(RecordPlayer, recordBanks, 0xF360);
RECORD_PLAYER_FIELD(RecordPlayer, shownBanks, 0xF3D8);
RECORD_PLAYER_FIELD(RecordPlayer, slots, 0xF3DC);
RECORD_PLAYER_FIELD(RecordPlayer, slots[0][0].length, 0xF408);
RECORD_PLAYER_FIELD(RecordPlayer, selectedBank, 0x11380);
RECORD_PLAYER_FIELD(RecordPlayer, playlistCount, 0x11384);
RECORD_PLAYER_FIELD(RecordPlayer, playlist, 0x11388);
RECORD_PLAYER_FIELD(RecordPlayer, unknown11928, 0x11928);
RECORD_PLAYER_FIELD(RecordPlayer, scroll, 0x1192C);
RECORD_PLAYER_FIELD(RecordPlayer, scrollFrames, 0x1193C);
RECORD_PLAYER_FIELD(RecordPlayer, firstRow, 0x11940);
RECORD_PLAYER_FIELD(RecordPlayer, rowItems, 0x11944);
RECORD_PLAYER_FIELD(RecordPlayer, dragItem, 0x1195C);
RECORD_PLAYER_FIELD(RecordPlayer, thumbHeld, 0x11964);
RECORD_PLAYER_FIELD(RecordPlayer, rowOffsets, 0x11968);
RECORD_PLAYER_FIELD(RecordPlayer, rowSettleFrames, 0x11C38);
RECORD_PLAYER_FIELD(RecordPlayer, playing, 0x11C3C);
RECORD_PLAYER_FIELD(RecordPlayer, current, 0x11C40);
RECORD_PLAYER_FIELD(RecordPlayer, order, 0x11C44);
RECORD_PLAYER_FIELD(RecordPlayer, timing, 0x11F14);
RECORD_PLAYER_FIELD(RecordPlayer, timing.position, 0x11F28);
RECORD_PLAYER_FIELD(RecordPlayer, gapTime, 0x11F30);
RECORD_PLAYER_FIELD(RecordPlayer, shuffle, 0x11F3C);
RECORD_PLAYER_FIELD(RecordPlayer, levels, 0x11F40);
RECORD_PLAYER_FIELD(RecordPlayer, touchX, 0x11F54);
RECORD_PLAYER_FIELD(RecordPlayer, positionHeld, 0x11F64);
RECORD_PLAYER_FIELD(RecordPlayer, thumbY, 0x11F68);
RECORD_PLAYER_FIELD(RecordPlayer, bankX, 0x11F74);
RECORD_PLAYER_FIELD(RecordPlayer, repeatDelay, 0x11F7C);
RECORD_PLAYER_FIELD(RecordPlayer, thumbPieceY, 0x11F88);
RECORD_PLAYER_FIELD(RecordPlayer, thumbRange, 0x11FAC);
RECORD_PLAYER_FIELD(RecordPlayer, record, 0x11FB0);
RECORD_PLAYER_FIELD(RecordPlayer, recordLoaded, 0x11FB5);
RECORD_PLAYER_FIELD(RecordPlayer, rowTitles, 0x11FB8);
RECORD_PLAYER_FIELD(RecordPlayer, rowTitles[1], 0x13BD8);
RECORD_PLAYER_FIELD(RecordPlayer, rowTitles[2], 0x157F8);
RECORD_PLAYER_FIELD(RecordPlayer, cardTitles, 0x17418);
RECORD_PLAYER_FIELD(RecordPlayer, thumbStill, 0x19038);
RECORD_PLAYER_FIELD(RecordPlayer, dragLastX, 0x1903C);
RECORD_PLAYER_FIELD(RecordPlayer, unknown19048, 0x19048);
RECORD_PLAYER_FIELD(RecordPlayer, positionTickX, 0x1904C);
RECORD_PLAYER_FIELD(RecordPlayer, rowHeld, 0x19050);
RECORD_PLAYER_CHECK(sizeof(RecordPlayer) == 0x19054);
#define RECORD_PLAYER_VIRTUAL_BASE 0x19054
/* Offsets for code that addresses the scene as bytes (where member access
 * compiles differently; each source says so). */
#define RECORD_PLAYER_BANK_PRIORITY_OFFSET 0x40C2 /* banks[0].priority */
#define RECORD_PLAYER_BANKS_OFFSET 0xF360
#define RECORD_PLAYER_PLAYLIST_OFFSET 0x11388
#define RECORD_PLAYER_LEVELS_OFFSET 0x11F40
#define RECORD_SPRITE_SIZE 0x170          /* sizeof(RecordSprite), as a signed int */
RECORD_PLAYER_FIELD(RecordPlayer, banks[0].priority, RECORD_PLAYER_BANK_PRIORITY_OFFSET);
RECORD_PLAYER_FIELD(RecordPlayer, recordBanks, RECORD_PLAYER_BANKS_OFFSET);
RECORD_PLAYER_FIELD(RecordPlayer, playlist, RECORD_PLAYER_PLAYLIST_OFFSET);
RECORD_PLAYER_FIELD(RecordPlayer, levels, RECORD_PLAYER_LEVELS_OFFSET);
RECORD_PLAYER_CHECK(sizeof(RecordSprite) == RECORD_SPRITE_SIZE);

/* The field +0x1C of the virtual base, found through the offset in
 * vtable[-3]: the time of one frame (20.12), as in ov020
 * (PLAY_VIRTUAL_BASE_TIME of wwdiy/microgame_play.h). */
#define RECORD_PLAYER_FRAME_TIME_OFFSET 0x1C

#endif
