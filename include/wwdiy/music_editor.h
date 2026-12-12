/* The two scene objects of the music editor (ov018): the note editor, which
 * edits one pattern, and the arrangement scene, which edits the whole song.
 * Field notes: docs/music_editor.md. Song data: wwdiy/music.h.
 *
 * The member objects of both scenes (widget lists, widget arrays, images,
 * sound handles, panels) come from their destructors and constructors;
 * names with an offset in them (widgets314C) are members whose use is not
 * known yet. Inside those objects only fields that matched code uses are
 * named; the gaps are padding named after their start offset.
 * MUSIC_EDITOR_FIELD checks each named field's
 * offset when a source includes this header, so a wrong pad size fails to
 * compile instead of shifting every field after it.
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
 * MemberCallbackRecord in src/guided_codegen/usa/member_callback.h). The
 * note editor's handlers are copied from the table at 02207820 with 112
 * (0x70) subtracted from word[1]. */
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

/* The 0x170-byte control used for buttons, sprites and keys on both screens.
 * Both scene destructors free arrays of them with DestructWidget_02012898. */
typedef struct MusicWidget {
    unsigned char head[0xC];
    int time;                          /* 0x0C 20.12 fixed point; AnimateTilemapRevealStep uses its integer part */
    unsigned char pad10[2];
    short touchTop;                    /* 0x12 GetTouchYRelative_021e6d90 returns touch y minus this */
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
    /* 0x24 Motion object, up to 0x40: StartWidgetMotion* animate it and
     * UpdateAnimationTimer resets it. Its first word is a counter that the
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
    unsigned char pad64[0x6C - 0x64];
    MusicCallback callback6C;          /* 0x6C set by the playback buttons of the note editor */
    MusicCallback callback74;          /* 0x74 */
    unsigned char pad7C[0xA4 - 0x7C];
    MusicCallback callbackA4;          /* 0xA4 */
    unsigned char padAC[0xB4 - 0xAC];
    MusicCallback callback;            /* 0xB4 */
    unsigned char value;               /* 0xBC chosen option of a selector widget (song generator) */
    unsigned char padBD[0xC8 - 0xBD];
    /* 0xC8 Sprite image object, up to 0x164; split around the one word of
     * it that code uses. */
    unsigned char image[0xF4 - 0xC8];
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
    unsigned char pad166[0x16E - 0x166];
    /* 0x16E Added to animation numbers (SelectTrackInstrument,
     * AnimateSoundSlotSelection), probably a per-widget colour variant. */
    short animationOffset;
} MusicWidget;
MUSIC_EDITOR_FIELD(MusicWidget, time, 0x0C);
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
MUSIC_EDITOR_FIELD(MusicWidget, callbackA4, 0xA4);
MUSIC_EDITOR_FIELD(MusicWidget, callback, 0xB4);
MUSIC_EDITOR_FIELD(MusicWidget, value, 0xBC);
MUSIC_EDITOR_FIELD(MusicWidget, image, 0xC8);
MUSIC_EDITOR_FIELD(MusicWidget, imageF4, 0xF4);
MUSIC_EDITOR_FIELD(MusicWidget, imageFC, 0xFC);
MUSIC_EDITOR_FIELD(MusicWidget, animation, 0x140);
MUSIC_EDITOR_FIELD(MusicWidget, animationOffset, 0x16E);
typedef char music_widget_size_check[sizeof(MusicWidget) == 0x170 ? 1 : -1];

/* The 0xD8-byte list object in front of each widget array (freed with
 * DestructWidgetList_02012908). Its x moves the whole array: the score
 * scroll is the x of the note sprite list. */
