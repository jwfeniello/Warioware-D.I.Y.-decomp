/* The two scene objects of the music editor (ov018): the note editor, which
 * edits one pattern, and the arrangement scene, which edits the whole song,
 * with the instrument picker both embed and the note editor's song
 * generator. Field notes: docs/music_editor.md. Song data: wwdiy/music.h.
 *
 * The member objects of both scenes (widget lists, widget arrays, images,
 * sound handles, panels) come from their destructors and constructors;
 * names with an offset in them (widgets314C) are members whose use is not
 * known yet. Inside those objects only fields that matched code uses are
 * named; the gaps are padding named after their start offset.
 * MUSIC_EDITOR_FIELD checks each named field's offset when a source
 * includes this header, so a wrong pad size fails to compile instead of
 * shifting every field after it.
 *
 * To add a field: split the pad that covers its offset and add a check. */
#ifndef WWDIY_MUSIC_EDITOR_H
#define WWDIY_MUSIC_EDITOR_H
#include "wwdiy/music.h"

#define MUSIC_EDITOR_CAT2(a, b) a##b
#define MUSIC_EDITOR_CAT(a, b) MUSIC_EDITOR_CAT2(a, b)
#define MUSIC_EDITOR_FIELD(type, field, offset)     typedef char MUSIC_EDITOR_CAT(music_editor_offset_check_, __LINE__)[         ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]

/* A member-function callback as stored in widgets: 8 bytes, copied whole
 * from tables such as the empty callback at 020bfc00. word[0] is the
 * function address, word[1] the encoded `this` adjustment (the layout of
 * MemberCallbackRecord in generated/member_callback.h). The
 * note editor's handlers are copied from the table at 02207820 (the
 * arrangement scene's from 0220a244) with 112 (0x70) subtracted from
 * word[1]; the C++ sources get the same value with static_cast from a
 * NoteEditor member pointer to one of its base class at 0x38 (vtable38),
 * so the tables probably hold scene member functions. */
typedef struct MusicCallback {
    unsigned int word[2];
} MusicCallback;

/* The motion object inside each widget (MusicWidget.motion, 0x1C bytes
 * from widget +0x24), for code that takes its address and writes through
 * it. Its x/y are the widget's motionX/motionY. */
typedef struct MusicMotion {
    int time;                          /* +0x00 tested for <= 0 by the panel handlers */
    unsigned char pad4[0x14 - 4];
    short x;                           /* +0x14 */
    short y;                           /* +0x16 */
    unsigned char pad18[0x1C - 0x18];
} MusicMotion;

/* Layout records of the widgets: AttachSpriteWidgetToVector attaches each
 * widget of an array to one 64-byte record of a table, and the widget
 * keeps a pointer to it (MusicWidget.layout). The table at 0220b5dc holds
 * the records of ArrangementScene.widgets. The code reads it through three
 * symbols, 0220b5dc (whole records), 0220b5de (x) and 0220b5e0 (y), and
 * sources keep the symbol the retail code uses, so the x and y tables are
 * declared as halfword arrays indexed by widget * ARRANGE_LAYOUT_SHORTS.
 * The bars (widgets 25-48) are 20 px apart in x from 18, at y 67 (first
 * row of 12) and 115. */
typedef struct ArrangementLayout {
    short field0;                      /* 0x0 16 */
    short x;                           /* 0x2 */
    short y;                           /* 0x4 */
    short field6;
    short animation;                   /* 0x8 */
    unsigned char padA[0x40 - 0xA];
} ArrangementLayout;
typedef char arrangement_layout_size_check[sizeof(ArrangementLayout) == 0x40 ? 1 : -1];
#define ARRANGE_LAYOUT_SHORTS 32       /* halfwords per layout record */

/* The 0x170-byte control used for buttons, sprites and keys on both screens.
 * Both scene destructors free arrays of them with DestructSprite. */
typedef struct MusicWidget {
    void *vtable;
    /* 0x04 Its layout record: SetUpSongGeneratorControls reads the
     * animation number from it. */
    const ArrangementLayout *layout;
    unsigned char pad8[0xC - 0x8];
    int time;                          /* 0x0C 20.12 fixed point; AnimateTilemapRevealStep uses its integer part */
    short touchLeft;                   /* 0x10 the touch handlers subtract it from the touch x */
    short touchTop;                    /* 0x12 GetTouchYInMusicWidget returns touch y minus this */
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[0x1E - 0x18];
    unsigned char touchId;             /* 0x1E passed to GetTouchHistoryEntry */
    unsigned char pad1F;
    unsigned char flags;               /* 0x20 bit 7 toggled next to the visibility calls, probably hidden */
    unsigned char state : 4;           /* 0x21 */
    unsigned char busy : 1;            /*      bit 4: ToggleSoundSubPanel does nothing while set */
    unsigned char state5 : 1;
    unsigned char held : 1;            /*      bit 6: touch handlers act only while set */
    unsigned char state7 : 1;
    unsigned char pad22[2];
    /* 0x24 Motion object, up to 0x40: PushMotionKeyframe* animate it and
     * ClearMotion resets it. Its first word is a counter that the
     * panel handlers test for <= 0 (MusicMotion.time). */
    unsigned char motion[8];
    unsigned char motionFlags;         /* 0x2C bit 0 */
    unsigned char pad2D[0x38 - 0x2D];
    short motionX;                     /* 0x38 the motion's x, y (its own +0x14, +0x16) */
    short motionY;
    unsigned char pad3C[0x40 - 0x3C];
    unsigned char drawFlags;           /* 0x40 bit 0 set by SetAllNoteControlsDirtyFlag, cleared by RedrawScoreGridAndHideNotes: probably drawn */
    unsigned char pad41[0x5C - 0x41];
    MusicCallback callback5C;          /* 0x5C */
    MusicCallback callback64;          /* 0x64 set by SetUpSongGeneratorControls */
    MusicCallback callback6C;          /* 0x6C set by the playback buttons of the note editor */
    MusicCallback callback74;          /* 0x74 */
    MusicCallback callback7C;          /* 0x7C set by SetUpSongGeneratorControls */
    MusicCallback callback84;          /* 0x84 set by SetUpSongGeneratorControls */
    unsigned char pad8C[0xA4 - 0x8C];
    MusicCallback callbackA4;          /* 0xA4 */
    unsigned char padAC[0xB4 - 0xAC];
    MusicCallback callback;            /* 0xB4 */
    unsigned char value;               /* 0xBC chosen option of a selector widget (song generator) */
    unsigned char padBD[0xC8 - 0xBD];
    /* 0xC8 Sprite image object, up to 0x164; split around the one word of
     * it that code uses. */
    unsigned char image[0xDE - 0xC8];
    /* 0xDE Probably a draw priority (0-3): the arrangement drags set 3 on
     * the other slot bars, 0 on the dragged one, 1-2 on buttons, playhead
     * and markers, and a drop sets 0 again. */
    unsigned char priority;
    unsigned char imageDF[0xF4 - 0xDF];
    int imageF4;                       /* 0xF4 0 when shown, 1 after HidePanelIfFlagSet */
    int imageF8;
    int imageFC;                       /* 0xFC StopSongPlayback stores 0x1000 (1.0 in 20.12 fixed point) */
    unsigned char image100[0x140 - 0x100];
    /* 0x140 The image's animation index: SelectTrackInstrument swaps it
     * between two widgets with SetSpriteAnimationIndex. */
    short animation;
    unsigned char image142[0x164 - 0x142];
    unsigned short tile : 12;          /* 0x164 */
    unsigned short palette : 4;        /*       colour set */
    unsigned char pad166[0x16C - 0x166];
    short target;                      /* 0x16C VRAM target flags (GRAPHICS_* of wwdiy/canvas.h) */
    /* 0x16E Added to animation numbers (SelectTrackInstrument,
     * ShowInstrumentGroup), probably a per-widget colour variant. */
    short animationOffset;
} MusicWidget;
MUSIC_EDITOR_FIELD(MusicWidget, layout, 0x04);
MUSIC_EDITOR_FIELD(MusicWidget, time, 0x0C);
MUSIC_EDITOR_FIELD(MusicWidget, touchLeft, 0x10);
MUSIC_EDITOR_FIELD(MusicWidget, touchTop, 0x12);
MUSIC_EDITOR_FIELD(MusicWidget, x, 0x14);
MUSIC_EDITOR_FIELD(MusicWidget, touchId, 0x1E);
MUSIC_EDITOR_FIELD(MusicWidget, flags, 0x20);
MUSIC_EDITOR_FIELD(MusicWidget, motion, 0x24);
MUSIC_EDITOR_FIELD(MusicWidget, motionFlags, 0x2C);
MUSIC_EDITOR_FIELD(MusicWidget, motionX, 0x38);
MUSIC_EDITOR_FIELD(MusicWidget, drawFlags, 0x40);
MUSIC_EDITOR_FIELD(MusicWidget, callback5C, 0x5C);
MUSIC_EDITOR_FIELD(MusicWidget, callback6C, 0x6C);
MUSIC_EDITOR_FIELD(MusicWidget, callback74, 0x74);
MUSIC_EDITOR_FIELD(MusicWidget, callback84, 0x84);
MUSIC_EDITOR_FIELD(MusicWidget, callbackA4, 0xA4);
MUSIC_EDITOR_FIELD(MusicWidget, callback, 0xB4);
MUSIC_EDITOR_FIELD(MusicWidget, value, 0xBC);
MUSIC_EDITOR_FIELD(MusicWidget, image, 0xC8);
MUSIC_EDITOR_FIELD(MusicWidget, priority, 0xDE);
MUSIC_EDITOR_FIELD(MusicWidget, imageF4, 0xF4);
MUSIC_EDITOR_FIELD(MusicWidget, imageFC, 0xFC);
MUSIC_EDITOR_FIELD(MusicWidget, animation, 0x140);
MUSIC_EDITOR_FIELD(MusicWidget, target, 0x16C);
MUSIC_EDITOR_FIELD(MusicWidget, animationOffset, 0x16E);
typedef char music_widget_size_check[sizeof(MusicWidget) == 0x170 ? 1 : -1];

