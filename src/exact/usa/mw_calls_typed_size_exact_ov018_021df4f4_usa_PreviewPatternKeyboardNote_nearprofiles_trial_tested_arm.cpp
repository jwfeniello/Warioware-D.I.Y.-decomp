/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviewInstrumentKeyNote ov018_021df4f4_usa_PreviewPatternKeyboardNote_v0
#define SetEntryAnimation target_02011960
#define PlayInstrumentPatternPreview target_021de4fc
#define PlayDrumPatternPreview target_021de614
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
/* The classes at 020c0544 and 020c0588 (RTTI): the key arrives as the
 * first and is cast to the second for SetEntryAnimation. */
class Rtti_020c0544 { public: virtual ~Rtti_020c0544(); };
class Rtti_020c0588 { public: virtual ~Rtti_020c0588(); };
/* A MusicWidget seen through its virtual function table; slot 11 reports
 * whether the key is still sounding (probably), and the key's note is the
 * widget's value (0xBC). */
struct Key {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual int IsBusy();
    u8 pad[184];
    u8 note;
    u8 rest[368 - 189];
};
extern "C" {
void SetEntryAnimation(Rtti_020c0588 *, int, int);
void PlayInstrumentPatternPreview(MusicSong *, int, int, int, int, MusicSound *, int, int, int);
void PlayDrumPatternPreview(MusicSong *, int, int, int, MusicSound *, int, int);
}

#define PREVIEW_TEMPO MUSIC_TEMPO_DEFAULT /* 120 BPM */
#define PREVIEW_PLAYER 16

/* Plays the note of a pressed keyboard key in the picker (melodic tracks:
 * the instrument's note, at full volume; rhythm: the drum) and stops the
 * demo phrase. For a melodic track nothing plays while another of the keys
 * widgets458[30]-[34] is busy. */
extern "C" void PreviewInstrumentKeyNote(MusicInstrumentPicker *picker, Rtti_020c0544 *keyObject)
{
    Key *key = (Key *)keyObject;
    SetEntryAnimation(dynamic_cast<Rtti_020c0588 *>(keyObject), 0, 1);
    int track = picker->track;
    if (track != MUSIC_RHYTHM_TRACK) {
        for (int i = 30; i <= 34; ++i) {
            Key *other = (Key *)&picker->widgets458[i];
            if (other != key && other->IsBusy())
                return;
        }
        track = picker->track;
        PlayInstrumentPatternPreview(picker->song, picker->pattern, track, PREVIEW_TEMPO, key->note,
                                     &picker->sounds[track], PREVIEW_PLAYER, 1, 0);
    } else {
        PlayDrumPatternPreview(picker->song, picker->pattern, PREVIEW_TEMPO, key->note,
                                             &picker->sounds[track], PREVIEW_PLAYER, 1);
    }
    picker->demoStep = PICKER_DEMO_STEPS;
}
