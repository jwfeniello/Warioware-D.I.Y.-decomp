/* The record DJ screen of ov027, class CRPlay (RTTI name "6CRPlay"; its
 * files are in Menu/RPlay: RPlayB/RPlayO graphics, the backgrounds
 * RPlayDJ0.NSCR and RPlayDJ1.NSCR, RPlay.NCER/NANR). Scene mode 25. It plays
 * the record (a kind 1 creation, SAVE_KIND_RECORD of wwdiy/save.h) that the
 * save manager holds in writeRecord, on a turntable that can be scratched,
 * with play/pause and stop, a loop button, the 24 patterns as buttons, a
 * mute button per track, volume and pitch faders, a choice of four sound
 * output effects with their level, and four sample pads in five banks. The
 * sub screen shows the record's card, speakers and level meters. Notes:
 * the ov027 notes file (later docs/game_menus.md).
 *
 * The shop (ov002, StartItemPlayer), the record maker's home
 * screen (ov013) and the transfer code (ov005, TryProduct)
 * open it with RequestSceneMode(manager, 25); for a game they open mode 19
 * and for a comic mode 27 (wwdiy/comic_player.h).
 *
 * RecordDj derives from SceneBase (wwdiy/scene.h); its own members start at
 * 0x24C8. The members come from the constructor (ConstructRecordDj)
 * and the destructors (DestructRecordDj, DeletingSceneDestructor_
 * 021de98c); the setup (func_ov027_021dece0, not matched) shows what most
 * of the widgets are. Only fields that matched code uses are named; the
 * gaps are padding named after their start offset. RECORD_DJ_FIELD checks
 * each named field's offset when a source includes this header. C and C++
 * compatible, plain C types only. RecordFile: wwdiy/record_player.h;
 * MusicTiming: wwdiy/music_editor.h. */
#ifndef WWDIY_RECORD_DJ_H
#define WWDIY_RECORD_DJ_H
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"
#include "wwdiy/record_player.h"
#include "wwdiy/save.h"