/* A 0x18C-byte widget that flies by itself (ConstructSpriteEx2,
 * DestructSpriteEx2): AdvanceWidgetMotion adds the accelerations to the
 * speeds every frame and moves it the way its angle points. Used for the
 * particles UpdateNoteEditorFrame starts as a microphone recording begins;
 * HideOffscreenParticles hides those that rose above the screen. All words
 * are 20.12 fixed point; an angle of 0x10000 is a full turn, 0 is up. */
typedef struct MusicParticle {
    MusicWidget widget;
    int x;                             /* 0x170 */
    int y;                             /* 0x174 */
    int speed;                         /* 0x178 */
    int acceleration;                  /* 0x17C */
    int angle;                         /* 0x180 */
    int angularSpeed;                  /* 0x184 */
    int angularAcceleration;           /* 0x188 */
} MusicParticle;
MUSIC_EDITOR_FIELD(MusicParticle, y, 0x174);
MUSIC_EDITOR_FIELD(MusicParticle, angularAcceleration, 0x188);
typedef char music_particle_size_check[sizeof(MusicParticle) == 0x18C ? 1 : -1];

/* The 0xD8-byte list object in front of each widget array (freed with
 * DestructDisplayContainer). Its x moves the whole array: the score
 * scroll is the x of the note sprite list. */
typedef struct MusicWidgetList {
    unsigned char head[0xC];
    int time;                          /* 0x0C as in MusicWidget */
    unsigned char pad10[4];
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;               /* 0x20 as in MusicWidget: bit 7 probably hidden */
    unsigned char pad21[0x58 - 0x21];
    void *owner;                       /* 0x58 receiver of its callbacks (SetUpSongGeneratorControls) */
    MusicCallback callback5C;          /* 0x5C as in MusicWidget */
    unsigned char pad64[0xB4 - 0x64];
    MusicCallback callback;            /* 0xB4 */
    unsigned char padBC[0xD8 - 0xBC];
} MusicWidgetList;
typedef char music_widget_list_size_check[sizeof(MusicWidgetList) == 0xD8 ? 1 : -1];
MUSIC_EDITOR_FIELD(MusicWidgetList, time, 0x0C);
MUSIC_EDITOR_FIELD(MusicWidgetList, flags, 0x20);
MUSIC_EDITOR_FIELD(MusicWidgetList, owner, 0x58);

/* The 0xC0-byte plain controls of both scenes: a touch area without an image
 * (ConstructDisplayObjectB) or the screen fade (ConstructDisplayFade). The
 * destructors free their motion at +0x24. The arrangement scene keeps its one
 * as a byte array (listControl); code that reaches the callback casts it to
 * this type. */
typedef struct MusicListControl {
    unsigned char head[0x14];
    short x;                           /* 0x14 centre of the touch area */
    short y;                           /* 0x16 */
    unsigned char pad18[0x1A - 0x18];
    short touchWidth;                  /* 0x1A half its size, as MenuSprite.touchWidth */
    short touchHeight;                 /* 0x1C */
    unsigned char pad1E[0x20 - 0x1E];
    unsigned char flags;               /* 0x20 bit 7 set and cleared by SetSoundEditorPanelFlags_021e6f48 */
    /* 0x21 Bit 0 is set for the fade, bit 3 for the two touch areas; `held`
     * is MusicWidget.held. */
    unsigned char state0 : 1;
    unsigned char state1 : 2;
    unsigned char state3 : 1;
    unsigned char state4 : 2;
    unsigned char held : 1;
    unsigned char state7 : 1;
    unsigned char pad22[0x24 - 0x22];
    unsigned char motion[0x58 - 0x24]; /* 0x24 (DestructMotion) */
    void *owner;                       /* 0x58 receiver of its callbacks */
    MusicCallback callback5C;          /* 0x5C to 0x94 as in MusicWidget and MenuSprite */
    MusicCallback callback64;
    MusicCallback callback6C;          /* 0x6C pressed */
    MusicCallback callback74;          /* 0x74 let go */
    MusicCallback callback7C;          /* 0x7C the touch left it */
    MusicCallback callback84;
    MusicCallback callback8C;          /* 0x8C, 0x94 probably while it is held */
    MusicCallback callback94;
    unsigned char pad9C[0xB4 - 0x9C];
    /* 0xB4 Set from the note editor's callback table before
     * StartDisplayFade shows the control. */
    MusicCallback callback;
    unsigned char padBC[0xC0 - 0xBC];
} MusicListControl;
MUSIC_EDITOR_FIELD(MusicListControl, touchWidth, 0x1A);
MUSIC_EDITOR_FIELD(MusicListControl, flags, 0x20);
MUSIC_EDITOR_FIELD(MusicListControl, owner, 0x58);
MUSIC_EDITOR_FIELD(MusicListControl, callback94, 0x94);
MUSIC_EDITOR_FIELD(MusicListControl, callback, 0xB4);
typedef char music_list_control_size_check[sizeof(MusicListControl) == 0xC0 ? 1 : -1];

/* A 0x174-byte button (DestructDisplayButton) and the 0xE8-byte group in
 * front of an array of them (DestructDisplayContainerBase). The group keeps
 * the index of the chosen button: the note editor's tool is the `selected`
 * of the group in front of its four tool buttons. */
typedef struct MusicButton {
    MusicWidget widget;                /* probably a widget subclass: flags at +0x2C as in widgets */
    unsigned char pad170[4];
} MusicButton;
typedef struct MusicButtonGroup {
    unsigned char head[0x20];
    unsigned char flags;               /* 0x20 as in MusicWidget: bit 7 probably hidden */
    unsigned char pad21[0x2C - 0x21];
    unsigned char motionFlags;         /* 0x2C as in MusicWidget */
    unsigned char pad2D[0xD6 - 0x2D];
    short selected;                    /* 0xD6 */
    unsigned char pad[0xE8 - 0xD8];
} MusicButtonGroup;
MUSIC_EDITOR_FIELD(MusicButtonGroup, flags, 0x20);
MUSIC_EDITOR_FIELD(MusicButtonGroup, motionFlags, 0x2C);
MUSIC_EDITOR_FIELD(MusicButtonGroup, selected, 0xD6);

/* A 0x14-byte image holder (DestructTilemap). LoadScoreBackgroundForTrack
 * copies `size` bytes from `data` into VRAM. */
typedef struct MusicImage {
    unsigned char head[4];
    void *data;                        /* 0x04 */
    unsigned short size;               /* 0x08 */
    unsigned char pad[0x14 - 0xA];
} MusicImage;
MUSIC_EDITOR_FIELD(MusicImage, size, 0x08);

/* An 8-byte sound handle (DestructSoundPlayer). */
typedef struct MusicSound {
    unsigned char bytes[8];
} MusicSound;

/* Song generator data (functions 021f9a60-021fb000). The tables come from
 * ComposeGeneratedSong, one set per style; see docs/music_editor.md. */

/* A chord (7 bytes): the per-style tables at 02200bf0 hold 7 of them, and
 * the generator keeps the chosen sequence in SongGeneratorPanel.chords. */
typedef struct GeneratorChord {
    /* One bit per chord of a style's table (1, 2, 4, ... 64); the
     * allowed / preferred / excluded masks of ChooseWeightedChord and
     * GenerateChordSequence select chords by it. */
    unsigned char bit;
    unsigned char kind;                  /* 0x1 not read by matched code */
    /* 0x2 Note slots of the chord, -1 for none; [0] is the root
     * (FillChordRootRhythmTrack plays it on the bass track). [0] of a
     * style's first chord is the key's root (GetScaleNotePitch). */
    signed char notes[5];
} GeneratorChord;
typedef char generator_chord_size_check[sizeof(GeneratorChord) == 7 ? 1 : -1];

/* A rhythm (4 bytes) of the melody and bass tables; a 0 count ends a
 * table (ChooseGeneratorRhythm). */
typedef struct GeneratorRhythm {
    unsigned char count;                 /* notes played */
    /* 0x1 Levels it fits: bit 0-2 for SongGeneratorPanel.phraseLevel
     * 1/2/4, bit 3 for the last chord of the song. */
    unsigned char levels;
    /* 0x2 Positions it fits (1 first chord, 2 middle, 4 last) and styles
     * (8 styles 0-1, 16 style 2, 32 style 3, 64 style 4). */
    unsigned char flags;
    /* 0x3 Steps played, one bit per step of the 8, most significant
     * first; only the first `count` set bits play. */
    unsigned char steps;
} GeneratorRhythm;

/* One drum row of a GeneratorDrumPattern. */
typedef struct GeneratorDrumVoice {
    unsigned char count;                 /* hits per 8 steps */
    signed char drum;                    /* drum id */
    unsigned char steps;                 /* as GeneratorRhythm.steps */
} GeneratorDrumVoice;
/* Drum pattern (12 bytes): one voice per drum row, repeated over the
 * pattern (FillSoundPercussionRows). */
typedef struct GeneratorDrumPattern {
    GeneratorDrumVoice rows[MUSIC_DRUM_ROWS];
} GeneratorDrumPattern;

/* A melody fragment (7 bytes) of the table at SongGeneratorPanel.phraseTable,
 * found by FindMatchingGeneratorPhrases; a 0 count ends the table. */
typedef struct GeneratorPhrase {
    unsigned char count;                 /* notes, compared with the notes left */
    unsigned char kind;                  /* 0x20 probably marks a repeated note (BuildGeneratorMelodicPhrase) */
    unsigned char flags;                 /* chords it fits (bit 3-7) and position */
    signed char degrees[4];              /* scale degrees; [0] % 7 must match the current degree */
} GeneratorPhrase;

