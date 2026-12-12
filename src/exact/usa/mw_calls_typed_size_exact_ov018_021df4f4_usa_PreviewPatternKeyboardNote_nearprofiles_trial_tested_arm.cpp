/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviewInstrumentKeyNote ov018_021df4f4_usa_PreviewPatternKeyboardNote_v0
#define SetEntryAnimation target_02011960
#define PlayInstrumentPatternPreview target_021de4fc
#define UpdateMusicTrackPanAndPitch_021de614 target_021de614
/* NAMES END */
typedef unsigned char u8;
class Rtti_020c0544 { public: virtual ~Rtti_020c0544(); };
class Rtti_020c0588 { public: virtual ~Rtti_020c0588(); };
struct Key {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual int IsBusy();
    u8 pad[184];
    u8 note;
    u8 rest[368 - 189];
};
struct Slot { u8 b[8]; };
struct Scene {
    u8 pad0[0x458];
    Key keys[35];
    u8 pad1[0x8240 - 0x458 - 35 * 368];
    Slot slots[5];
    u8 *ctx;
    int arg;
    int track;
    int pad2;
    int timer;
};
extern "C" {
void SetEntryAnimation(Rtti_020c0588 *, int, int);
void PlayInstrumentPatternPreview(u8 *, int, int, int, int, Slot *, int, int, int);
void UpdateMusicTrackPanAndPitch_021de614(u8 *, int, int, int, Slot *, int, int);
}

extern "C" void PreviewInstrumentKeyNote(Scene *s, Rtti_020c0544 *keyObj)
{
    Key *key = (Key *)keyObj;
    SetEntryAnimation(dynamic_cast<Rtti_020c0588 *>(keyObj), 0, 1);
    int track = s->track;
    if (track != 4) {
        for (int i = 30; i <= 34; ++i) {
            Key *other = &s->keys[i];
            if (other != key && other->IsBusy())
                return;
        }
        track = s->track;
        PlayInstrumentPatternPreview(s->ctx, s->arg, track, 6, key->note, &s->slots[track], 16, 1, 0);
    } else {
        UpdateMusicTrackPanAndPitch_021de614(s->ctx, s->arg, 6, key->note, &s->slots[track], 16, 1);
    }
    s->timer = 16;
}
