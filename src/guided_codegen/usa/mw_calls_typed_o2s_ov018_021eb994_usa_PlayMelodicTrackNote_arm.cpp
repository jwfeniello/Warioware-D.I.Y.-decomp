/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMelodicTrackNote ov018_021eb994_usa_PlayMelodicTrackNote
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define gMusicEditTrack target_021a2c48
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}
extern "C" {
extern int target_020c0b60;
extern const u8 target_021fb128[], target_021fb13c[];
extern const signed char target_021fb120[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short),
    SetSpriteAnimationIndex(u8 *, short);
}
extern "C" int _s32_div_f(int, int);

struct W {
  u8 head[200], image[168];
};

extern "C" void PlayMelodicTrackNote(u8 *s, int seq,
                                                        int track, int note,
                                                        u8 animate, u8 solo) {
  int inst = ((gMusicEditPatternIndex * 276 + gMusicEditSong) + track)[273];
  NNS_SndArcPlayerStartSeqArcEx(s + 0x2348c + track * 8, seq, -1, -1, inst / 8,
                  (inst % 8) * 25 + note);
  if (solo) {
    NNS_SndPlayerSetVolume(s + 0x2348c + track * 8, 127);
    SndPlayerSetTrackPan(s + 0x2348c + track * 8, 65535, 0);
  } else {
    int i = ((gMusicEditPatternIndex * 276 + gMusicEditSong) + track)[263];
    int vol = *(short *)(s + 0x26c2) == 3 ? (unsigned)target_021fb128[i] >> 1
                                          : target_021fb128[i];
    NNS_SndPlayerSetVolume(s + 0x2348c + track * 8, vol);
    SndPlayerSetTrackPan(s + 0x2348c + track * 8, 65535,
                    target_021fb120[((gMusicEditPatternIndex * 276 + gMusicEditSong) +
                                     track)[268]]);
  }
  int t = target_020c0b60;
  if (t == -1)
    t = 6;
  NNS_SndPlayerSetTempoRatio(s + 0x2348c + track * 8,
                  _s32_div_f((t * 10 + 60) << 8, 120));
  if (animate)
    SetSpriteAnimationIndex(((W *)(s + 0x1d034))[note].image,
                    target_021fb13c[note] * 2 + 249);
}