/* A preset melody or bass line (36 bytes) of style 5. */
typedef struct GeneratorPreset {
    unsigned char instrument;            /* written to instrument[track] */
    unsigned char volume;                /* written to volume[track] */
    unsigned char flags;                 /* not read by matched code */
    unsigned char rhythm;                /* not read by matched code */
    signed char notes[MUSIC_STEPS];      /* note slots, -1 for none */
} GeneratorPreset;

/* A preset drum track (0x84 bytes) of style 5
 * (CopyPresetDrums). */
typedef struct GeneratorRhythmPreset {
    unsigned char drumKit;
    unsigned char volume;                /* written to volume[MUSIC_RHYTHM_TRACK] */
    unsigned char pad2[2];
    signed char drums[MUSIC_DRUM_ROWS][MUSIC_STEPS];
} GeneratorRhythmPreset;
typedef char generator_rhythm_preset_size_check[sizeof(GeneratorRhythmPreset) == 0x84 ? 1 : -1];

/* Generator styles (SongGeneratorPanel.style). Their names are not
 * known; style 5 copies preset melody, bass and drum tracks. */
#define GENERATOR_STYLES 6
#define GENERATOR_STYLE_PRESET 5
#define GENERATOR_LEVELS 3          /* SongGeneratorPanel.level 0-2 */
#define GENERATOR_MAX_CHORDS 8      /* chords per song: one per 8 steps, 4 per pattern */

/* The song generator panel (functions 021f7b48-021f99f8), the object at
 * NoteEditor 0x2CFB4 (the note editor passes it to
 * ComposeSongWithCurrentSettings), 0x3590 bytes (InitializeSongGenerator
 * builds it; the note editor's next member follows it). Each
 * MusicWidgetList is followed by its widgets. Its three option prompts
 * choose whether the song is random, then the level and the style. */
typedef struct SongGeneratorPanel {
    void *vtable;                        /* 0x00 set to 0220c528 by InitializeSongGenerator */
    unsigned char pad4[8 - 4];
    /* 0x08 Receiver of the panel's callbacks; __dynamic_cast to the class at
     * 020c165c before its prompt functions are used. */
    void *parent;
    unsigned char padC[0xC0 - 0xC];
    MusicSound sound;                    /* 0xC0 PlaySoundEffect player (sounds 7 and 14) */
    unsigned char padC8[0xD8 - 0xC8];
    int paramD8;                         /* 0xD8 SetSongGeneratorParams; passed to AttachSpriteWidgetToVector */
    int animationFile;                   /* 0xDC SetSongGeneratorParams; NNS_G2dGetAnimSequenceByIdx reads animations from it */
    short paramE0;                       /* 0xE0 */
    unsigned short promptE2;             /* 0xE2 passed to SetSelectionPromptLayout */
    unsigned short animBase;             /* 0xE4 last SetSongGeneratorParams argument - 318 */
    unsigned char padE6[2];
    int promptE8;                        /* 0xE8 passed to SetSelectionPromptLayout */
    unsigned char tilemap[0x100 - 0xEC]; /* 0xEC CopyTilemap source (LoadSceneResource); ConstructSceneControlBase */
    int messageBase;                     /* 0x100 message id of the first prompt; +1 to +3 for the options */
    /* 0x104 The prompt (ConstructDisplayContainerB, as the lists): the
     * lists below are attached to it, and it to the panel. Passed to
     * ConfigurePrompt*. */
    unsigned char prompt[0x124 - 0x104];
    unsigned char flags124 : 3;          /* 0x124 the prompt's flags */
    unsigned char hideOption : 1;        /*       bit 3 tested by HidePanelIfFlagSet */
    unsigned char flags124_4 : 4;
    unsigned char pad125[0x15C - 0x125];
    void *promptOwner;                   /* 0x15C the prompt's owner (+0x58): the panel */
    unsigned char pad160[0x1DC - 0x160];
    MusicWidgetList randomPrompt;
    /* 0x2B4 First option prompt: [0] random, [1] chosen; [2] the cursor,
     * whose value is the choice (UpdateSongGeneratorState steps by it). */
    MusicWidget randomOptions[5];
    MusicWidgetList levelPrompt;
    /* 0xABC Second option prompt: [0]-[2] the levels, [3] the cursor,
     * whose value is copied to level. */
    MusicWidget levelOptions[6];
    MusicWidgetList stylePrompt;
    /* 0x1434 Third option prompt: [0]-[5] the styles, [6] the cursor,
     * whose value is copied to style. */
    MusicWidget styleOptions[9];
    MusicWidgetList list2124;
    MusicWidget widgets21FC[3];          /* 0x21FC [2] shows the level or style */
    MusicWidgetList list264C;
    MusicWidget widgets2724[3];          /* 0x2724 [0] gets four table callbacks */
    MusicWidgetList summaryList;
    /* 0x2C4C Summary of the three choices: [3] random or chosen, [4] the
     * level, [5] the style (OpenSoundOptions). */
    MusicWidget summary[6];
    /* 0x34EC Called on `parent`: onStep each time the panel opens or
     * moves on to another prompt (SetPromptMessageAndShow,
     * ConfirmGeneratorOptionsAndRandomize, InvokeCallbackThenUpdate,
     * InvokeGeneratorCallbacksAndReset), callback34F4 by
     * InvokeCallbackAndRefreshChild,
     * callback34FC by InvokeGeneratorCallbacksAndReset, callback3504 by
     * ResetPosThenInvokeCallback. The constructor sets the last three to
     * the empty callback. */
    MusicCallback onStep;
    MusicCallback callback34F4;
    MusicCallback callback34FC;
    MusicCallback callback3504;
    unsigned char level;                 /* 0x350C 0-2: random, or levelOptions[3].value */
    /* 0x350D 1, 2 or 4 for level 0, 1, 2 (ComposeGeneratedSong); the
     * rhythms' `levels` mask is tested against it. */
    unsigned char phraseLevel;
    unsigned char style;                 /* 0x350E 0-5: random, or styleOptions[6].value */
    /* 0x350F 4 chords per pattern: patterns * 4 (ComposeGeneratedSong
     * returns if that is 8 or more). Read unsigned. */
    unsigned char chordCount;
    /* 0x3510 1 for styles 1 and 4, else 0: the scale tried after the
     * style's own one (GetScaleDegreeForPitch); also changes the chord
     * choice (GenerateChordSequence). Probably major / minor. */
    unsigned char altScale;
    /* 0x3511 Melody rhythm per chord (index into melodyRhythmTable). In
     * style 5, [0] is the preset melody. */
    signed char melodyRhythms[GENERATOR_MAX_CHORDS];
    /* 0x3519 Index into bassRhythmTable and drumTable; in style 5 the
     * preset bass and drum track. */
    signed char accompaniment;
    signed char lowestNote;              /* 0x351A lowest note slot generated so far (reset to 24) */
    signed char highestNote;             /* 0x351B highest (reset to 0) */
    GeneratorChord chords[GENERATOR_MAX_CHORDS]; /* 0x351C GenerateChordSequence */
    /* 0x3554 Output of BuildGeneratorMelodicPhrase (not matched): notes
     * generated, and the notes for one chord. */
    unsigned char phraseNoteCount;
    unsigned char phraseNote3555;
    signed char phraseNotes[8];          /* 0x3556 */
    unsigned char pad355E[0x3560 - 0x355E];
    /* 0x3560 Tables of the style (cleared after composing). */
    GeneratorChord *chordTable;          /* 7 chords */
    GeneratorRhythm *melodyRhythmTable;  /* 0x3564 */
    GeneratorRhythm *bassRhythmTable;    /* 0x3568 FillChordRootRhythmTrack */
    GeneratorDrumPattern *drumTable;     /* 0x356C FillSoundPercussionRows */
    unsigned char pad3570[0x3580 - 0x3570];
    GeneratorPhrase *phraseTable;        /* 0x3580 */
    /* 0x3584 Preset tables of style 5 for the level. */
    GeneratorPreset *melodyPresets;
    GeneratorPreset *bassPresets;        /* 0x3588 */
    GeneratorRhythmPreset *rhythmPresets; /* 0x358C */
} SongGeneratorPanel;
MUSIC_EDITOR_FIELD(SongGeneratorPanel, parent, 0x08);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, sound, 0xC0);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, paramD8, 0xD8);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, animBase, 0xE4);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, promptE8, 0xE8);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, messageBase, 0x100);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, promptOwner, 0x15C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, randomPrompt, 0x1DC);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, randomOptions[2].value, 0x650);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, levelPrompt, 0x9E4);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, levelOptions[3].value, 0xFC8);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, stylePrompt, 0x135C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, styleOptions[6].value, 0x1D90);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, list2124, 0x2124);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets21FC[1].imageF4, 0x2460);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets21FC[2].callback, 0x2590);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, list264C, 0x264C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets2724[0].callback84, 0x27A8);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, summaryList, 0x2B74);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, summary[5], 0x337C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, onStep, 0x34EC);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, callback3504, 0x3504);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, level, 0x350C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, style, 0x350E);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, melodyRhythms, 0x3511);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, lowestNote, 0x351A);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, chords, 0x351C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, phraseNoteCount, 0x3554);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, phraseNotes, 0x3556);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, chordTable, 0x3560);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, drumTable, 0x356C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, phraseTable, 0x3580);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, rhythmPresets, 0x358C);
typedef char song_generator_size_check[sizeof(SongGeneratorPanel) == 0x3590 ? 1 : -1];

/* The 0xD8-byte menu control at the start of the instrument picker
 * (ConstructDisplayContainer). */