typedef struct MusicWidgetList {
    unsigned char head[0xC];
    int time;                          /* 0x0C as in MusicWidget */
    unsigned char pad10[4];
    short x;                           /* 0x14 */
    short y;                           /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;               /* 0x20 as in MusicWidget: bit 7 probably hidden */
    unsigned char pad21[0x5C - 0x21];
    MusicCallback callback5C;          /* 0x5C as in MusicWidget */
    unsigned char pad64[0xB4 - 0x64];
    MusicCallback callback;            /* 0xB4 */
    unsigned char padBC[0xD8 - 0xBC];
} MusicWidgetList;
typedef char music_widget_list_size_check[sizeof(MusicWidgetList) == 0xD8 ? 1 : -1];
MUSIC_EDITOR_FIELD(MusicWidgetList, time, 0x0C);
MUSIC_EDITOR_FIELD(MusicWidgetList, flags, 0x20);

/* A 0x174-byte button (DestructWidget_020129c0) and the 0xE8-byte group in
 * front of an array of them (DestructWidgetList_02011b80). The group keeps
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

/* A 0x14-byte image holder (DestructImageBufferC). LoadScoreBackgroundForTrack
 * copies `size` bytes from `data` into VRAM. */
typedef struct MusicImage {
    unsigned char head[4];
    void *data;                        /* 0x04 */
    unsigned short size;               /* 0x08 */
    unsigned char pad[0x14 - 0xA];
} MusicImage;
MUSIC_EDITOR_FIELD(MusicImage, size, 0x08);

/* An 8-byte sound handle (DestroySoundHandle). */
typedef struct MusicSound {
    unsigned char bytes[8];
} MusicSound;

/* The song generator panel (functions 021f7fc0-021f99f8), the object at
 * NoteEditor 0x2CFB4 (the note editor passes it to
 * ComposeSongWithCurrentSettings). Only the part up to the last field used
 * is declared; the panel takes 0x3594 bytes. Each MusicWidgetList is
 * followed by its widgets. */
typedef struct SongGeneratorPanel {
    unsigned char pad0[8];
    void *parent;                        /* 0x08 DynamicCast to the class at 020c165c before use */
    unsigned char padC[0xD8 - 0xC];
    int paramD8;                         /* 0xD8 SetSongGeneratorParams */
    int paramDC;
    short paramE0;                       /* 0xE0 */
    unsigned short promptE2;             /* 0xE2 passed to SetSelectionPromptLayout */
    unsigned short animBase;             /* 0xE4 last SetSongGeneratorParams argument - 318 */
    unsigned char padE6[2];
    int promptE8;                        /* 0xE8 passed to SetSelectionPromptLayout */
    unsigned char tilemap[0x100 - 0xEC]; /* 0xEC CopyTilemap source (LoadSceneResource) */
    int messageBase;                     /* 0x100 message id of the first prompt; +1 to +3 for the options */
    unsigned char prompt[0x124 - 0x104]; /* 0x104 passed to ConfigurePrompt* */
    unsigned char flags124 : 3;          /* 0x124 */
    unsigned char hideOption : 1;        /*       bit 3 tested by HidePanelIfFlagSet */
    unsigned char flags124_4 : 4;
    unsigned char pad125[0x1DC - 0x125];
    MusicWidgetList list1DC;
    MusicWidget widgets2B4[5];           /* 0x2B4 [2].value picks the step (UpdateSongGeneratorState) */
    MusicWidgetList list9E4;
    MusicWidget widgetsABC[6];           /* 0xABC [3].value is copied to choice350C */
    MusicWidgetList list135C;
    MusicWidget widgets1434[9];          /* 0x1434 [6].value is copied to choice350E */
    MusicWidgetList list2124;
    MusicWidget widgets21FC[6];          /* 0x21FC */
    unsigned char pad2A9C[0x2B74 - 0x2A9C];
    MusicWidgetList list2B74;
    MusicWidget widgets2C4C[6];          /* 0x2C4C */
    unsigned char pad34EC[0x350C - 0x34EC];
    unsigned char choice350C;            /* 0x350C random 0-2, or widgetsABC[3].value */
    unsigned char pad350D;
    unsigned char choice350E;            /* 0x350E random 0-5, or widgets1434[6].value */
} SongGeneratorPanel;
MUSIC_EDITOR_FIELD(SongGeneratorPanel, paramD8, 0xD8);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, animBase, 0xE4);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, promptE8, 0xE8);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, messageBase, 0x100);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, list1DC, 0x1DC);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets2B4[2].value, 0x650);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, list9E4, 0x9E4);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgetsABC[3].value, 0xFC8);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, list135C, 0x135C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets1434[6].value, 0x1D90);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, list2124, 0x2124);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets21FC[1].imageF4, 0x2460);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets21FC[2].callback, 0x2590);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, list2B74, 0x2B74);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, widgets2C4C[5], 0x337C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, choice350C, 0x350C);
MUSIC_EDITOR_FIELD(SongGeneratorPanel, choice350E, 0x350E);

