#include "wwdiy/music_editor.h"

typedef unsigned char u8;
typedef unsigned short u16;

/* The scene as the receiver of its callbacks: its control base, at 0x38. */
struct SceneHead {
    u8 pad[0x38];
};
struct SceneControlBase {
    u8 entry;
};
struct SongScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (SongScene::*SongStep)();

extern "C" {
char *GetMessageString(u8 *bank, int message);
void SetPromptLayout(ArrangementScene *, short x, short y, short width, u16 height, short textX, short textY,
                     u16 textWidth, u16 textHeight, void *tilemaps, char *text, u16, int, u8, int, short, short);
void ShowPromptPairSecondLit(ArrangementScene *, void *control, ControlStep onFirst, ControlStep onSecond,
                       ControlStep onOpen, ControlStep confirm);
void ShowMessageBarText(ArrangementScene *, char *);
void ShowTimedBarText(ArrangementScene *, char *, int);
void ResetInstrumentPickerSprites(MusicInstrumentPicker *);
void UploadDrumPreviewTiles(MusicInstrumentPicker *);
void MI_CpuCopy8(const void *from, void *to, unsigned bytes);
void SetSongTrackInstrument(ArrangementScene *, u8 track, u8 instrument);
void SetSongTrackVolume(ArrangementScene *, u8 track, u8 volume);
void SetSongTrackPan(ArrangementScene *, u8 track, u8 pan);
void SetSpriteAnimationIndex(u8 *image, short animation);
void SetSpriteAnimationIfChanged(u8 *image, int animation);
void SetControlVisibility(MusicWidget *, u8 visible);
void PlaceDisplayObject(MusicWidget *, short x, short y);
void MoveDisplayObjectTo(MusicWidget *, short x, short y, u16 frames, u8 curve);
void SlideHelpTextIn(ArrangementScene *);

extern u8 gMessageBank[];
extern u8 gArrangementCallbacks[]; /* SongStep[] */
extern MusicSong *gMusicSong;
extern const ArrangementLayout gSongSettingsLayout[], gVolumePickerLayout[], gPanPickerLayout[];
}

/* The entries of gArrangementCallbacks that the three pages install: the two
 * answers, and what runs when the page opens and closes. */
enum ArrangementCallback {
    ARRANGE_CB_VOLUME_OPEN = 17,         /* HideNarrowSlotWidgetsA */
    ARRANGE_CB_VOLUME_NO = 37,           /* ApplyFirstSoundPatternAndPrompt */
    ARRANGE_CB_VOLUME_OK = 38,           /* CloseArrangementVolumePicker */
    ARRANGE_CB_INSTRUMENT_NO = 41,       /* RefreshSoundPatternPrompt */
    ARRANGE_CB_INSTRUMENT_OK = 42,       /* CloseArrangementInstrumentPicker */
    ARRANGE_CB_PAN_CLOSED = 67,          /* ShowNarrowSlotWidgetsB */
    ARRANGE_CB_PAN_OPEN = 69,            /* HideNarrowSlotWidgetsB */
    ARRANGE_CB_PAN_NO = 72,              /* ApplySecondSoundPatternAndPrompt */
    ARRANGE_CB_PAN_OK = 74,              /* CloseArrangementPanPicker */
    ARRANGE_CB_VOLUME_CLOSED = 76,       /* ShowNarrowSlotWidgetsA */
    ARRANGE_CB_INSTRUMENT_CLOSED = 84,   /* ShowWideSlotWidgetsB */
    ARRANGE_CB_INSTRUMENT_OPEN = 85      /* DrawArrangementInstrumentFrame */
};
#define ARRANGE_STEP(index) static_cast<ControlStep>(((SongStep *)gArrangementCallbacks)[index])

/* Messages. The names of the drum kits follow those of the 48 instruments. */
#define MESSAGE_TITLE_BALANCE 0x160005
#define MESSAGE_TITLE_RHYTHM_SET 0x160006
#define MESSAGE_TITLE_INSTRUMENT 0x16000a
#define MESSAGE_TITLE_VOLUME 0x16000b
#define MESSAGE_PANS 0x130001            /* "-Balance: Way Left-..." */
#define MESSAGE_INSTRUMENTS 0x130008     /* "-Instrument Group 1: Piano-..." */
#define MESSAGE_VOLUMES 0x13004e         /* "-Volume: Silent-..." */
#define INSTRUMENTS 48

/* A track's setting in a pattern, read as an unsigned byte. The original adds
 * the track before the field's offset, which the member form
 * (patterns[i].volume[track]) doesn't do. instrument[4] is the drum kit. */