typedef struct MusicMenuControl {
    void *vtable;                        /* 0x00 */
    unsigned char pad4[0x20 - 4];
    unsigned char flags;                 /* 0x20 bit 7 cleared by ResetInstrumentPickerSprites */
    unsigned char pad21[0x58 - 0x21];
    void *owner;                         /* 0x58 receiver of the picker's callbacks */
    unsigned char pad5C[0xC0 - 0x5C];
    MusicSound sound;                    /* 0xC0 PlaySoundEffect player (sounds 7 and 97) */
    unsigned char padC8[0xD8 - 0xC8];
} MusicMenuControl;
MUSIC_EDITOR_FIELD(MusicMenuControl, flags, 0x20);
MUSIC_EDITOR_FIELD(MusicMenuControl, owner, 0x58);
MUSIC_EDITOR_FIELD(MusicMenuControl, sound, 0xC0);
typedef char music_menu_control_size_check[sizeof(MusicMenuControl) == 0xD8 ? 1 : -1];

/* The picker's 0x28-byte image buffers (ConstructImageBuffer), drawn with
 * GetCanvasPixel / SetCanvasPixel. */
#define PICKER_ICON_BUFFER 0      /* one 16x16 icon, copied to a sprite's tiles */
#define PICKER_INSTRUMENT_ICONS 1 /* icon sheet, 16 per row: 48 instruments, then the 8 kits */
#define PICKER_DRUM_ICONS 2       /* drum icon sheet: column = drum, row = kit */
#define PICKER_DRUM_PREVIEWS 3    /* [3 + drum] the 14 drum icons of the current kit */
#define PICKER_ICON_SIZE 16
#define PICKER_RHYTHM_ICONS 48    /* index of kit 0 in the icon sheet */
#define PICKER_DEMO_STEPS 16      /* steps of the demo phrase; demoStep = 16 stops it */

/* The instrument, volume and pan picker panel (0x828C bytes) of both
 * scenes, built by ConstructSoundMenuControl_021de6f0 and freed by
 * DestructInstrumentPicker. Each MusicWidgetList is followed by its
 * widgets: list380 / widgets458 are the melodic page (shown while track is
 * not 4), list3DD8 / widgets3EB0 the rhythm page. Instruments are
 * group * 8 + item: 6 groups of 8. */
typedef struct MusicInstrumentPicker {
    MusicMenuControl base;
    unsigned char images[17][0x28];      /* 0xD8 see PICKER_* */
    MusicWidgetList list380;
    /* 0x458 Melodic page: [1]-[6] the group tabs (group g at [6 - g]),
     * [8] the highlighted tab, [9] the group marker, [10]-[17] the 8
     * instrument buttons of the shown group, [18]-[22] the icons animated
     * when an instrument is chosen, [35] the cursor; [36] and [37] are
     * shown for a melodic track. */
    MusicWidget widgets458[40];
    MusicWidgetList list3DD8;
    /* 0x3EB0 Rhythm page: [1]-[8] the kit buttons, [9]-[13] the icons
     * animated when a kit is chosen, [28]-[41] the 14 drum icons, [42] the
     * cursor; [43] and [44] are shown for the rhythm track. */
    MusicWidget widgets3EB0[47];
    MusicSound sounds[MUSIC_TRACKS];     /* 0x8240 sound handle per track; [0]-[3] built as an array */
    MusicSong *song;                     /* 0x8268 song whose pattern is shown */
    int pattern;                         /* 0x826C index of that pattern */
    int track;                           /* 0x8270 the note editor's copy of gMusicEditTrack; 4 rhythm */
    /* 0x8274 Instrument (or kit) chosen, group * 8 + item; the note editor
     * stores the track's instrument when the picker opens. Choosing a group
     * tab sets it to group * 8 (ShowInstrumentGroup). Read unsigned. */
    unsigned char instrument;
    /* 0x8275 Same encoding; read by AnimateSelectedSoundSlot and
     * PositionSoundTrackSelection; PressRandomInstrumentButton writes it. */
    unsigned char instrument8275;
    /* 0x8276 Demo phrase enabled: the note editor sets it while its
     * playState is not 1; the constructor sets 1. */
    unsigned char demoPlaying;
    unsigned char pad8277;
    int demoStep;                        /* 0x8278 next step of the 16-step demo phrase; 16 = stopped */
    /* 0x827C Called on base.owner when an instrument (SelectTrackInstrument)
     * or a group tab (HandleInstrumentGroupTab) is chosen; both start as
     * the empty callback. */
    MusicCallback onInstrumentSelect;
    MusicCallback onGroupSelect;         /* 0x8284 */
} MusicInstrumentPicker;
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, images, 0xD8);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, list380, 0x380);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, list380.time, 0x38C);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, widgets458[8], 0xFD8);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, widgets458[35], 0x36A8);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, list3DD8, 0x3DD8);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, widgets3EB0[42], 0x7B10);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, sounds, 0x8240);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, song, 0x8268);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, track, 0x8270);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, instrument, 0x8274);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, demoPlaying, 0x8276);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, demoStep, 0x8278);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, onInstrumentSelect, 0x827C);
MUSIC_EDITOR_FIELD(MusicInstrumentPicker, onGroupSelect, 0x8284);
typedef char music_picker_size_check[sizeof(MusicInstrumentPicker) == 0x828C ? 1 : -1];

/* Values of the edit lock global gEditLock (IsEditedPatternLocked): any
 * other value defers to each pattern's extra[0]. */
#define MUSIC_EDIT_UNLOCKED 0
#define MUSIC_EDIT_LOCKED 1

/* Playback timing kept by both screens (InitTempoTiming). */
typedef struct MusicTiming {
    int pad0;
    int option;    /* 0x04 */
    int bpm;       /* 0x08 */
    int step;      /* 0x0C negative during the microphone count-in */
    int pad10;
    int position;  /* 0x14 MUSIC_STEP_TIME per step */
    /* 0x18 set when a new step starts; a byte (InitTempoTiming stores it
     * with strb, the players read it with ldrb), as
     * MicrogameTiming.stepReached of wwdiy/microgame_engine.h. */
    unsigned char stepReached;
    unsigned char pad19[3];
} MusicTiming;
MUSIC_EDITOR_FIELD(MusicTiming, stepReached, 0x18);
typedef char music_timing_size_check[sizeof(MusicTiming) == 0x1C ? 1 : -1];

/* Note editor selection tool. */
enum NoteSelectState {
    NOTE_SELECT_STRETCHING = 1, /* dragging out a selection */
    NOTE_SELECT_SELECTED = 2,
    NOTE_SELECT_MOVING = 3,
    NOTE_SELECT_CLEARED = 4     /* ClearScoreSelection */
};

/* Entries of gNoteEditorCallbacks, the note editor's table of member
 * functions: the ones InitNoteEditorScene stores in its controls. */
enum NoteEditorCallback {
    NOTE_CB_GENERATOR_STEP = 27,     /* StopSongPlayback */
    NOTE_CB_PAN_MARKER = 29,         /* AnimateTrackSliderTowardValue */
    NOTE_CB_GENERATOR_RESTORE = 57,  /* RestoreTrackSettingsFromBackup */
    NOTE_CB_GENERATOR_COMPOSE = 58,  /* ComposeAndRefreshMusicTrack_021e794c */
    NOTE_CB_GENERATOR_KEEP = 59,     /* KeepMusicSettings */
    NOTE_CB_PICKER_GROUP = 61,       /* OpenPromptWithModeFlag_021e77bc */
    NOTE_CB_PICKER_INSTRUMENT = 62,  /* SetMusicSettingAndApply */
    NOTE_CB_SPRITE_2207C_DONE = 63,  /* HideControlAndSetEntryAnimation_021e96cc */
    NOTE_CB_KEYS_84 = 66,            /* StartKeyboardTouch, as 67 */
    NOTE_CB_KEYS_PRESS = 67,
    NOTE_CB_GRID_LEAVE = 68,         /* DoNothing_021e8f00 */
    NOTE_CB_GRID_HOLD_94 = 69,       /* DragScoreNoteOrSelection */
    NOTE_CB_GRID_HOLD_8C = 70,       /* EraseScoreNoteAtTouch */
    NOTE_CB_GRID_RELEASE = 71,       /* HandleScoreTouchRelease */
    NOTE_CB_GRID_84 = 72,            /* HandleScoreGridNoteTouch_021e7b4c, as 73 */
    NOTE_CB_GRID_PRESS = 73,
    NOTE_CB_PANEL_HOLD_94 = 74,      /* HandleSoundPanelListTouch, as 75 */
    NOTE_CB_PANEL_HOLD_8C = 75,
    NOTE_CB_SELECT_PASTE = 76,       /* HandleSoundEditorPasteAction_021e4e90 */
    NOTE_CB_SELECT_TOOL = 77,        /* ApplyNoteEditorTool */
    NOTE_CB_PARTICLES = 79,          /* HideOffscreenParticles */
    NOTE_CB_SCRIPT_LEAVE = 117,      /* StopPlaybackAndShowControl */
    NOTE_CB_KEYS_HOLD_8C = 134,      /* PlayTouchedKeyboardNote */
    NOTE_CB_KEYS_RELEASE = 136       /* ForgetTouchedKey */
};

/* Note editor tools (NoteEditor.toolGroup.selected). */
enum NoteTool {
    NOTE_TOOL_DRAW = 0,
    NOTE_TOOL_ERASE = 1,
    NOTE_TOOL_SELECT = 2,
    NOTE_TOOL_MICROPHONE = 3    /* notes come from the microphone */
};

#define NOTE_EDITOR_VISIBLE_STEPS 16
#define NOTE_EDITOR_STEP_WIDTH 12   /* pixels per step on the score grid */

/* Key shapes of the note editor's keyboard, one per note slot in the table
 * gKeyboardKeyShapes (slot 0 is a G: the note label of slot n is
 * (n + 7) % 12). A key's sprite animation is KEY_ANIMATION + 2 * shape, +1
 * while it plays. */