/* The 0xD8-byte menu control at the start of the instrument picker
 * (ConstructMenuControlBase). */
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
 * DestructInstrumentPickerPanel. Each MusicWidgetList is followed by its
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
     * tab sets it to group * 8 (AnimateSoundSlotSelection). Read unsigned. */
    unsigned char instrument;
    /* 0x8275 Same encoding; read by AnimateSelectedSoundSlot and
     * PositionSoundTrackSelection. Its writer is not known yet. */
    unsigned char instrument8275;
    /* 0x8276 Demo phrase enabled: the note editor sets it while its
     * playState is not 1; the constructor sets 1. */
    unsigned char demoPlaying;
    unsigned char pad8277;
    int demoStep;                        /* 0x8278 next step of the 16-step demo phrase; 16 = stopped */
    /* 0x827C Called on base.owner when an instrument (SelectTrackInstrument)
     * or a group tab (SelectInstrumentSlotWithSound) is chosen; both start as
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

/* Values of the edit lock global data_021a2c24 (IsSoundSlotEnabled): any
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
    int stepReached; /* 0x18 */
} MusicTiming;

/* Note editor selection tool. */
enum NoteSelectState {
    NOTE_SELECT_STRETCHING = 1, /* dragging out a selection */
    NOTE_SELECT_SELECTED = 2,
    NOTE_SELECT_MOVING = 3,
    NOTE_SELECT_CLEARED = 4     /* ClearScoreSelection */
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
    MusicCallback callback94;            /* 0x94 cleared by OpenTrackSettingsPrompt */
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
    /* 0x24C8 Palette and texture handles from LoadAndRegisterPaletteFile /
     * LoadAndRegisterTextureFile, freed with FreeHeapLocked, and the files
     * they were loaded from. The texture file is also read as the animation
     * table (GetArrayElement16). */
    int paletteHandle;
    int textureHandle;                   /* 0x24CC */
    void *paletteFile;                   /* 0x24D0 */
    void *textureFile;                   /* 0x24D4 */
    /* 0x24D8 Two more heap blocks, freed with FreeHeapLocked by
     * ReleaseSoundEditorResources_021e47a4. */
    int handles24D8[2];
    int values24E0[2];                   /* 0x24E0 cleared by the constructor */
    /* 0x24E8 Built with ConstructSceneControlBase, freed with
     * ReleaseTileBuffer ([0]-[2]). [0] and [1] are the prompt window
     * frames; [3]/[6] are the melodic score backgrounds, [4]/[7] the rhythm
     * ones (LoadScoreBackgroundForTrack); [11] the tilemap that
     * CopyTilemapRectangle fills for the microphone tool. */
    MusicImage images[13];
    MusicButtonGroup toolGroup;          /* 0x25EC selected: enum NoteTool */
    MusicButton toolButtons[4];          /* 0x26D4 */
    MusicButtonGroup group2CA4;
    MusicButton buttons2D8C[2];
    MusicWidgetList list3074;
    MusicWidget widgets314C[13];         /* 0x314C [9]-[12] are the selection panel buttons */
    MusicWidgetList list43FC;
    MusicWidget widgets44D4[4];
    MusicWidgetList panelList;           /* 0x4A94 */
    /* 0x4B6C Sound panel widgets. [0].held (bit 6 of 0x4B8D) blocks touches
     * on the score grid; [4].image is the track icon. */
    MusicWidget panelWidgets[5];
    MusicWidgetList list529C;
    MusicWidget widgets5374[7];
    MusicWidgetList list5D84;
    MusicWidget widgets5E5C[2];
    MusicWidgetList list613C;
    MusicWidget widgets6214[54];
    MusicWidgetList noteSpriteList;      /* 0xAFB4 x is the score scroll, 120 - firstVisibleStep * 12 */
    MusicWidget noteSprites[4 * MUSIC_STEPS]; /* 0xB08C index step + row * 32 */
    MusicWidgetList beatList;            /* 0x1688C */
    MusicWidget beatWidgets[MUSIC_BEATS];     /* 0x16964 */
    MusicWidgetList list174E4;
    MusicWidget widgets175BC[32];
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
    MusicWidgetList list1F424;
    MusicWidget widgets1F4FC[10];
    MusicWidgetList list2035C;
    MusicWidget widgets20434[8];
    MusicWidgetList list20FB4;
    MusicWidget widgets2108C[8];
    /* 0x21C0C, 0x21CD4 and 0x22B34 Objects like the arrangement scene's
     * listControl: the destructor frees their member at +0x24. */
    unsigned char listControl21C0C[0x21CCC - 0x21C0C];
    MusicSound sound21CCC;
    unsigned char listControl21CD4[0x21D94 - 0x21CD4];
    MusicSound sound21D94;
    MusicWidget widget21D9C;
    MusicWidget widget21F0C;
    MusicWidget widget2207C;
    unsigned char widgets221EC[6][0x18C]; /* DestructWidget_02012968 */
    unsigned char listControl22B34[0x22BF4 - 0x22B34];
    MusicSound sound22BF4;
    unsigned char pad22BFC[0x22C10 - 0x22BFC];
    unsigned char sceneObject[0x23000 - 0x22C10]; /* 0x22C10 DestroySceneObject */
    MusicWidget widget23000;
    unsigned char textPanel[0x2347C - 0x23170];   /* 0x23170 DestructTextPanel */
    MusicSound soundEffects;             /* 0x2347C PlaySoundEffect player */
    MusicSound sound23484;
    MusicSound trackSounds[MUSIC_TRACKS]; /* 0x2348C sound handle per track; the
                                          * destructor frees [0]-[3] as an array */
    MusicInstrumentPicker picker;        /* 0x234B4 picker.track (0x2B724) is set by SelectMusicEditorTrack */
    /* 0x2B740 0 after StopSongPlayback; OpenTrackSettingsPrompt tests for 1
     * or 2. The playback buttons set 0 (stop), 1 (play) and 2. */
    int playState;
    int selectState;                     /* 0x2B744 enum NoteSelectState */
    /* 0x2B748 Tool button that SelectSoundPanelEntry selects again
     * (SelectNodeEntry on toolGroup), probably the tool used before. */
    short savedTool;
    unsigned char pad2B74A[2];
    int firstVisibleStep;                /* 0x2B74C */
    int value2B750;                      /* 0x2B750 cleared by the constructor */
    int drawStep;                        /* 0x2B754 step being drawn, -1 for none */
    MusicWidget *drawSprite;             /* 0x2B758 its sprite */
    int lastTouchedNote;                 /* 0x2B75C */
    /* 0x2B760 While 0, AnimateInstrumentToggleButton plays only the
     * button's press animation (180, 174); otherwise it flips toggle2B761
     * (on: animations 178, 177; off: 179, 176). */
    unsigned char flag2B760;
    unsigned char toggle2B761;
    unsigned char editPending;           /* 0x2B762 set by ShowTrackSelectionControls; RevertPendingScoreEdit then restores backups[3] */
    unsigned char pad2B763;
    int value2B764;                      /* 0x2B764 to 0x2B771: cleared by the constructor */
    signed char flags2B768[2];
    unsigned char pad2B76A[2];
    int pickerValue;                     /* 0x2B76C instrument, volume or pan chosen */
    signed char flags2B770[2];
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
    signed char settingsOpen;            /* 0x2BE68 set by OpenTrackSettingsPrompt */
    unsigned char pad2BE69[3];
    unsigned char object2BE6C[0x2BE78 - 0x2BE6C]; /* GetSpriteTileOffsetForEngine (ClearScoreSelection) */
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
    /* 0x2BF78 ConstructWaveChannel / DestructMicInput / OpenFileOrPanic;
     * StopSoundStreamIfActive and StartSoundStreamIfInactive take it. */
    unsigned char micInput[0x2CFB0 - 0x2BF78];
    signed char value2CFB0;              /* 0x2CFB0 the constructor sets -1 */
    unsigned char pad2CFB1[3];
    /* 0x2CFB4 Freed by DestructSoundTransferPanel; ComposeAndRefreshMusicTrack
     * hands it to ComposeSongWithCurrentSettings. */
    SongGeneratorPanel generator;
    unsigned char generatorRest[0x30544 - 0x2CFB4 - sizeof(SongGeneratorPanel)];
    signed char value30544;              /* 0x30544 cleared by the constructor */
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
MUSIC_EDITOR_FIELD(NoteEditor, list613C, 0x613C);
MUSIC_EDITOR_FIELD(NoteEditor, noteSpriteList.x, 0xAFC8);
MUSIC_EDITOR_FIELD(NoteEditor, noteSprites, 0xB08C);
MUSIC_EDITOR_FIELD(NoteEditor, beatWidgets, 0x16964);
MUSIC_EDITOR_FIELD(NoteEditor, list1AB2C, 0x1AB2C);
MUSIC_EDITOR_FIELD(NoteEditor, drumIcons, 0x1BB3C);
MUSIC_EDITOR_FIELD(NoteEditor, keys, 0x1D034);
MUSIC_EDITOR_FIELD(NoteEditor, list20FB4, 0x20FB4);
MUSIC_EDITOR_FIELD(NoteEditor, listControl21C0C, 0x21C0C);
MUSIC_EDITOR_FIELD(NoteEditor, widget21D9C, 0x21D9C);
MUSIC_EDITOR_FIELD(NoteEditor, widgets221EC, 0x221EC);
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
MUSIC_EDITOR_FIELD(NoteEditor, flag2B760, 0x2B760);
MUSIC_EDITOR_FIELD(NoteEditor, value2B764, 0x2B764);
MUSIC_EDITOR_FIELD(NoteEditor, flags2B768, 0x2B768);
MUSIC_EDITOR_FIELD(NoteEditor, flags2B770, 0x2B770);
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
MUSIC_EDITOR_FIELD(NoteEditor, value2CFB0, 0x2CFB0);
MUSIC_EDITOR_FIELD(NoteEditor, value30544, 0x30544);
MUSIC_EDITOR_FIELD(NoteEditor, generator, 0x2CFB4);
MUSIC_EDITOR_FIELD(NoteEditor, vtable30548, 0x30548);

/* Arrangement scene mode (ArrangementScene.mode). */
enum ArrangementMode {
    ARRANGE_NORMAL = 0,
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
#define ARRANGE_PLAYHEAD 50          /* x/y at 0x12E60 */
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
    MusicCallback callback94;            /* 0x94 cleared by OpenTrackSettingsPrompt */
    unsigned char pad9C[0xEC - 0x9C];
    MusicCallback callbackEC;            /* 0xEC cleared by RestoreScoreScreenGraphics */
    unsigned char padF4[0xC84 - 0xF4];
    /* 0xC84 Part of the scene base class. ShowSoundEditorControls and
     * ResetSoundPromptControls turn its animation on and off. */
    unsigned char object0C84[0xD4C - 0xC84];
    unsigned char padD4C[0x24C8 - 0xD4C];
    /* 0x24C8 Palette and texture handles from LoadAndRegisterPaletteFile /
     * LoadAndRegisterTextureFile, freed with FreeHeapLocked, and the files
     * they were loaded from. The texture file is also read as the animation
     * table (GetArrayElement16). */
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
    MusicWidget widgetsA90C[4];
    MusicWidgetList listAECC;
    MusicWidget widgetsAFA4[6];
    MusicWidgetList listB844;
    MusicWidget widgetsB91C[3];
    MusicWidgetList listBD6C;
    MusicWidget widgetsBE44[2];
    MusicWidgetList listC124;
    MusicWidget widgetsC1FC[3];
    MusicWidgetList listC64C;
    MusicWidget widgetsC724[2];
    MusicWidgetList listCA04;
    MusicWidget widgetsCADC[2];          /* 0xCADC [0] is the undo button (SaveSongUndoSnapshot) */
    MusicWidgetList listCDBC;
    MusicWidget widgetsCE94[16];
    MusicWidgetList widgetList;          /* 0xE594 */
    MusicWidget widgets[ARRANGE_WIDGETS]; /* 0xE66C see ARRANGE_* indexes */
    MusicWidgetList beatMarkList;        /* 0x1312C */
    MusicWidget beatMarks[59];           /* 0x13204 [track * 11 + beat] for 5 tracks; 4 more after */
    MusicWidgetList timeDigitList;       /* 0x186D4 */
    /* 0x187AC Digits m, s, s: [0]-[2] the playback time, [3]-[5] the song
     * length (UpdateSongLengthTimeDigits). Animation 0x185 + digit, 0x18F
     * blank. */
    MusicWidget timeDigits[6];
    MusicWidgetList list1904C;
    MusicWidget widgets19124[13];
    MusicWidgetList list1A3D4;
    MusicWidget widgets1A4AC[8];
    MusicWidgetList list1B02C;
    MusicWidget widgets1B104[8];         /* 0x1B104 [5] moves to the chosen picker option */
    /* 0x1BC84 ConstructListControl; the destructor frees its member at
     * 0x1BCA8 (DestroyMemberAt20). */
    unsigned char listControl[0x1BD44 - 0x1BC84];
    MusicSound sound1BD44;
    unsigned char pad1BD4C[0x1BD60 - 0x1BD4C];
    MusicWidget widget1BD60;
    unsigned char sceneObject[0x1C2C0 - 0x1BED0]; /* 0x1BED0 ConstructSceneTextWidget / DestroySceneObject */
    unsigned char textPanel[0x1C5CC - 0x1C2C0];   /* 0x1C2C0 InitPromptSprite / DestructTextPanel */
    int mode;                            /* 0x1C5CC enum ArrangementMode */
    /* 0x1C5D0 Set by RestoreSoundControlGrid and tested by
     * DragArrangementEndMarker; the constructor sets 0, 0, 1, 0. */
    unsigned char gridFlags[4];
    int sliderX;                         /* 0x1C5D4 tempo slider drag */
    int sliderTouchX;
    int sliderLastX;                     /* 0x1C5DC */
    unsigned char pad1C5E0[0x1C5E4 - 0x1C5E0];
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
    unsigned char pad1C9E0[0x1C9E8 - 0x1C9E0];
    unsigned char undoSong[0x2000];      /* 0x1C9E8 whole-song snapshot (MUSIC_SONG_SIZE used) */
    unsigned char redoSong[0x2000];      /* 0x1E9E8 */
    unsigned char undoAvailable;         /* 0x209E8 read unsigned (SaveSongUndoSnapshot) */
    unsigned char redoAvailable;         /* 0x209E9 */
    unsigned char pad209EA[0x209EC - 0x209EA];
    int pickerTrack;                     /* 0x209EC 0-3 melodic, 4 rhythm */
    int pickerKind;                      /* 0x209F0 enum ArrangementPicker */
    /* 0x209F4 Value chosen in each picker; the constructor starts them at
     * 0, 3 and 2. SelectSoundSlotPromptValue stores the pan and writes it to
     * pan[track] of every pattern (SetSoundSlotSelection). */
    int pickerInstrument;
    int pickerVolume;                    /* 0x209F8 */
    int pickerPan;                       /* 0x209FC */
    signed char savedInstrument[MUSIC_PATTERNS]; /* 0x20A00 compared when a picker closes */
    signed char savedVolume[MUSIC_PATTERNS];     /* 0x20A18 */
    signed char savedPan[MUSIC_PATTERNS];        /* 0x20A30 */
    unsigned char dragStartTempo;        /* 0x20A48 tempo index when a tempo drag starts (a byte: BeginSoundControlEdit) */
    unsigned char pad20A49[0x20A64 - 0x20A49];
    unsigned char pickerSong[MUSIC_SONG_SIZE]; /* 0x20A64 song copy taken when a picker opens */
    unsigned char pickerSongSaved;       /* 0x2244B set by BeginSoundControlEdit with the pickerSong copy */
    unsigned char pad2244C[0x22455 - 0x2244C];
    unsigned char barDragAllowed;        /* 0x22455 */
    unsigned char barDragActive;
    unsigned char endDragActive;         /* 0x22457 */
    signed char flags22458[2];           /* 0x22458 the constructor sets 1, 0; RestoreSoundControlGrid tests [0] */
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
MUSIC_EDITOR_FIELD(ArrangementScene, listCDBC, 0xCDBC);
MUSIC_EDITOR_FIELD(ArrangementScene, widgetList, 0xE594);
MUSIC_EDITOR_FIELD(ArrangementScene, widgets, 0xE66C);
MUSIC_EDITOR_FIELD(ArrangementScene, widgets[ARRANGE_END_MARKER], 0x108EC);
MUSIC_EDITOR_FIELD(ArrangementScene, widgets[ARRANGE_PLAYHEAD].x, 0x12E60);
MUSIC_EDITOR_FIELD(ArrangementScene, beatMarks, 0x13204);
MUSIC_EDITOR_FIELD(ArrangementScene, timeDigits[0].image, 0x18874);
MUSIC_EDITOR_FIELD(ArrangementScene, timeDigits[3].image, 0x18CC4);
MUSIC_EDITOR_FIELD(ArrangementScene, list1904C, 0x1904C);
MUSIC_EDITOR_FIELD(ArrangementScene, list1B02C, 0x1B02C);
MUSIC_EDITOR_FIELD(ArrangementScene, listControl, 0x1BC84);
MUSIC_EDITOR_FIELD(ArrangementScene, widget1BD60, 0x1BD60);
MUSIC_EDITOR_FIELD(ArrangementScene, textPanel, 0x1C2C0);
MUSIC_EDITOR_FIELD(ArrangementScene, mode, 0x1C5CC);
MUSIC_EDITOR_FIELD(ArrangementScene, gridFlags, 0x1C5D0);
MUSIC_EDITOR_FIELD(ArrangementScene, sliderX, 0x1C5D4);
MUSIC_EDITOR_FIELD(ArrangementScene, timing, 0x1C5E4);
MUSIC_EDITOR_FIELD(ArrangementScene, timing.bpm, 0x1C5EC);
MUSIC_EDITOR_FIELD(ArrangementScene, timing.position, 0x1C5F8);
MUSIC_EDITOR_FIELD(ArrangementScene, shownTime, 0x1C600);
MUSIC_EDITOR_FIELD(ArrangementScene, grabX, 0x1C618);
MUSIC_EDITOR_FIELD(ArrangementScene, beatMasks, 0x1C620);
MUSIC_EDITOR_FIELD(ArrangementScene, undoSong, 0x1C9E8);
MUSIC_EDITOR_FIELD(ArrangementScene, undoAvailable, 0x209E8);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerTrack, 0x209EC);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerInstrument, 0x209F4);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerPan, 0x209FC);
MUSIC_EDITOR_FIELD(ArrangementScene, savedInstrument, 0x20A00);
MUSIC_EDITOR_FIELD(ArrangementScene, savedPan, 0x20A30);
MUSIC_EDITOR_FIELD(ArrangementScene, dragStartTempo, 0x20A48);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerSong, 0x20A64);
MUSIC_EDITOR_FIELD(ArrangementScene, pickerSongSaved, 0x2244B);
MUSIC_EDITOR_FIELD(ArrangementScene, barDragAllowed, 0x22455);
MUSIC_EDITOR_FIELD(ArrangementScene, flags22458, 0x22458);
MUSIC_EDITOR_FIELD(ArrangementScene, vtable2245C, 0x2245C);

#endif