#define FIELD_OFFSET(field) ((unsigned)&((MusicPattern *)0)->field)
#define TRACK_SETTING(song, pattern, field)                                                        \
    ((u8 *)&(song)->patterns[pattern] + scene->pickerTrack)[FIELD_OFFSET(field)]
/* gMusicSong, read again each time. */
#define CURRENT_SONG (*(MusicSong *volatile *)&gMusicSong)

#define ANIM_MARKER_OFF 174  /* the track marker, widgetsCE94[10] */
#define ANIM_MARKER_TRACK 176

/* Animations of the pan picker's figure, panPicker[7]. Each is a pair: the
 * first faces left, the second right. AnimateArrangementPanFigure walks it to
 * the chosen option. */
enum PanFigureAnimation {
    FIGURE_IDLE = 98,
    FIGURE_IDLE_PLAYING = 100,           /* while the song plays */
    FIGURE_WALK = 102,
    FIGURE_WALK_PLAYING = 104
};

#pragma always_inline on
/* Copies the song, so that the picker can be cancelled. */
static inline void SaveSong(ArrangementScene *scene) {
    scene->pickerSongSaved = 1;
    MI_CpuCopy8(gMusicSong, scene->pickerSong, sizeof(MusicSong));
}

/* Puts the marker next to the track that is being changed. */
static inline void MarkTrack(ArrangementScene *scene) {
    scene->gridFlags[0] = 1;
    if (scene->gridFlags[2] != 0) {
        SetSpriteAnimationIndex(scene->widgetsCE94[10].image, ANIM_MARKER_TRACK);
        scene->widgetsCE94[10].y = scene->pickerTrack * 20 + 70;
    } else {
        SetSpriteAnimationIndex(scene->widgetsCE94[10].image, ANIM_MARKER_OFF);
        scene->widgetsCE94[10].y = 110;
    }
}

/* Opens the page for one setting (pickerKind) of a track (pickerTrack):
 * instrument or drum kit, volume, or balance. It shows the value that the
 * pattern of the next step has, keeps that setting of every pattern
 * (savedInstrument, savedVolume, savedPan) and a copy of the song, and gives
 * the value to the whole song. Finally the page's two buttons slide in where
 * the song option was. */