enum KeyShape {
    KEY_WHITE_BLACK_ABOVE = 0,  /* C, F */
    KEY_WHITE_BLACK_BELOW = 1,  /* E, B */
    KEY_WHITE_BLACK_BOTH = 2,   /* D, G, A */
    KEY_BLACK = 3
};
#define KEY_ANIMATION 248
#define KEY_SLOT_HEIGHT 6           /* pixels per note slot on the keyboard and the score */
#define DRUM_SLOT_HEIGHT 11         /* pixels per drum on the rhythm keyboard and score */

/* Layout of the members up to 0x2347C, and the objects after it, from the
 * destructor DestructSoundEditorScene. Names like widgets314C are widget
 * arrays whose use is not known yet. */
typedef struct NoteEditor {
    void *vtable;                        /* 0x0 */
    unsigned char pad4[0x10 - 4];
    void *sceneManager;                  /* 0x10 passed to RequestSceneMode and SetSceneDirtyFlag */
    unsigned char pad14[0x38 - 0x14];
    void *vtable38;                      /* 0x38 */
    unsigned char pad3C[0x58 - 0x3C];
    unsigned char flags58;               /* 0x58 bit 7 cleared by ResetAnimationAndClearSceneFlag_021e9690 */
    unsigned char pad59[0x94 - 0x59];
    MusicCallback callback94;            /* 0x94 cleared by OpenSongGenerator */
    unsigned char pad9C[0xEC - 0x9C];
    MusicCallback callbackEC;            /* 0xEC cleared by RestoreScoreScreenGraphics */
    unsigned char padF4[0xC84 - 0xF4];
    /* 0xC84 Part of the scene base class. ShowSoundEditorControls and
     * ResetSoundPromptControls turn its animation on and off. */
    unsigned char object0C84[0xD4C - 0xC84];
    unsigned char padD4C[0x24C4 - 0xD4C];
    /* 0x24C4 ResetSoundPanelVisibility clears it and shows widgets314C[1]
     * while it is 0. */
    unsigned char flag24C4;
    unsigned char pad24C5[3];
    /* 0x24C8 Palette and texture handles from LoadCellBankFile /
     * LoadAnimationBankFile, freed with FreeHeapLocked, and the files
     * they were loaded from. The texture file is also read as the animation
     * table (NNS_G2dGetAnimSequenceByIdx). */
    int paletteHandle;
    int textureHandle;                   /* 0x24CC */
    void *paletteFile;                   /* 0x24D0 */
    void *textureFile;                   /* 0x24D4 */
    /* 0x24D8 Two more heap blocks, freed with FreeHeapLocked by
     * ReleaseSoundEditorResources_021e47a4. */
    int handles24D8[2];
    int values24E0[2];                   /* 0x24E0 cleared by the constructor */
    /* 0x24E8 Built with ConstructTilemap, freed with
     * ReleaseTilemapCells ([0]-[2]). [0] and [1] are the prompt window
     * frames; [3]/[6] are the melodic score backgrounds, [4]/[7] the rhythm
     * ones (LoadScoreBackgroundForTrack); [11] the tilemap that
     * CopyTilemapRectangle fills for the microphone tool. */
    MusicImage images[13];
    MusicButtonGroup toolGroup;          /* 0x25EC selected: enum NoteTool */
    MusicButton toolButtons[4];          /* 0x26D4 enum NoteTool order; bit 0 of motionFlags enables a button */
    MusicButtonGroup group2CA4;
    MusicButton buttons2D8C[2];
    MusicWidgetList list3074;
    /* 0x314C [1] active while flag2B779 is 0, [3]-[5] the track settings
     * sprites (instrument icon, volume, pan), [8] the score page button
     * (UpdateScorePageButton), [9] the undo button (animation 0xAF once
     * undo is available), [10]-[12] the selection panel buttons. */
    MusicWidget widgets314C[13];
    MusicWidgetList list43FC;            /* 0x43FC bit 7 of flags cleared when a picker opens */
    /* 0x44D4 [1] probably the play button: the stop handler resets its
     * animation and callback6C. [3] is hidden while a prompt is open. */
    MusicWidget widgets44D4[4];
    MusicWidgetList panelList;           /* 0x4A94 */
    /* 0x4B6C Sound panel widgets. Bit 0 of motionFlags of [0]-[2] is set
     * while the sub panel is open (ToggleSoundSubPanel); [3].busy blocks
     * the toggle. [0].held (bit 6 of 0x4B8D) blocks touches on the score
     * grid; [3].image is the panel icon, [4].image the track icon. */
    MusicWidget panelWidgets[5];
    MusicWidgetList list529C;
    MusicWidget widgets5374[7];
    MusicWidgetList list5D84;
    MusicWidget widgets5E5C[2];
    MusicWidgetList overviewList;
    /* 0x6214 [2] the overview playhead (frame 0/3/6 stopped, +1 playing;
     * bit 2 of motionFlags set while stopped or paused), [44]-[48] hidden
     * on stop, [49] shown while playing. */
    MusicWidget overview[54];
    MusicWidgetList noteSpriteList;      /* 0xAFB4 x is the score scroll, 120 - firstVisibleStep * 12 */
    MusicWidget noteSprites[4 * MUSIC_STEPS]; /* 0xB08C index step + row * 32 */
    MusicWidgetList beatList;            /* 0x1688C */
    MusicWidget beatWidgets[MUSIC_BEATS];     /* 0x16964 */
    MusicWidgetList list174E4;
    MusicWidget widgets175BC[32];
    /* 0x1A3BC to 0x1BA64 Microphone tool controls: list1A3BC is shown
     * while stopped, list1A774 / widgets1A84C and widgets1AC04[0] while
     * recording; widgets1A84C[1].imageFC is the tempo ratio (20.12). */
    MusicWidgetList list1A3BC;
    MusicWidget widgets1A494[2];
    MusicWidgetList list1A774;
    MusicWidget widgets1A84C[2];
    MusicWidgetList list1AB2C;
    MusicWidget widgets1AC04[10];
    MusicWidgetList drumIconList;        /* 0x1BA64 */
    MusicWidget drumIcons[MUSIC_DRUM_IDS];    /* 0x1BB3C */
    MusicWidgetList keyList;             /* 0x1CF5C */
    MusicWidget keys[MUSIC_NOTE_SLOTS];       /* 0x1D034 keyboard, one per note slot */
    MusicWidgetList flyingNotesList;
    MusicWidget flyingNotes[10];
    /* 0x2035C The volume picker: volumePicker[2 + index] are the options
     * for volume index 0-4, [7] the cursor. */
    MusicWidgetList volumePickerList;
    MusicWidget volumePicker[8];
    /* 0x20FB4 The pan picker: panPicker[2 + index] the options, [7] the
     * cursor, [1] a marker that takes the chosen option's x. */
    MusicWidgetList panPickerList;
    MusicWidget panPicker[8];
    /* 0x21C0C The score grid's touch area: ScrollScorePageLeft and Right
     * hand it to DragScoreNoteOrSelection. */
    MusicListControl listControl21C0C;
    MusicSound sound21CCC;
    MusicListControl listControl21CD4;   /* 0x21CD4 the touch area of the keyboard, left of the grid */
    MusicSound sound21D94;
    MusicWidget noteLabel;
    MusicWidget widget21F0C;
    MusicWidget widget2207C;
    /* 0x221EC Two rows of three particles (DestructSpriteEx2), shown by
     * UpdateNoteEditorFrame when microphone recording starts: row 0 on the
     * main screen, row 1 a screen height lower on the other one, so they
     * seem to fly from one screen into the other. */
    MusicParticle particles[2][3];
    MusicListControl listControl22B34;   /* 0x22B34 the screen fade (StartDisplayFade) */
    MusicSound sound22BF4;
    unsigned char pad22BFC[4];
    int value22C00;                      /* 0x22C00 the frame update plays no notes while it is not 0 */
    unsigned char pad22C04[0x22C10 - 0x22C04];
    unsigned char sceneObject[0x23000 - 0x22C10]; /* 0x22C10 DestructMask */
    MusicWidget widget23000;
    unsigned char textPanel[0x2347C - 0x23170];   /* 0x23170 DestructEventProc */
    MusicSound soundEffects;             /* 0x2347C PlaySoundEffect player */
    MusicSound sound23484;
    MusicSound trackSounds[MUSIC_TRACKS]; /* 0x2348C sound handle per track; the
                                          * destructor frees [0]-[3] as an array */
    MusicInstrumentPicker picker;        /* 0x234B4 picker.track (0x2B724) is set by SelectMusicEditorTrack */
    /* 0x2B740 0 after StopSongPlayback; OpenSongGenerator tests for 1
     * or 2. The playback buttons set 0 (stop), 1 (play) and 2. */
    int playState;
    int selectState;                     /* 0x2B744 enum NoteSelectState */
    /* 0x2B748 Tool button that SelectSoundPanelEntry selects again
     * (SelectRadioButton on toolGroup), probably the tool used before. */
    short savedTool;
    unsigned char pad2B74A[2];
    int firstVisibleStep;                /* 0x2B74C */
    int value2B750;                      /* 0x2B750 cleared by the constructor */
    int drawStep;                        /* 0x2B754 step being drawn, -1 for none */
    MusicWidget *drawSprite;             /* 0x2B758 its sprite */
    int lastTouchedNote;                 /* 0x2B75C */
    /* 0x2B760 Set by the first edit that saved an undo point
     * (MarkNoteEditorEdited, which also shows the undo button
     * widgets314C[9] as enabled). While 0, AnimateUndoButton
     * plays only the button's press animation (180, 174); otherwise it
     * flips `undone` (on: animations 178, 177; off: 179, 176). */
    unsigned char undoAvailable;
    /* 0x2B761 1 while the last edit is undone: the undo button handler
     * (HandleNoteEditorUndoButton) then saves the pattern to backups[1]
     * and restores backups[0]; at 0 it restores backups[1] (redo). A new
     * edit clears it. */
    unsigned char undone;
    unsigned char editPending;           /* 0x2B762 set by ShowTrackSelectionControls; RevertPendingScoreEdit then restores backups[3] */
    unsigned char pad2B763;
    /* 0x2B764 Blink timer of drawSprite: UpdateNoteEditorFrame adds the
     * frame time, wraps it at 0x1E000 (30 frames) and shows the sprite while
     * it is <= 0xA000. Drawing a drum resets it. */
    int blinkTime;
    /* 0x2B768 Probably a blend weight, 0-12: the frame update moves it by
     * blendStep and writes it, and 16 minus it, to the layer settings at
     * gScreens. UpdateScoreBlendStep sets blendStep to 1
     * while a selection or a drawn note is active, else to -1. */
    signed char blendLevel;
    signed char blendStep;               /* 0x2B769 */
    unsigned char pad2B76A[2];
    int pickerValue;                     /* 0x2B76C instrument, volume or pan chosen */
    /* 0x2B770 Set once the pattern was backed up (SaveUndoPattern)
     * during an erase stroke; the touch release plays the edit sound and
     * clears it. */
    unsigned char eraseBackedUp;        /* read unsigned */
    /* 0x2B771 Set while the stylus is down on the score grid: the grid
     * touch handler ignores repeats until the release clears it. */
    unsigned char gridTouched;          /* read unsigned */
    unsigned char pad2B772[2];
    /* 0x2B774 Rows the sound panel's track list is shifted by: the touched
     * row minus this is the track, and the list widgets move to
     * y = 70 - 13 * shift (StartPanelScrollTracks). Reset to 0 when a panel
     * closes. */
    int trackListShift;
    /* 0x2B778 Passed as the button state by ShowSoundEditorPromptWindow,
     * which opens its prompt only while it is 0. Read unsigned. */
    unsigned char flag2B778;
    signed char flag2B779;               /* 0x2B779 widgets314C[1] is active only while 0 */
    /* 0x2B77A A song header and two patterns from a microgame file
     * (LoadSoundPatternPreview), compared by CompareTrackPhrase. */
    signed char referenceHeader[MUSIC_SONG_PATTERNS_OFFSET];
    MusicPattern referencePatterns[2];   /* 0x2B781 */
    /* 0x2B9A9 Pattern copies. [2] is saved when track settings open;
     * RestoreSongNoteBackup copies the notes of [3] back. */
    MusicPattern backups[4];
    signed char clipNotes[16];           /* 0x2BDF9 CopySelectedNotes */
    signed char clipDrums[MUSIC_DRUM_ROWS][16]; /* 0x2BE09 */
    unsigned char pad2BE49[0x2BE4C - 0x2BE49];
    MusicTiming timing;                  /* 0x2BE4C */
    unsigned char settingsOpen;          /* 0x2BE68 set by OpenSongGenerator; read unsigned */
    unsigned char pad2BE69[3];
    unsigned char object2BE6C[0x2BE78 - 0x2BE6C]; /* QueueTileLayerUpload (ClearScoreSelection) */
    unsigned char imageBuffer[0x2BEF8 - 0x2BE78]; /* 0x2BE78 FreeImageBufferB; size unknown */
    /* 0x2BEF8 The selection rectangle, in grid pixels (12 per step). */
    int touchX, touchY;
    int selectLeft;                      /* 0x2BF00 */
    int selectTop;
    int selectRight;                     /* 0x2BF08 */
    int selectBottom;                    /* 0x2BF0C probably, after left, top, right; cleared by the constructor */
    int moveX;                           /* 0x2BF10 how far the selection was dragged */
    int moveY;
    int selectTrack;                     /* 0x2BF18 -1 for none */
    int selectFirstStep;                 /* 0x2BF1C */
    int selectEndStep;                   /* 0x2BF20 exclusive */
    unsigned char audioStream[0x2BF78 - 0x2BF24];   /* 0x2BF24 InitAudioStreamFields */
    /* 0x2BF78 ConstructMicInput / DestructMicInput / StopMicInput;
     * StopMicInputSampling and StartMicInputSampling take it. */
    unsigned char micInput[0x2CFB0 - 0x2BF78];
    signed char lastSungNote;            /* 0x2CFB0 note slot last recorded from the microphone, -1 for none */
    unsigned char pad2CFB1[3];
    /* 0x2CFB4 Freed by DestructSongGenerator; ComposeAndRefreshMusicTrack
     * hands it to ComposeSongWithCurrentSettings. */
    SongGeneratorPanel generator;
    unsigned char list174E4Visible;      /* 0x30544 SetSoundPanelVisible stores it and shows list174E4 with it; read unsigned */
    unsigned char pad30545[3];
    void *vtable30548;                   /* 0x30548 */
} NoteEditor;
MUSIC_EDITOR_FIELD(NoteEditor, sceneManager, 0x10);
MUSIC_EDITOR_FIELD(NoteEditor, vtable38, 0x38);
MUSIC_EDITOR_FIELD(NoteEditor, flags58, 0x58);
MUSIC_EDITOR_FIELD(NoteEditor, callback94, 0x94);
MUSIC_EDITOR_FIELD(NoteEditor, callbackEC, 0xEC);
MUSIC_EDITOR_FIELD(NoteEditor, object0C84, 0xC84);
MUSIC_EDITOR_FIELD(NoteEditor, flag24C4, 0x24C4);
MUSIC_EDITOR_FIELD(NoteEditor, paletteHandle, 0x24C8);
MUSIC_EDITOR_FIELD(NoteEditor, handles24D8, 0x24D8);
MUSIC_EDITOR_FIELD(NoteEditor, values24E0, 0x24E0);
MUSIC_EDITOR_FIELD(NoteEditor, images, 0x24E8);
MUSIC_EDITOR_FIELD(NoteEditor, images[3].data, 0x2528);
MUSIC_EDITOR_FIELD(NoteEditor, toolGroup.selected, 0x26C2);
MUSIC_EDITOR_FIELD(NoteEditor, group2CA4, 0x2CA4);
MUSIC_EDITOR_FIELD(NoteEditor, widgets314C, 0x314C);
MUSIC_EDITOR_FIELD(NoteEditor, widgets314C[9], 0x3E3C);
MUSIC_EDITOR_FIELD(NoteEditor, panelList, 0x4A94);
MUSIC_EDITOR_FIELD(NoteEditor, panelWidgets[4].image, 0x51F4);
MUSIC_EDITOR_FIELD(NoteEditor, overviewList, 0x613C);
MUSIC_EDITOR_FIELD(NoteEditor, noteSpriteList.x, 0xAFC8);
MUSIC_EDITOR_FIELD(NoteEditor, noteSprites, 0xB08C);
MUSIC_EDITOR_FIELD(NoteEditor, beatWidgets, 0x16964);
MUSIC_EDITOR_FIELD(NoteEditor, list1AB2C, 0x1AB2C);
MUSIC_EDITOR_FIELD(NoteEditor, drumIcons, 0x1BB3C);
MUSIC_EDITOR_FIELD(NoteEditor, keys, 0x1D034);
MUSIC_EDITOR_FIELD(NoteEditor, panPickerList, 0x20FB4);
MUSIC_EDITOR_FIELD(NoteEditor, listControl21C0C, 0x21C0C);
MUSIC_EDITOR_FIELD(NoteEditor, noteLabel, 0x21D9C);
MUSIC_EDITOR_FIELD(NoteEditor, particles, 0x221EC);
MUSIC_EDITOR_FIELD(NoteEditor, sceneObject, 0x22C10);
MUSIC_EDITOR_FIELD(NoteEditor, textPanel, 0x23170);
MUSIC_EDITOR_FIELD(NoteEditor, soundEffects, 0x2347C);
MUSIC_EDITOR_FIELD(NoteEditor, trackSounds, 0x2348C);
MUSIC_EDITOR_FIELD(NoteEditor, picker, 0x234B4);
MUSIC_EDITOR_FIELD(NoteEditor, picker.track, 0x2B724);
MUSIC_EDITOR_FIELD(NoteEditor, playState, 0x2B740);
MUSIC_EDITOR_FIELD(NoteEditor, selectState, 0x2B744);
MUSIC_EDITOR_FIELD(NoteEditor, savedTool, 0x2B748);
MUSIC_EDITOR_FIELD(NoteEditor, value2B750, 0x2B750);
MUSIC_EDITOR_FIELD(NoteEditor, undoAvailable, 0x2B760);
MUSIC_EDITOR_FIELD(NoteEditor, undone, 0x2B761);
MUSIC_EDITOR_FIELD(NoteEditor, blinkTime, 0x2B764);
MUSIC_EDITOR_FIELD(NoteEditor, blendLevel, 0x2B768);
MUSIC_EDITOR_FIELD(NoteEditor, blendStep, 0x2B769);
MUSIC_EDITOR_FIELD(NoteEditor, eraseBackedUp, 0x2B770);
MUSIC_EDITOR_FIELD(NoteEditor, gridTouched, 0x2B771);
MUSIC_EDITOR_FIELD(NoteEditor, flag2B778, 0x2B778);
MUSIC_EDITOR_FIELD(NoteEditor, firstVisibleStep, 0x2B74C);
MUSIC_EDITOR_FIELD(NoteEditor, drawStep, 0x2B754);
MUSIC_EDITOR_FIELD(NoteEditor, lastTouchedNote, 0x2B75C);
MUSIC_EDITOR_FIELD(NoteEditor, editPending, 0x2B762);
MUSIC_EDITOR_FIELD(NoteEditor, pickerValue, 0x2B76C);
MUSIC_EDITOR_FIELD(NoteEditor, trackListShift, 0x2B774);
MUSIC_EDITOR_FIELD(NoteEditor, flag2B779, 0x2B779);
MUSIC_EDITOR_FIELD(NoteEditor, referenceHeader, 0x2B77A);
MUSIC_EDITOR_FIELD(NoteEditor, backups, 0x2B9A9);
MUSIC_EDITOR_FIELD(NoteEditor, clipNotes, 0x2BDF9);
MUSIC_EDITOR_FIELD(NoteEditor, clipDrums, 0x2BE09);
MUSIC_EDITOR_FIELD(NoteEditor, timing, 0x2BE4C);
MUSIC_EDITOR_FIELD(NoteEditor, settingsOpen, 0x2BE68);
MUSIC_EDITOR_FIELD(NoteEditor, object2BE6C, 0x2BE6C);
MUSIC_EDITOR_FIELD(NoteEditor, imageBuffer, 0x2BE78);
MUSIC_EDITOR_FIELD(NoteEditor, touchX, 0x2BEF8);
MUSIC_EDITOR_FIELD(NoteEditor, selectLeft, 0x2BF00);
MUSIC_EDITOR_FIELD(NoteEditor, moveX, 0x2BF10);
MUSIC_EDITOR_FIELD(NoteEditor, selectTrack, 0x2BF18);
MUSIC_EDITOR_FIELD(NoteEditor, selectEndStep, 0x2BF20);
MUSIC_EDITOR_FIELD(NoteEditor, audioStream, 0x2BF24);
MUSIC_EDITOR_FIELD(NoteEditor, micInput, 0x2BF78);
MUSIC_EDITOR_FIELD(NoteEditor, lastSungNote, 0x2CFB0);
MUSIC_EDITOR_FIELD(NoteEditor, list174E4Visible, 0x30544);
MUSIC_EDITOR_FIELD(NoteEditor, generator, 0x2CFB4);
MUSIC_EDITOR_FIELD(NoteEditor, vtable30548, 0x30548);