#define RECORD_DJ_CAT2(a, b) a##b
#define RECORD_DJ_CAT(a, b) RECORD_DJ_CAT2(a, b)
#define RECORD_DJ_FIELD(type, field, offset) \
    typedef char RECORD_DJ_CAT(record_dj_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define RECORD_DJ_CHECK(condition) \
    typedef char RECORD_DJ_CAT(record_dj_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- The record ----------------------------------------------------------
 * The record played is SaveManagerHigh.writeRecord (wwdiy/save.h), a
 * RecordFile (wwdiy/record_player.h). The code reaches it through
 * gSaveManagerHigh or through its own symbol, data_021cb850 (gSaveWriteRecord,
 * as in wwdiy/record_home.h); sources keep the symbol the retail code uses. */
#define gSaveWriteRecord target_021cb850
#ifdef __cplusplus
extern "C" {
#endif
extern SaveManagerHigh gSaveManagerHigh;
extern RecordFile *gSaveWriteRecord;
#ifdef __cplusplus
}
#endif
#define RECORD_DJ_RECORD ((RecordFile *)gSaveManagerHigh.writeRecord)
/* A signed char member of the song read as an unsigned byte, as the retail
 * code reads pattern_count and tempo. */
#define RECORD_DJ_UBYTE(member) (*(unsigned char *)&(member))

/* ---- Callbacks -----------------------------------------------------------
 * gRecordDjCallbacks (data_ov027_021e2180, 61 entries): pointers to member
 * functions of the scene. A stored copy has the adjustment lowered by
 * SCENE_CALLBACK_ADJUST (SceneCallback in wwdiy/scene.h); the press handlers
 * of the layout tables are copied by the static init (__sinit_ov027_021e1bf4).
 * Entries 0-4, 11, 13-15, 29, 32, 34, 39, 44, 46 and 52-60 are all
 * SelectRecordDjPattern (one per pattern button); the others: */
enum RecordDjCallback {
    RECORD_DJ_CB_BANK_UP = 5,          /* 021e0224 ChangeSoundPreviewBank (pads[8]) */
    RECORD_DJ_CB_PAD_2 = 6,            /* 021e04c4 PlaySelectedSoundPreview */
    RECORD_DJ_CB_PRESS_PLAY = 7,       /* 021e0684 UpdateSceneControls_021e0684 (layout) */
    RECORD_DJ_CB_RELEASE_DISC = 8,     /* 021e08ec ClearCallbacksAndSceneFlag */
    RECORD_DJ_CB_PRESS_DISC = 9,       /* 021e0740 BeginTouchDialInput */
    RECORD_DJ_CB_RELEASE_PITCH = 10,   /* 021dfee8 ResetObjectAndPlaySound_B */
    RECORD_DJ_CB_RELEASE_EFFECT = 12,  /* 021e00e8 ResetObjectAndPlaySound_C */
    RECORD_DJ_CB_GRAB_VOLUME = 16,     /* 021dfaac HandleTouchButtonPress_Field53644 */
    RECORD_DJ_CB_BANK_DOWN = 17,       /* 021e0224 ChangeSoundPreviewBank (pads[9]) */
    RECORD_DJ_CB_PAD_0 = 18,           /* 021e04c4 PlaySelectedSoundPreview */
    RECORD_DJ_CB_LABEL_DONE = 19,      /* 021e10dc ResetSelectionWidgetPositions */
    RECORD_DJ_CB_EXIT = 20,            /* 021e100c ShutdownSceneAndExit_021e100c */
    RECORD_DJ_CB_GRAB_EFFECT = 21,     /* 021dff40 HandleTouchButtonPress_Field53652 */
    RECORD_DJ_CB_TOGGLE_RHYTHM = 22,   /* 021df97c ToggleEntryFlagAndPlaySound */
    RECORD_DJ_CB_PLAY = 23,            /* 021e0684, stored by the pause handler */
    RECORD_DJ_CB_PLAY_B = 24,          /* 021e0684, stored by the stop handler */
    RECORD_DJ_CB_PAD_1 = 25,           /* 021e04c4 */
    RECORD_DJ_CB_DRAG_EFFECT = 26,     /* 021dffec HandleProfileTouchInput */
    RECORD_DJ_CB_BANK_ARRANGED = 27,   /* 021e037c ArrangeSoundPreviewBank */
    RECORD_DJ_CB_DRAG_PITCH = 28,      /* 021dfd40 DragPlaybackPitchSlider */
    RECORD_DJ_CB_DRAG_VOLUME = 30,     /* 021dfb58 HandleProfileSliderDrag */
    RECORD_DJ_CB_RELEASE_VOLUME = 31,  /* 021dfc3c ResetObjectAndPlaySound_A */
    RECORD_DJ_CB_GRAB_PITCH = 33,      /* 021dfc94 HandleTouchButtonPress_Field53648 */
    RECORD_DJ_CB_TOGGLE_LOOP = 35,     /* 021df9f8 HandleButtonPressWithSound */
    RECORD_DJ_CB_PAD_3 = 36,           /* 021e04c4 */
    RECORD_DJ_CB_STOP = 37,            /* 021e0598 RestartSelectedSoundItem */
    RECORD_DJ_CB_PRESS_EXIT = 38,      /* 021e0928 StartFadeAndSetCursor_021e0928 */
    RECORD_DJ_CB_EFFECT_3 = 40,        /* 40-43: 021e0140 SelectAudioPlaybackMode, buttons 4-1 */
    RECORD_DJ_CB_DRAG_DISC = 45,       /* 021e0858 UpdateTouchDialAngle */
    RECORD_DJ_CB_TOGGLE_TRACK_3 = 47,  /* 47-50: 021df97c, track buttons 3-0 */
    RECORD_DJ_CB_PAUSE = 51            /* 021e06e0 ConfigureSceneControl */
};
#define RECORD_DJ_CALLBACKS 61
#define gRecordDjCallbacks target_021e2180
#ifdef __cplusplus
extern "C" {
#endif
extern SceneCallback gRecordDjCallbacks[];
#ifdef __cplusplus
}
#endif
/* Stores entry `index` of gRecordDjCallbacks in a callback field. */
#define RECORD_DJ_SET_CALLBACK(field, index) do { \
    SceneCallback entry_ = gRecordDjCallbacks[index]; \
    entry_.adjust -= SCENE_CALLBACK_ADJUST; \
    (field) = entry_; } while (0)

/* ---- Widgets -------------------------------------------------------------
 * The 0x170-byte sprite widget (SceneSprite of wwdiy/scene.h, RecordSprite
 * of wwdiy/record_player.h), with the fields this screen uses. */
typedef struct RecordDjSprite {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 SCENE_CONTROL_LOCKED */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[8];       /* 0x24 its keyframe animation (UpdateAnimationTimer) */
    unsigned char pad2C[0x58 - 0x2C];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C called every frame while set (drags) */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback press;           /* 0x6C press handler */
    SceneCallback release;         /* 0x74 run when the stylus is lifted */
    unsigned char pad7C[0xB4 - 0x7C];
    SceneCallback done;            /* 0xB4 called when its motion ends */
    unsigned char id;              /* 0xBC index of the widget in its array */
    unsigned char padBD[0xC8 - 0xBD];
    /* 0xC8 the sprite image (SetSpriteAnimationIndex, GetSpriteTileNumber). */
    unsigned char image[0xDC - 0xC8];
    /* 0xDC the image's rotation, 0x10000 a turn (the disc; applied by
     * UpdateSpriteImageMatrix, whose name looks wrong). */
    unsigned short rotation;
    /* 0xDE MusicWidget.priority: the setup gives the pads 0-2, probably a
     * draw priority. */
    unsigned char priority;
    unsigned char affine : 1;      /* 0xDF SpriteImage.affine: drawn with its matrix (the disc) */
    unsigned char flagsDF : 7;
    unsigned char padE0[0x170 - 0xE0];
} RecordDjSprite;
RECORD_DJ_FIELD(RecordDjSprite, x, 0x14);
RECORD_DJ_FIELD(RecordDjSprite, y, 0x16);
RECORD_DJ_FIELD(RecordDjSprite, flags, 0x20);
RECORD_DJ_FIELD(RecordDjSprite, motion, 0x24);
RECORD_DJ_FIELD(RecordDjSprite, step, 0x5C);
RECORD_DJ_FIELD(RecordDjSprite, press, 0x6C);
RECORD_DJ_FIELD(RecordDjSprite, release, 0x74);
RECORD_DJ_FIELD(RecordDjSprite, done, 0xB4);
RECORD_DJ_FIELD(RecordDjSprite, id, 0xBC);
RECORD_DJ_FIELD(RecordDjSprite, image, 0xC8);
RECORD_DJ_FIELD(RecordDjSprite, rotation, 0xDC);
RECORD_DJ_FIELD(RecordDjSprite, priority, 0xDE);
RECORD_DJ_CHECK(sizeof(RecordDjSprite) == 0x170);
#define RECORD_DJ_SPRITE_SIZE 0x170    /* sizeof(RecordDjSprite), as a signed int */

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */
#define RECORD_DJ_FADE_FRAMES 16

/* Layout records of the widget arrays (RecordLayout of
 * wwdiy/record_player.h): 0x40 bytes, the VRAM target at +0 (16 main
 * screen, 32 sub screen), x at +2, y at +4, the press handler at +0x18. The
 * code also reads the tables through symbols inside them (021e3468 is
 * entry 4 of gRecordDjControlLayout). */
#define gRecordDjExitLayout target_021e23a8    /* exit button */
#define gRecordDjControlLayout target_021e3368 /* controls */
#define gRecordDjControlLayout4 target_021e3468 /* &gRecordDjControlLayout[4] */
#define gRecordDjPatternLayout target_021e2d68 /* patternButtons */
#define gRecordDjTrackLayout target_021e26e8   /* trackButtons */
#define gRecordDjEffectLayout target_021e2828  /* effectControls */
#define gRecordDjPadLayout target_021e2968     /* pads */
#define gRecordDjSpeakerLayout target_021e14b4 /* speakers */
#define gRecordDjMeterLayout target_021e16f4   /* meters */
#define gRecordDjCardLayout target_021e1534    /* card */
/* NNS_SndPlayerSetVolume values of the volume indexes 0-4, and
 * NNS_SndPlayerSetTrackPan values of the pan indexes 0-4 (as in ov007). */
#define gRecordDjVolumeValues target_021e1454  /* 0, 32, 64, 96, 127 */
#define gRecordDjPanValues target_021e145c     /* -64, -32, 0, 32, 64 */
/* The sample pads' sounds: gRecordDjPadSounds[bank][pad], sound effect ids
 * 251-270 (data_ov027_021e1464). */
#define gRecordDjPadSounds target_021e1464

/* controls (layout gRecordDjControlLayout), main screen. */
enum RecordDjControl {
    RECORD_DJ_PLAY = 0,            /* play; pause while playing (RECORD_DJ_CB_PAUSE) */
    RECORD_DJ_STOP = 1,            /* RestartSelectedSoundItem */
    RECORD_DJ_DISC_CENTER = 2,     /* the disc's centre, animation 1 when touched */
    /* 3 and 4: the label on the disc, the pattern number (animation
     * pattern * 2). When the pattern changes, 3 slides out to the left and
     * 4 slides in with the new number (SlideRecordDjDiscLabel). */
    RECORD_DJ_LABEL = 3,
    RECORD_DJ_NEXT_LABEL = 4,
    RECORD_DJ_DISC = 5,            /* the turntable's disc at (32, 92); turns with the playback */
    RECORD_DJ_LOOP = 6,            /* loop the current pattern (animation 1 on, 2 off) */
    RECORD_DJ_VOLUME_KNOB = 7,     /* x RECORD_DJ_VOLUME_LEFT-RIGHT */
    RECORD_DJ_PITCH_KNOB = 8,      /* x RECORD_DJ_PITCH_LEFT-RIGHT */
    /* 9-33: the pitch lamps, one per semitone: 9-20 for -12..-1, 21 for 0,
     * 22-33 for +1..+12 (ShowRecordDjPitch). */
    RECORD_DJ_PITCH_LAMPS = 9,
    RECORD_DJ_PITCH_ZERO = 21,
    RECORD_DJ_CONTROLS = 34
};
#define RECORD_DJ_PITCH_LAMP_COUNT 25
/* The disc: a touch within RECORD_DJ_DISC_CENTER_RADIUS pixels of its
 * centre restarts the pattern, elsewhere it scratches. */
#define RECORD_DJ_DISC_X 32
#define RECORD_DJ_DISC_Y 92
#define RECORD_DJ_DISC_CENTER_RADIUS 12
/* The label slides by this many pixels in RECORD_DJ_LABEL_FRAMES frames. */
#define RECORD_DJ_LABEL_SHIFT 64
#define RECORD_DJ_LABEL_FRAMES 32

/* The faders. */
#define RECORD_DJ_VOLUME_LEFT 178      /* volume 0 */
#define RECORD_DJ_VOLUME_RIGHT 238     /* volume 0x1000 */
#define RECORD_DJ_VOLUME_WIDTH 60
#define RECORD_DJ_PITCH_LEFT 98        /* pitch -12 */
#define RECORD_DJ_PITCH_RIGHT 158      /* pitch +12 */
/* The pitch knob has a notch at 0: x 126-130. The knob crossing from one
 * side moves at a quarter of the stylus's speed while it is within
 * RECORD_DJ_PITCH_NOTCH_PULL pixels of the notch's middle. */
#define RECORD_DJ_PITCH_NOTCH_LOW 126
#define RECORD_DJ_PITCH_NOTCH_HIGH 130
#define RECORD_DJ_PITCH_NOTCH_MIDDLE 128
#define RECORD_DJ_PITCH_NOTCH_PULL 12
#define RECORD_DJ_PITCH_MAX 12         /* semitones; +12 doubles the tempo */
#define RECORD_DJ_EFFECT_TOP 142       /* effectLevel 0x1000 */
#define RECORD_DJ_EFFECT_BOTTOM 178    /* effectLevel 0 */
#define RECORD_DJ_EFFECT_HEIGHT 36
/* A knob plays RECORD_DJ_SOUND_KNOB_TICK when its value crosses a multiple
 * of RECORD_DJ_KNOB_TICK (RECORD_DJ_KNOB_TICKS marks over 0-0x1000). */
#define RECORD_DJ_KNOB_TICK 0xAA
#define RECORD_DJ_KNOB_TICKS 24

/* patternButtons (layout gRecordDjPatternLayout): one per pattern of the
 * song, two rows of 12; the ones past the song's pattern_count are
 * disabled by the setup. The current one shows animation 1. */
#define RECORD_DJ_PATTERN_BUTTONS MUSIC_PATTERNS
/* trackButtons (layout gRecordDjTrackLayout): mute toggles of the four
 * melodic tracks and the rhythm track (RecordDj.trackOn). */

/* effectControls (layout gRecordDjEffectLayout). */
enum RecordDjEffectControl {
    RECORD_DJ_EFFECT_KNOB = 0,     /* vertical, y RECORD_DJ_EFFECT_TOP-BOTTOM */
    RECORD_DJ_EFFECT_BUTTON = 1,   /* 1-4: effect id - 1 (enum RecordDjEffect) */
    RECORD_DJ_EFFECT_CONTROLS = 5
};
/* RecordDj.effect: the sound output effect chosen with the effect buttons,
 * started on data_020ca010 (probably the sound manager) with
 * SetStreamEffect(manager, kind). SetStreamEffect picks one of six
 * sample generators: kind 0 mixes in a delayed copy (StreamEffectEcho),
 * kind 4 mixes in /Sound/NoiseData1_32k.bin, kind 5
 * /Sound/NoiseData2_Grange_32k.bin. */
enum RecordDjEffect {
    RECORD_DJ_EFFECT_OFF = 0,      /* StopStreamEffect */
    RECORD_DJ_EFFECT_DELAY = 1,    /* kind 0 */
    RECORD_DJ_EFFECT_NOISE_2 = 2,  /* kind 5 */
    RECORD_DJ_EFFECT_NOISE_1 = 3   /* kind 4 */
};
#define RECORD_DJ_EFFECTS 4
/* SetStreamEffect kinds of the effects. */
#define RECORD_DJ_SOUND_KIND_DELAY 0
#define RECORD_DJ_SOUND_KIND_NOISE_1 4
#define RECORD_DJ_SOUND_KIND_NOISE_2 5
/* Byte 0xEC of data_0219f010: the effect level, 0-127 (effectLevel * 127
 * >> 12). Byte 208 (0xD0): the notes play only while it is set (probably
 * the sound output switch, as in ov007). */
#define RECORD_DJ_SYSTEM_EFFECT_LEVEL 0xEC
#define RECORD_DJ_SYSTEM_SOUND_ON 208

/* pads (layout gRecordDjPadLayout). */
enum RecordDjPad {
    /* 0-3: the sample pads, in a diamond: 0 top (up or X), 1 left (left or
     * Y), 2 right (right or A), 3 bottom (down or B). A pad plays
     * gRecordDjPadSounds[padBank][pad]. */
    RECORD_DJ_PAD_TOP = 0,
    RECORD_DJ_PAD_LEFT = 1,
    RECORD_DJ_PAD_RIGHT = 2,
    RECORD_DJ_PAD_BOTTOM = 3,
    /* 4-7: the faces of pads 0-3: animation padBank * 8, + 1 when played. */
    RECORD_DJ_PAD_FACE = 4,
    RECORD_DJ_BANK_UP = 8,         /* next bank; the labels move down */
    RECORD_DJ_BANK_DOWN = 9,       /* previous bank */
    RECORD_DJ_BANK_LABEL = 10,     /* 10-14: one label per bank, in a column */
    RECORD_DJ_BANK_MARKER = 15,    /* hidden while the labels move */
    RECORD_DJ_PADS = 16
};
#define RECORD_DJ_PAD_COUNT 4
#define RECORD_DJ_BANKS 5
#define RECORD_DJ_BANK_ANIMATIONS 8    /* a face's animation is bank * 8 (+ 1 when played) */
#define RECORD_DJ_BANK_STEP 24         /* pixels between two bank labels */
#define RECORD_DJ_BANK_FRAMES 6        /* frames of a label move */
/* y of the bank marker: RECORD_DJ_MARKER_Y0 for bank 0, else
 * RECORD_DJ_MARKER_Y - RECORD_DJ_MARKER_STEP * bank. */
#define RECORD_DJ_MARKER_Y0 142
#define RECORD_DJ_MARKER_Y 187
#define RECORD_DJ_MARKER_STEP 9

/* card (layout gRecordDjCardLayout), sub screen; drawn by the setup. */
enum RecordDjCard {
    RECORD_DJ_CARD_TITLE = 0,      /* DrawSpriteText of RecordFile.title */
    RECORD_DJ_CARD_TEXT48 = 1,     /* RecordFile.text48 */
    RECORD_DJ_CARD_A5 = 2,         /* animation RecordFile.unknownA5 */
    RECORD_DJ_CARD_TEXT35 = 3,     /* RecordFile.text35, hidden when unknownA5 is set */
    RECORD_DJ_CARD_TEMPO = 4,      /* animation 24 + tempo */
    RECORD_DJ_CARD_OPTION = 5,     /* animation 43 and shown when the song's option is set,
                                    * 44 and hidden otherwise */
    /* 6: shown while a transfer runs, animation RECORD_DJ_TRANSFER_ANIMATION
     * minus Transfer_GetLinkLevel (as ComicPlayer.transferCount). */
    RECORD_DJ_CARD_TRANSFER = 6,
    RECORD_DJ_CARDS = 7
};
#define RECORD_DJ_TRANSFER_ANIMATION 0x126
#define RECORD_DJ_LEVEL_BARS 4         /* bars per track in the level meters */

/* Sound effects (PlaySoundEffect on RecordDj.sound). */
#define RECORD_DJ_SOUND_ON 52          /* a toggle turned on */
#define RECORD_DJ_SOUND_OFF 53         /* a toggle turned off */
#define RECORD_DJ_SOUND_BANK_UP 54
#define RECORD_DJ_SOUND_BANK_DOWN 55
#define RECORD_DJ_SOUND_KNOB_GRAB 56
#define RECORD_DJ_SOUND_KNOB_RELEASE 57
#define RECORD_DJ_SOUND_KNOB_TICK 58

/* Key bits of gKeyInput's pressed keys (+4, read while byte 0x78 is set):
 * each pad has a direction and a button. */
#define RECORD_DJ_KEY_A 0x001
#define RECORD_DJ_KEY_B 0x002
#define RECORD_DJ_KEY_RIGHT 0x010
#define RECORD_DJ_KEY_LEFT 0x020
#define RECORD_DJ_KEY_UP 0x040
#define RECORD_DJ_KEY_DOWN 0x080
#define RECORD_DJ_KEY_X 0x400
#define RECORD_DJ_KEY_Y 0x800

/* Sequence players: the melodic tracks play on 11-14, the rhythm track on
 * 15; the rhythm uses sequence archive 6, sequence drum + 14 * kit. */
#define RECORD_DJ_FIRST_TRACK_PLAYER 11
#define RECORD_DJ_RHYTHM_PLAYER 15
#define RECORD_DJ_RHYTHM_ARCHIVE 6
/* The sound group the scene loads into the sound heap (StartRecordDj). */
#define RECORD_DJ_SOUND_GROUP 37

/* ---- The scene -------------------------------------------------------- */
typedef struct RecordDj {
    SceneBase base;
    /* 0x24C8 RPlay.NCER and RPlay.NANR (LoadCellBankFile,
     * LoadAnimationBankFile); DestroySceneBuffers frees the files. */
    SceneSpriteSet spriteFiles;
    SceneList exitList;            /* 0x24D8 */
    RecordDjSprite exitButton;     /* 0x25B0 shows the fade, which leaves */
    SceneList controlList;         /* 0x2720 */
    RecordDjSprite controls[RECORD_DJ_CONTROLS]; /* 0x27F8 enum RecordDjControl */
    SceneList patternList;         /* 0x58D8 */
    RecordDjSprite patternButtons[RECORD_DJ_PATTERN_BUTTONS]; /* 0x59B0 */
    SceneList trackList;           /* 0x7C30 */
    RecordDjSprite trackButtons[MUSIC_TRACKS]; /* 0x7D08 */
    SceneList effectList;          /* 0x8438 */
    RecordDjSprite effectControls[RECORD_DJ_EFFECT_CONTROLS]; /* 0x8510 enum RecordDjEffectControl */
    SceneList padList;             /* 0x8C40 */
    RecordDjSprite pads[RECORD_DJ_PADS]; /* 0x8D18 enum RecordDjPad */
    SceneList speakerList;         /* 0xA418 */
    /* 0xA4F0 sub screen; lit when a note plays: [0] for pan 0-2 (left),
     * [1] for 2-4. */
    RecordDjSprite speakers[2];
    SceneList meterList;           /* 0xA7D0 */
    /* 0xA8A8 sub screen; level meters, [track][bar]: bar b shows while
     * levels[track] >> 12 >= b. */
    RecordDjSprite meters[MUSIC_TRACKS][RECORD_DJ_LEVEL_BARS];
    SceneList cardList;            /* 0xC568 */
    RecordDjSprite card[RECORD_DJ_CARDS]; /* 0xC640 enum RecordDjCard */
    /* 0xD050 the screen fade: in when the screen opens, out from the exit
     * button; then `done` runs ExitRecordDj. */
    SceneFade fade;
    /* 0xD12C sound handles of the four melodic tracks (sequence players
     * 11-14) and of the rhythm track (player 15). */
    unsigned char voices[MUSIC_MELODIC_TRACKS][8];
    unsigned char drumVoice[8];    /* 0xD14C */
    unsigned char sound[8];        /* 0xD154 the screen's sound effects and the pads */
    unsigned char playing;         /* 0xD15C */
    unsigned char padD15D[3];
    /* 0xD160 the pattern playing (-1 for a song without patterns) and the
     * one played after it (0 after the last). */
    int pattern;
    int nextPattern;               /* 0xD164 */
    /* 0xD168 the loop button: nextPattern is kept equal to pattern. */
    unsigned char loopPattern;
    unsigned char trackOn[MUSIC_TRACKS]; /* 0xD169 per track, cleared by its mute button */
    unsigned char padD16E[2];
    /* 0xD170 per track, the level the meters show (20.12, at most 4): the
     * volume index of a note when it plays, then falling 0x400 a frame. */
    int levels[MUSIC_TRACKS];
    int touchX;                    /* 0xD184 where the current knob drag started */
    int touchY;                    /* 0xD188 */
    int volumeKnobX;               /* 0xD18C the knobs' positions when the drag started */
    int pitchKnobX;                /* 0xD190 */
    int effectKnobY;               /* 0xD194 */
    unsigned char padD198[4];
    unsigned char scratching;      /* 0xD19C the disc is held off its centre */
    unsigned char padD19D;
    /* 0xD19E the stylus's angle around the disc's centre at the last
     * frame (FX_Atan2Idx, 0x10000 a turn). */
    unsigned short touchAngle;
    /* 0xD1A0 the playback time the disc was turned by in the last frame
     * (ConvertDiscAngleToTime); a third of it is added each frame. */
    int scratchTime;
    MusicTiming timing;            /* 0xD1A4 option, BPM, step, position of the record */
    int volume;                    /* 0xD1C0 0-0x1000, the volume knob */
    int effectLevel;               /* 0xD1C4 0-0x1000, the effect knob */
    int unknownD1C8;               /* 0xD1C8 0x1000 at construction */
    /* 0xD1CC the speed of the playback, 0x1000 (set every frame). */
    int speed;
    int pitch;                     /* 0xD1D0 semitones, -12..12, the pitch knob */
    int padBank;                   /* 0xD1D4 0-4 */
    int effect;                    /* 0xD1D8 enum RecordDjEffect */
    /* 0xD1DC the virtual base (ConstructTask, third vtable): a
     * subclass would put it elsewhere, so the code finds it through
     * vtable[-3]; its +0x1C is the frame time. */
} RecordDj;
RECORD_DJ_FIELD(RecordDj, spriteFiles, 0x24C8);
RECORD_DJ_FIELD(RecordDj, exitList, 0x24D8);
RECORD_DJ_FIELD(RecordDj, exitButton, 0x25B0);
RECORD_DJ_FIELD(RecordDj, controlList, 0x2720);
RECORD_DJ_FIELD(RecordDj, controls, 0x27F8);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_PLAY].press, 0x2864);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_DISC_CENTER], 0x2AD8);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_LABEL], 0x2C48);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_NEXT_LABEL], 0x2DB8);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_NEXT_LABEL].done, 0x2E6C);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_DISC].image, 0x2FF0);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_DISC].rotation, 0x3004);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_LOOP], 0x3098);
RECORD_DJ_FIELD(RecordDj, controls[RECORD_DJ_PITCH_ZERO], 0x4628);
RECORD_DJ_FIELD(RecordDj, patternList, 0x58D8);
RECORD_DJ_FIELD(RecordDj, patternButtons, 0x59B0);
RECORD_DJ_FIELD(RecordDj, trackList, 0x7C30);
RECORD_DJ_FIELD(RecordDj, trackButtons, 0x7D08);
RECORD_DJ_FIELD(RecordDj, effectList, 0x8438);
RECORD_DJ_FIELD(RecordDj, effectControls, 0x8510);
RECORD_DJ_FIELD(RecordDj, effectControls[RECORD_DJ_EFFECT_KNOB].y, 0x8526);
RECORD_DJ_FIELD(RecordDj, padList, 0x8C40);
RECORD_DJ_FIELD(RecordDj, pads, 0x8D18);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_PAD_LEFT], 0x8E88);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_PAD_RIGHT], 0x8FF8);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_PAD_BOTTOM], 0x9168);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_PAD_FACE], 0x92D8);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_BANK_UP].flags, 0x98B8);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_BANK_DOWN].flags, 0x9A28);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_BANK_LABEL].done, 0x9C2C);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_BANK_MARKER], 0xA2A8);
RECORD_DJ_FIELD(RecordDj, pads[RECORD_DJ_BANK_MARKER].y, 0xA2BE);
RECORD_DJ_FIELD(RecordDj, speakerList, 0xA418);
RECORD_DJ_FIELD(RecordDj, speakers, 0xA4F0);
RECORD_DJ_FIELD(RecordDj, speakers[1], 0xA660);
RECORD_DJ_FIELD(RecordDj, meterList, 0xA7D0);
RECORD_DJ_FIELD(RecordDj, meters, 0xA8A8);
RECORD_DJ_FIELD(RecordDj, cardList, 0xC568);
RECORD_DJ_FIELD(RecordDj, card, 0xC640);
RECORD_DJ_FIELD(RecordDj, card[RECORD_DJ_CARD_TRANSFER].image, 0xCFA8);
RECORD_DJ_FIELD(RecordDj, fade, 0xD050);
RECORD_DJ_FIELD(RecordDj, fade.motion, 0xD074);
RECORD_DJ_FIELD(RecordDj, fade.done, 0xD104);
RECORD_DJ_FIELD(RecordDj, fade.sound, 0xD110);
RECORD_DJ_FIELD(RecordDj, voices, 0xD12C);
RECORD_DJ_FIELD(RecordDj, drumVoice, 0xD14C);
RECORD_DJ_FIELD(RecordDj, sound, 0xD154);
RECORD_DJ_FIELD(RecordDj, playing, 0xD15C);
RECORD_DJ_FIELD(RecordDj, pattern, 0xD160);
RECORD_DJ_FIELD(RecordDj, nextPattern, 0xD164);
RECORD_DJ_FIELD(RecordDj, loopPattern, 0xD168);
RECORD_DJ_FIELD(RecordDj, trackOn, 0xD169);
RECORD_DJ_FIELD(RecordDj, trackOn[MUSIC_RHYTHM_TRACK], 0xD16D);
RECORD_DJ_FIELD(RecordDj, levels, 0xD170);
RECORD_DJ_FIELD(RecordDj, levels[MUSIC_RHYTHM_TRACK], 0xD180);
RECORD_DJ_FIELD(RecordDj, touchX, 0xD184);
RECORD_DJ_FIELD(RecordDj, touchY, 0xD188);
RECORD_DJ_FIELD(RecordDj, volumeKnobX, 0xD18C);
RECORD_DJ_FIELD(RecordDj, pitchKnobX, 0xD190);
RECORD_DJ_FIELD(RecordDj, effectKnobY, 0xD194);
RECORD_DJ_FIELD(RecordDj, scratching, 0xD19C);
RECORD_DJ_FIELD(RecordDj, touchAngle, 0xD19E);
RECORD_DJ_FIELD(RecordDj, scratchTime, 0xD1A0);
RECORD_DJ_FIELD(RecordDj, timing, 0xD1A4);
RECORD_DJ_FIELD(RecordDj, timing.bpm, 0xD1AC);
RECORD_DJ_FIELD(RecordDj, timing.step, 0xD1B0);
RECORD_DJ_FIELD(RecordDj, timing.position, 0xD1B8);
RECORD_DJ_FIELD(RecordDj, timing.stepReached, 0xD1BC);
RECORD_DJ_FIELD(RecordDj, volume, 0xD1C0);
RECORD_DJ_FIELD(RecordDj, effectLevel, 0xD1C4);
RECORD_DJ_FIELD(RecordDj, unknownD1C8, 0xD1C8);
RECORD_DJ_FIELD(RecordDj, speed, 0xD1CC);
RECORD_DJ_FIELD(RecordDj, pitch, 0xD1D0);
RECORD_DJ_FIELD(RecordDj, padBank, 0xD1D4);
RECORD_DJ_FIELD(RecordDj, effect, 0xD1D8);
RECORD_DJ_CHECK(sizeof(RecordDj) == 0xD1DC);
#define RECORD_DJ_VIRTUAL_BASE 0xD1DC
/* Offsets for code that addresses the scene as bytes (where member access
 * compiles differently; each source says so). */
#define RECORD_DJ_LEVELS_OFFSET 0xD170
#define RECORD_DJ_VOICES_OFFSET 0xD12C
#define RECORD_DJ_TIMING_STEP_OFFSET 0xD1B0
RECORD_DJ_FIELD(RecordDj, timing.step, RECORD_DJ_TIMING_STEP_OFFSET);
RECORD_DJ_FIELD(RecordDj, voices, RECORD_DJ_VOICES_OFFSET);
RECORD_DJ_FIELD(RecordDj, levels, RECORD_DJ_LEVELS_OFFSET);
/* The field +0x1C of the virtual base, found through the offset in
 * vtable[-3]: the time of one frame (20.12), as in ov007 and ov020. */
#define RECORD_DJ_FRAME_TIME_OFFSET 0x1C
#define RECORD_DJ_FRAME_TIME(scene) \
    (*(int *)((unsigned char *)(scene) + ((int **)(scene))[0][-3] + RECORD_DJ_FRAME_TIME_OFFSET))

#endif