extern "C" void OpenTrackSettingPicker(ArrangementScene *scene)
{
    int pattern = (scene->timing.step + 1) / MUSIC_STEPS;

    switch (scene->pickerKind) {
    case PICKER_INSTRUMENT: {
        MusicInstrumentPicker *picker = &scene->picker;
        int title = MESSAGE_TITLE_INSTRUMENT;
        if (scene->pickerTrack == MUSIC_RHYTHM_TRACK)
            title = MESSAGE_TITLE_RHYTHM_SET;
        int extra = !(scene->pickerTrack == MUSIC_RHYTHM_TRACK) ? 4 : 6;
        SetPromptLayout(scene, 1, 0, 30, 21, 7, 1, 18, 2, scene->images, GetMessageString(gMessageBank, title),
                        0x220, extra, 1, 2, 11, 12);
        ShowPromptPairSecondLit(scene, picker, ARRANGE_STEP(ARRANGE_CB_INSTRUMENT_OK),
                          ARRANGE_STEP(ARRANGE_CB_INSTRUMENT_NO), ARRANGE_STEP(ARRANGE_CB_INSTRUMENT_OPEN),
                          ARRANGE_STEP(ARRANGE_CB_INSTRUMENT_CLOSED));
        u8 instrument = TRACK_SETTING(gMusicSong, pattern, instrument);
        ShowMessageBarText(scene, GetMessageString(gMessageBank, MESSAGE_INSTRUMENTS + instrument
                                                   + (scene->pickerTrack == MUSIC_RHYTHM_TRACK ? INSTRUMENTS : 0)));
        scene->picker.pattern = pattern;
        scene->picker.track = scene->pickerTrack;
        scene->picker.instrument = instrument;
        ResetInstrumentPickerSprites(&scene->picker);
        if (scene->pickerTrack == MUSIC_RHYTHM_TRACK)
            UploadDrumPreviewTiles(&scene->picker);
        for (int i = 0; i < (u8)gMusicSong->pattern_slots; i++)
            scene->savedInstrument[i] = TRACK_SETTING(CURRENT_SONG, i, instrument);
        SaveSong(scene);
        SetSongTrackInstrument(scene, scene->pickerTrack, instrument);
        MarkTrack(scene);
        if (scene->flags22458[1] == 0)
            SlideHelpTextIn(scene);
        break;
    }
    case PICKER_VOLUME:
        SetPromptLayout(scene, 6, 4, 20, 16, 8, 6, 16, 2, scene->images,
                        GetMessageString(gMessageBank, MESSAGE_TITLE_VOLUME), 0x220, 0, 1, 2, 11, 12);
        ShowPromptPairSecondLit(scene, &scene->volumePickerList, ARRANGE_STEP(ARRANGE_CB_VOLUME_OK),
                          ARRANGE_STEP(ARRANGE_CB_VOLUME_NO), ARRANGE_STEP(ARRANGE_CB_VOLUME_OPEN),
                          ARRANGE_STEP(ARRANGE_CB_VOLUME_CLOSED));
        scene->pickerVolume = TRACK_SETTING(gMusicSong, pattern, volume);
        ShowTimedBarText(scene, GetMessageString(gMessageBank, MESSAGE_VOLUMES + scene->pickerVolume), 0);
        PlaceDisplayObject(&scene->volumePicker[5], gVolumePickerLayout[scene->pickerVolume].x,
                           gVolumePickerLayout[scene->pickerVolume].y);
        SetSpriteAnimationIndex(scene->volumePicker[6].image, scene->pickerVolume + 106);
        if (scene->pickerVolume != 0) {
            SetSpriteAnimationIndex(scene->volumePicker[7].image, scene->pickerVolume + 110);
            SetControlVisibility(&scene->volumePicker[7], 1);
        } else {
            SetControlVisibility(&scene->volumePicker[7], 0);
        }
        for (int i = 0; i < (u8)gMusicSong->pattern_slots; i++)
            scene->savedVolume[i] = TRACK_SETTING(CURRENT_SONG, i, volume);
        SaveSong(scene);
        SetSongTrackVolume(scene, scene->pickerTrack, scene->pickerVolume);
        MarkTrack(scene);
        break;
    case PICKER_PAN:
        SetPromptLayout(scene, 6, 4, 20, 16, 8, 6, 16, 2, scene->images,
                        GetMessageString(gMessageBank, MESSAGE_TITLE_BALANCE), 0x220, 0, 1, 2, 11, 12);
        ShowPromptPairSecondLit(scene, &scene->panPickerList, ARRANGE_STEP(ARRANGE_CB_PAN_OK),
                          ARRANGE_STEP(ARRANGE_CB_PAN_NO), ARRANGE_STEP(ARRANGE_CB_PAN_OPEN),
                          ARRANGE_STEP(ARRANGE_CB_PAN_CLOSED));
        scene->pickerPan = TRACK_SETTING(gMusicSong, pattern, pan);
        ShowTimedBarText(scene, GetMessageString(gMessageBank, MESSAGE_PANS + scene->pickerPan), 0);
        PlaceDisplayObject(&scene->panPicker[5], gPanPickerLayout[scene->pickerPan].x,
                           gPanPickerLayout[scene->pickerPan].y);
        scene->panPicker[7].x = scene->panPicker[scene->pickerPan].x;
        if (scene->mode == ARRANGE_PLAYING) {
            switch (scene->panPicker[7].animation) {
            case FIGURE_IDLE:
            case FIGURE_WALK:
            case FIGURE_WALK_PLAYING:
                SetSpriteAnimationIfChanged(scene->panPicker[7].image, FIGURE_IDLE_PLAYING);
                break;
            case FIGURE_IDLE + 1:
            case FIGURE_WALK + 1:
            case FIGURE_WALK_PLAYING + 1:
                SetSpriteAnimationIfChanged(scene->panPicker[7].image, FIGURE_IDLE_PLAYING + 1);
                break;
            }
        } else {
            switch (scene->panPicker[7].animation) {
            case FIGURE_IDLE_PLAYING:
            case FIGURE_WALK:
            case FIGURE_WALK_PLAYING:
                SetSpriteAnimationIfChanged(scene->panPicker[7].image, FIGURE_IDLE);
                break;
            case FIGURE_IDLE_PLAYING + 1:
            case FIGURE_WALK + 1:
            case FIGURE_WALK_PLAYING + 1:
                SetSpriteAnimationIfChanged(scene->panPicker[7].image, FIGURE_IDLE + 1);
                break;
            }
        }
        for (int i = 0; i < (u8)gMusicSong->pattern_slots; i++)
            scene->savedPan[i] = TRACK_SETTING(CURRENT_SONG, i, pan);
        SaveSong(scene);
        SetSongTrackPan(scene, scene->pickerTrack, scene->pickerPan);
        MarkTrack(scene);
        break;
    }

    short y = gSongSettingsLayout[1].y, x = gSongSettingsLayout[1].x;
    MoveDisplayObjectTo(&scene->widgetsA90C[2], x, y, 8, 4);
    MoveDisplayObjectTo(&scene->songSettings[1], x, y + 32, 8, 4);
    scene->gridFlags[1] = 0;
}