/* Arrangement scene mode (ArrangementScene.mode). */
enum ArrangementMode {
    ARRANGE_NORMAL = 0,
    /* The play button handler (HandleArrangementPlayButton) sets it and
     * stops the picker's demo phrase; stop and pause set 0. In this mode a
     * touched bar moves the playback timing to its slot
     * (SelectArrangementBar). */
    ARRANGE_PLAYING = 1,
    ARRANGE_BAR_SELECTED = 2,
    ARRANGE_DRAGGING_BAR = 3,
    ARRANGE_DRAGGING_END = 4,
    ARRANGE_HIGHLIGHTING = 5
};

/* Arrangement picker kind (ArrangementScene.pickerKind). */
enum ArrangementPicker {
    PICKER_INSTRUMENT = 0,
    PICKER_VOLUME = 1,
    PICKER_PAN = 2
};

#define ARRANGE_SLOTS_PER_ROW 12
#define ARRANGE_ROW_WIDTH 240        /* pixels per row of 12 patterns */
/* Indexes into ArrangementScene.widgets. */
#define ARRANGE_END_MARKER 24        /* end-of-song marker */
#define ARRANGE_SLOT_WIDGETS 25      /* widgets[25 + slot] is the bar of slot `slot` */
#define ARRANGE_SLOT_CURSOR 49       /* on the selected bar (the highlighted one in ARRANGE_HIGHLIGHTING) */
#define ARRANGE_PLAYHEAD 50          /* x/y at 0x12E60 */
#define ARRANGE_DROP_MARKER 51       /* shows where a dragged bar would land */
#define ARRANGE_WIDGETS 52


/* Layout up to 0x1C5CC from the destructor DestructSongArrangementScene. */
typedef struct ArrangementScene {
    void *vtable;                        /* 0x0 */
    unsigned char pad4[0x10 - 4];
    void *sceneManager;                  /* 0x10 passed to RequestSceneMode and SetSceneDirtyFlag */
    unsigned char pad14[0x38 - 0x14];
    void *vtable38;                      /* 0x38 */
    unsigned char pad3C[0x58 - 0x3C];
    unsigned char flags58;               /* 0x58 bit 7 cleared by ResetAnimationAndClearSceneFlag_021e9690 */
    unsigned char pad59[0x94 - 0x59];
    MusicCallback callback94;            /* 0x94 cleared by OpenSongGenerator */
    unsigned char pad9C[0xEC - 0x9C];
    MusicCallback callbackEC;            /* 0xEC cleared by RestoreScoreScreenGraphics */
    unsigned char padF4[0xC84 - 0xF4];
    /* 0xC84 Part of the scene base class. ShowSoundEditorControls and
     * ResetSoundPromptControls turn its animation on and off. */
    unsigned char object0C84[0xD4C - 0xC84];
    unsigned char padD4C[0x24C8 - 0xD4C];
    /* 0x24C8 Palette and texture handles from LoadCellBankFile /
     * LoadAnimationBankFile, freed with FreeHeapLocked, and the files
     * they were loaded from. The texture file is also read as the animation
     * table (NNS_G2dGetAnimSequenceByIdx). */
    int paletteHandle;
    int textureHandle;                   /* 0x24CC */
    void *paletteFile;                   /* 0x24D0 */
    void *textureFile;                   /* 0x24D4 */
    unsigned char image24D8[0x2500 - 0x24D8]; /* DestructImageBuffer */
    MusicImage images[6];                /* 0x2500 */
    MusicSound trackSounds[MUSIC_TRACKS]; /* 0x2578 sound handle per track;
                                         * [4] also plays PlayArrangementDrumPreview */
    MusicSound soundEffects;             /* 0x25A0 */
    MusicInstrumentPicker picker;        /* 0x25A8 */
    MusicWidgetList listA834;
    /* 0xA90C [0], [1] two buttons that SetArrangementButtonsEnabled enables and
     * disables (disabled in ARRANGE_BAR_SELECTED); [2] swaps places with
     * songSettings[1] when the picker panel opens. */
    MusicWidget widgetsA90C[4];
    MusicWidgetList songSettingsList;
    /* 0xAFA4 Song settings (layout records 0220AD1C): [1] the song option,
     * [2]/[3] the tempo digits, [5] the tempo slider knob. */
    MusicWidget songSettings[6];
    /* 0xB844 Menu shown for a selected slot whose pattern is in use;
     * usedSlotButtons[0] is probably the copy button. */
    MusicWidgetList usedSlotMenu;
    MusicWidget usedSlotButtons[3];
    MusicWidgetList blankSlotMenu;       /* 0xBD6C menu shown for a blank slot */
    MusicWidget blankSlotButtons[2];
    MusicWidgetList listC124;
    MusicWidget widgetsC1FC[3];
    MusicWidgetList listC64C;
    MusicWidget widgetsC724[2];
    MusicWidgetList listCA04;
    MusicWidget widgetsCADC[2];          /* 0xCADC [0] is the undo button (SaveSongUndoSnapshot) */
    MusicWidgetList listCDBC;
    /* 0xCE94 [1] the record's title, [4] the tempo, [6] the end marker of
     * the beat strip, [8]/[9] the playback buttons' sprites, [10] the track
     * marker (x 31, y 70 + 20 * track or 110), [11 + track] the note
     * indicators of the beat strip (UpdateTrackNoteIndicator). */
    MusicWidget widgetsCE94[16];
    MusicWidgetList widgetList;          /* 0xE594 */
    MusicWidget widgets[ARRANGE_WIDGETS]; /* 0xE66C see ARRANGE_* indexes */
    MusicWidgetList beatMarkList;        /* 0x1312C */
    /* 0x13204 The beat strip: [track * 11 + column] the beat marks of 11
     * columns, 24 px apart, at y 70 + 20 * track; [55]/[56] the two visible
     * pattern labels and [57]/[58] their numbers
     * (DrawScoreBarBackgroundsAndNumbers). */
    MusicWidget beatMarks[59];
    MusicWidgetList timeDigitList;       /* 0x186D4 */
    /* 0x187AC Digits m, s, s: [0]-[2] the playback time, [3]-[5] the song
     * length (UpdateSongLengthTimeDigits). Animation 0x185 + digit, 0x18F
     * blank. */
    MusicWidget timeDigits[6];
    /* 0x1904C The picker panel's track selector: options carry the track
     * in value, [5] the cursor, [9] shows the rhythm track. */
    MusicWidgetList trackPickerList;
    MusicWidget trackPicker[13];
    MusicWidgetList volumePickerList;    /* 0x1A3D4 volume picker: [5] the cursor, [6]/[7] the volume sprites */
    MusicWidget volumePicker[8];
    MusicWidgetList panPickerList;       /* 0x1B02C pan picker */
    MusicWidget panPicker[8];            /* 0x1B104 [5] moves to the chosen option */
    /* 0x1BC84 ConstructDisplayFade; the destructor frees its member at
     * 0x1BCA8 (DestructMotion). */
    unsigned char listControl[0x1BD44 - 0x1BC84];
    MusicSound sound1BD44;
    unsigned char pad1BD4C[4];
    /* 0x1BD50 UpdateArrangementPreviewPlayback advances the playback
     * position only while it is 0. Writer not found yet. */
    int value1BD50;
    unsigned char pad1BD54[0x1BD60 - 0x1BD54];
    MusicWidget widget1BD60;
    unsigned char sceneObject[0x1C2C0 - 0x1BED0]; /* 0x1BED0 ConstructSceneTextWidget / DestructMask */
    unsigned char textPanel[0x1C5CC - 0x1C2C0];   /* 0x1C2C0 InitPromptSprite / DestructEventProc */
    int mode;                            /* 0x1C5CC enum ArrangementMode */
    /* 0x1C5D0 Set by RestoreSoundControlGrid and tested by
     * DragArrangementEndMarker; the constructor sets 0, 0, 1, 0. */
    unsigned char gridFlags[4];
    int sliderX;                         /* 0x1C5D4 tempo slider drag */
    int sliderTouchX;
    int sliderLastX;                     /* 0x1C5DC */
    unsigned char flag1C5E0;             /* 0x1C5E0 cleared when a tempo drag starts (BeginSoundControlEdit) */
    unsigned char pad1C5E1[0x1C5E4 - 0x1C5E1];
    /* 0x1C5E4 InitTempoTiming(&timing, ..., slot * 32). bpm (0x1C5EC) is
     * 60 + 10 * tempo, or 120; step (0x1C5F0) is pattern * 32 + step;
     * position (0x1C5F8) advances MUSIC_PATTERN_TIME per pattern at 120 BPM. */
    MusicTiming timing;
    int shownTime;                       /* 0x1C600 moves toward timing.position each frame */
    int selectSlot;                      /* 0x1C604 slot to select, or copy source */
    int dragSlot;                        /* 0x1C608 -1 for none */
    int dropSlot;                        /* 0x1C60C */
    int endMarkerStart;                  /* 0x1C610 */
    int endMarkerCount;                  /* 0x1C614 written to pattern_count on drop */
    int grabX;                           /* 0x1C618 */
    int grabY;
    unsigned char beatMasks[MUSIC_TRACKS][192]; /* 0x1C620 bit n = step n, per beat */
    /* 0x1C9E0 x of the first beat mark column, 20.12 fixed point:
     * BuildSoundPatternBeatMasks sets 47 px, ResetArrangementPlaybackView places
     * the marks 24 px apart from it. */
    int beatMarkX;
    /* 0x1C9E4 Set by EnterSongArrangementScene when the previous scene
     * (last entry of the scene manager's history) is 10: the scene then
     * shows the song at data_021a5e24 in ARRANGE_HIGHLIGHTING mode,
     * probably to pick a pattern from another record. Read unsigned. */
    unsigned char otherSongShown;
    unsigned char pad1C9E5[0x1C9E8 - 0x1C9E5];
    unsigned char undoSong[0x2000];      /* 0x1C9E8 whole-song snapshot (MUSIC_SONG_SIZE used) */
    unsigned char redoSong[0x2000];      /* 0x1E9E8 */
    unsigned char undoAvailable;         /* 0x209E8 read unsigned (SaveSongUndoSnapshot) */
    unsigned char redoAvailable;         /* 0x209E9 */
    unsigned char pad209EA[0x209EC - 0x209EA];
    int pickerTrack;                     /* 0x209EC 0-3 melodic, 4 rhythm */
    int pickerKind;                      /* 0x209F0 enum ArrangementPicker */
    /* 0x209F4 Value chosen in each picker; the constructor starts them at
     * 0, 3 and 2. SelectPanPickerOption stores the pan and writes it to
     * pan[track] of every pattern (SetSongTrackPan). */
    int pickerInstrument;
    int pickerVolume;                    /* 0x209F8 */
    int pickerPan;                       /* 0x209FC */
    /* 0x20A00 Copies of instrument[pickerTrack] (drum_kit for the rhythm
     * track), volume[pickerTrack] and pan[pickerTrack] of each pattern;
     * the picker close handlers (CloseArrangementInstrumentPicker,
     * CloseArrangementVolumePicker / _021f30a0) save an undo
     * snapshot when a pattern differs. Read unsigned. */
    unsigned char savedInstrument[MUSIC_PATTERNS];
    unsigned char savedVolume[MUSIC_PATTERNS];   /* 0x20A18 */
    unsigned char savedPan[MUSIC_PATTERNS];      /* 0x20A30 */
    unsigned char dragStartTempo;        /* 0x20A48 tempo index when a tempo drag starts (a byte: BeginSoundControlEdit) */
    unsigned char pad20A49[0x20A4C - 0x20A49];
    /* 0x20A4C Passed each frame to DrawScoreBarBackgroundsAndNumbers
     * (UpdateSoundEditorFrame); written by ScrollArrangementBeatStrip: the
     * current, previous pattern, 0, the next two patterns and the strip's
     * scroll offset in pixels. */
    int barDrawArgs[6];
    unsigned char pickerSong[MUSIC_SONG_SIZE]; /* 0x20A64 song copy taken when a picker opens */
    unsigned char pickerSongSaved;       /* 0x2244B set by BeginSoundControlEdit with the pickerSong copy */
    /* 0x2244C Last touch position of a bar or end marker drag, less the
     * grab offset; set to 0 when a drag starts. */
    int dragX;
    int dragY;                           /* 0x22450 */
    unsigned char drag22454;             /* 0x22454 cleared when a drag starts; no reader found */
    unsigned char barDragAllowed;        /* 0x22455 */
    unsigned char barDragActive;
    unsigned char endDragActive;         /* 0x22457 */
    unsigned char flags22458[2];         /* 0x22458 the constructor sets 1, 0; RestoreSoundControlGrid tests [0] (read unsigned) */
    unsigned char pad2245A[0x2245C - 0x2245A];
    void *vtable2245C;                   /* 0x2245C first word of an object built by ConstructResourceHandle */
} ArrangementScene;
MUSIC_EDITOR_FIELD(ArrangementScene, sceneManager, 0x10);
MUSIC_EDITOR_FIELD(ArrangementScene, vtable38, 0x38);
MUSIC_EDITOR_FIELD(ArrangementScene, flags58, 0x58);
MUSIC_EDITOR_FIELD(ArrangementScene, callback94, 0x94);
MUSIC_EDITOR_FIELD(ArrangementScene, object0C84, 0xC84);
MUSIC_EDITOR_FIELD(ArrangementScene, paletteHandle, 0x24C8);
MUSIC_EDITOR_FIELD(ArrangementScene, images, 0x2500);
MUSIC_EDITOR_FIELD(ArrangementScene, trackSounds, 0x2578);
MUSIC_EDITOR_FIELD(ArrangementScene, soundEffects, 0x25A0);
MUSIC_EDITOR_FIELD(ArrangementScene, picker, 0x25A8);
MUSIC_EDITOR_FIELD(ArrangementScene, listA834, 0xA834);
MUSIC_EDITOR_FIELD(ArrangementScene, songSettings, 0xAFA4);
MUSIC_EDITOR_FIELD(ArrangementScene, usedSlotMenu, 0xB844);
MUSIC_EDITOR_FIELD(ArrangementScene, blankSlotMenu, 0xBD6C);
MUSIC_EDITOR_FIELD(ArrangementScene, listCDBC, 0xCDBC);
MUSIC_EDITOR_FIELD(ArrangementScene, widgetList, 0xE594);
MUSIC_EDITOR_FIELD(ArrangementScene, widgets, 0xE66C);
MUSIC_EDITOR_FIELD(ArrangementScene, widgets[ARRANGE_END_MARKER], 0x108EC);
MUSIC_EDITOR_FIELD(ArrangementScene, widgets[ARRANGE_PLAYHEAD].x, 0x12E60);
MUSIC_EDITOR_FIELD(ArrangementScene, beatMarks, 0x13204);
MUSIC_EDITOR_FIELD(ArrangementScene, timeDigits[0].image, 0x18874);
MUSIC_EDITOR_FIELD(ArrangementScene, timeDigits[3].image, 0x18CC4);
MUSIC_EDITOR_FIELD(ArrangementScene, trackPickerList, 0x1904C);
MUSIC_EDITOR_FIELD(ArrangementScene, panPickerList, 0x1B02C);
MUSIC_EDITOR_FIELD(ArrangementScene, volumePickerList, 0x1A3D4);
MUSIC_EDITOR_FIELD(ArrangementScene, listControl, 0x1BC84);
MUSIC_EDITOR_FIELD(ArrangementScene, value1BD50, 0x1BD50);
MUSIC_EDITOR_FIELD(ArrangementScene, widget1BD60, 0x1BD60);
MUSIC_EDITOR_FIELD(ArrangementScene, textPanel, 0x1C2C0);
MUSIC_EDITOR_FIELD(ArrangementScene, mode, 0x1C5CC);
MUSIC_EDITOR_FIELD(ArrangementScene, gridFlags, 0x1C5D0);
MUSIC_EDITOR_FIELD(ArrangementScene, sliderX, 0x1C5D4);
MUSIC_EDITOR_FIELD(ArrangementScene, flag1C5E0, 0x1C5E0);
MUSIC_EDITOR_FIELD(ArrangementScene, timing, 0x1C5E4);
MUSIC_EDITOR_FIELD(ArrangementScene, timing.bpm, 0x1C5EC);
MUSIC_EDITOR_FIELD(ArrangementScene, timing.position, 0x1C5F8);
MUSIC_EDITOR_FIELD(ArrangementScene, shownTime, 0x1C600);
MUSIC_EDITOR_FIELD(ArrangementScene, grabX, 0x1C618);
MUSIC_EDITOR_FIELD(ArrangementScene, beatMasks, 0x1C620);
MUSIC_EDITOR_FIELD(ArrangementScene, beatMarkX, 0x1C9E0);
MUSIC_EDITOR_FIELD(ArrangementScene, otherSongShown, 0x1C9E4);
MUSIC_EDITOR_FIELD(ArrangementScene, undoSong, 0x1C9E8);
MUSIC_EDITOR_FIELD(ArrangementScene, undoAvailable, 0x209E8);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerTrack, 0x209EC);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerInstrument, 0x209F4);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerPan, 0x209FC);
MUSIC_EDITOR_FIELD(ArrangementScene, savedInstrument, 0x20A00);
MUSIC_EDITOR_FIELD(ArrangementScene, savedPan, 0x20A30);
MUSIC_EDITOR_FIELD(ArrangementScene, dragStartTempo, 0x20A48);
MUSIC_EDITOR_FIELD(ArrangementScene, barDrawArgs, 0x20A4C);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerSong, 0x20A64);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerSongSaved, 0x2244B);
MUSIC_EDITOR_FIELD(ArrangementScene, dragX, 0x2244C);
MUSIC_EDITOR_FIELD(ArrangementScene, drag22454, 0x22454);
MUSIC_EDITOR_FIELD(ArrangementScene, barDragAllowed, 0x22455);
MUSIC_EDITOR_FIELD(ArrangementScene, flags22458, 0x22458);
MUSIC_EDITOR_FIELD(ArrangementScene, vtable2245C, 0x2245C);

#endif
