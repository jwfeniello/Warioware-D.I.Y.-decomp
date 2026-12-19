/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateNoteEditorFrame ov018_021e14a4_usa_Function
#define gMusicEditTrack target_021a2c48
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTouchHistoryEntry target_02005950
#define gKeyInput target_020c975c
#define gTouchInput target_020c97d8
#define ClampInt_021de4e0 target_021de4e0
#define SelectMusicEditorTrack target_021eb670
#define InitTempoTiming target_020346e8
#define ClearMotion target_0200d814
#define PushShownMotionKeyframe target_0200d75c
#define PushAnimationChangeKeyframe target_0200d730
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditorMode target_020c0b57
#define gNoCallback target_020bfc00
#define gNoteEditorCallbacks target_02207820
#define StartAnimatedSoundNotes target_021ec0dc
#define FillCanvas target_01ff8398
#define DrawDashedCanvasRectangle target_02013820
#define QueueTileLayerUpload target_020168f8
#define ConfigureScoreWindow target_021ea214
#define ScrollScorePageRight target_021e9080
#define ScrollScorePageLeft target_021e919c
#define SeekTempoTiming target_02034728
#define UpdatePlayheadSprites target_021eb160
#define SelectSoundPanelEntry_021e50c4 target_021e50c4
#define ShowMessageBarText target_02039324
#define GetMessageString target_0200c3cc
#define ShowTimedBarText target_0203956c
#define CopyTilemapRectangle target_0200906c
#define NNS_SndPlayerSetVolume target_0208c368
#define GetSungNote target_02018490
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshPatternOverview target_021eac94
#define PlayMelodicTrackNote target_021eb994
#define PlayDrumTrackNote target_021ebb68
#define StopSoundPlayer target_02005be0
#define UpdateMicPitchLevel target_02018410
#define DrawNextMessageGlyph target_02039198
#define UpdatePromptPaletteCycle target_020378f8
#define ResetEditorIdleTimer target_02039d3c
#define CountDownIdleTimer target_02039d1c
#define IncrementCounter target_02039d4c
#define gLid target_021a2b3c
#define gEditLock target_021a2c24
#define gMusicEditOption target_021a2c40
#define gMusicEditTempo target_020c0b60
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define gRandom target_01ffe200
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
#include "wwdiy/music.h"

struct Pair {
  u32 a;
  u32 b;
};
struct Obj;
typedef void (*VFunc)(Obj *, s32);
struct Obj {
  VFunc *vt;
};

extern "C" {
void StartAnimatedSoundNotes(void *);
void SetControlVisibility(void *, int);
void FillCanvas(void *, int);
void DrawDashedCanvasRectangle(void *, s32, s32, s32, s32, int, int, s32 *);
void QueueTileLayerUpload(void *);
void ConfigureScoreWindow(void *);
void PlaySoundEffect(void *, int);
void ScrollScorePageRight(void *);
void ScrollScorePageLeft(void *);
void ClampInt_021de4e0(s32 *, int, int);
void SelectMusicEditorTrack(void *, s32);
void SetSpriteAnimationIndex(void *, int);
void SeekTempoTiming(void *, s32);
void UpdatePlayheadSprites(void *);
void InitTempoTiming(void *, int);
void SetEntryAnimation(void *, int, int);
void ClearMotion(void *);
void PushShownMotionKeyframe(void *, int, int, int, int, int);
void SelectSoundPanelEntry_021e50c4(void *, void *);
void ShowMessageBarText(void *, int);
int GetMessageString(void *, int);
void ShowTimedBarText(void *, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void NNS_SndPlayerSetVolume(void *, int);
int GetSungNote(void *, int);
int RandomRangeInclusive_01ff80b4(void *, int, int);
void RefreshScoreNoteSprites(void *);
void RefreshPatternOverview(void *);
void PlayMelodicTrackNote(void *, int, int, int, int, int);
void PlayDrumTrackNote(void *, int, int, int, int);
void PushAnimationChangeKeyframe(void *, int, int);
u16 *GetTouchHistoryEntry(void *, int);
void StopSoundPlayer(void *, int);
void UpdateMicPitchLevel(void *);
void DrawNextMessageGlyph(void *);
void UpdatePromptPaletteCycle(void *, int, s32);
void ResetEditorIdleTimer(void *);
int CountDownIdleTimer(void *);
void IncrementCounter(void *, int);

extern u8 gLid[];
extern s32 gEditLock;
extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */
extern s32 gMusicEditOption;
extern MusicSong *gMusicEditSong;
extern s32 gMusicEditPatternIndex;
extern u8 *target_021a2c4c;
extern s32 gMusicEditTempo;
extern u8 gMusicEditorMode;
extern u8 gKeyInput[];
extern u8 gScreens[];
extern Pair gNoCallback;
extern u8 gNoteEditorCallbacks[];
extern u8 target_0219f010[];
extern u8 gBgLayers[];
extern u8 gMessageBank[];
extern u8 gRandom[];
extern u8 gTouchInput[];
}

#define W(o) (*(s32 *)(editor + (o)))
#define H(o) (*(s16 *)(editor + (o)))
#define B(o) (*(u8 *)(editor + (o)))
#define SB(o) (*(s8 *)(editor + (o)))
#define G(o) (*(s32 *)(gScreens + (o)))
#define VB(o) (*(s32 *)(editor + ((s32 *)*(u8 **)editor)[-3] + (o)))
#define MODE() H(0x26c2)      /* 3: notes come from the microphone */
#define TIMING (editor + 0x2be4c) /* tempo timing state (InitTempoTiming) */
/* Step being played, from TIMING; negative during the count-in of mode 3,
 * MUSIC_STEPS at the end of the pattern. */
#define STEP() W(0x2be58)
#define STEP_REACHED B(0x2be64) /* set when playback reached a new step */
#define VOLUME() SB(0x2b768)  /* 0-12, changed by the delta at 0x2b769 */
#define PAGE W(0x2b74c)        /* score page, 0-16 */
/* notes[track][step] and drums[row][step] of the pattern being edited, as
 * bytes addressed from the start of the song. The retail code computes the
 * addresses in this order; the member forms
 * (gMusicEditSong->patterns[gMusicEditPatternIndex].notes[track][step])
 * compile differently. */
#define EDIT_BYTE(offset) (((u8 *)gMusicEditSong + gMusicEditPatternIndex * sizeof(MusicPattern))[offset])
#define EDIT_NOTE(track, step) EDIT_BYTE((track) * MUSIC_STEPS + (step) + MUSIC_SONG_PATTERNS_OFFSET)
#define EDIT_DRUM(row, step)     EDIT_BYTE((row) * MUSIC_STEPS + (step) + MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_DRUMS_OFFSET)
#define SET_ORIGIN()                              \
  do {                                            \
    *(u32 *)(editor + 0x94) = gNoCallback.a;    \
    *(u32 *)(editor + 0x98) = gNoCallback.b;    \
  } while (0)
#define PICK(a, b, c) (MODE() == 3 ? (a) : (gMusicEditOption == 1 ? (b) : (c)))

/* Per-frame update of the pattern editor. Applies volume changes, scrolls
 * the score page or changes track from the d-pad, and while a pattern plays
 * handles each new step: the count-in sounds of mode 3, recording a note
 * from the microphone pitch into the current track in mode 3 (or clearing
 * the step), and playing and flashing the notes and rhythm hits of the step.
 * Then runs per-frame helpers and counters. */
extern "C" void UpdateNoteEditorFrame(u8 *editor) {
  if ((gLid[5] & 2) && gEditLock != 3 && !(B(0x58) & 0x80) &&
      gMusicEditTrack != 4 && MODE() != 3 && !(B(0x21cf4) & 0x80) && !(B(0x21c2d) & 0x40) &&
      !(B(0x21cf5) & 0x40) && !(B(0x4b8d) & 0x40) && !(B(0x21dbc) & 8)) {
    StartAnimatedSoundNotes(editor);
  }

  s8 delta = SB(0x2b769);
  u32 pressed = gKeyInput[0x78] ? *(u32 *)gKeyInput : 0;
  u32 held = gKeyInput[0x78] ? *(u32 *)(gKeyInput + 8) : 0;
  if (delta != 0) {
    s8 old = VOLUME();
    VOLUME() = old + delta;
    if (VOLUME() < 0) {
      VOLUME() = 0;
    }
    if (VOLUME() > 12) {
      VOLUME() = 12;
    }
    if (VOLUME() == old) {
      SB(0x2b769) = 0;
    }
    if (MODE() == 2) {
      G(0x12c) = VOLUME();
    } else {
      G(0x124) = VOLUME();
      G(0x128) = 16 - VOLUME();
    }
    G(0x254) = VOLUME();
  }

  G(0xc4) = PAGE * 12;
  W(0x2b764) = W(0x2b764) + VB(0x1c);
  if (W(0x2b764) >= 0x1e000) {
    W(0x2b764) = W(0x2b764) - 0x1e000;
  }
  if (W(0x2b758) != 0) {
    SetControlVisibility(*(void **)(editor + 0x2b758), W(0x2b764) <= 0xa000);
  }

  s32 phase = W(0x2b744);
  if (phase == 1 || phase == 2 || phase == 3) {
    s32 speed = VB(0x18) >> 12;
    FillCanvas(editor + 0x2be78, 0);
    DrawDashedCanvasRectangle(editor + 0x2be78, W(0x2bf00) + W(0x2bf10) + 1, W(0x2bf04) + W(0x2bf14),
                    W(0x2bf08) - 1 + W(0x2bf10), W(0x2bf0c) - 1 + W(0x2bf14), 1, 12, &speed);
    QueueTileLayerUpload(editor + 0x2be6c);
    ConfigureScoreWindow(editor);
  }

  if (!(B(0x58) & 0x80) && !(B(0x3094) & 0x80) && W(0x2b754) == -1 && MODE() != 3 &&
      !(B(0x4b8d) & 0x40)) {
    int dx = 0;
    int dy = 0;
    if ((held & 0x10) || (held & 1)) {
      dx++;
    }
    if ((held & 0x20) || (held & 0x800)) {
      dx--;
    }
    if ((held & 0x40) || (held & 0x400)) {
      dy--;
    }
    if ((held & 0x80) || (held & 2)) {
      dy++;
    }
    if (dx == 1) {
      SET_ORIGIN();
      if (PAGE < 16) {
        PlaySoundEffect(editor + 0x2347c, 0x50);
        ScrollScorePageRight(editor);
      }
    }
    if (dx == -1) {
      SET_ORIGIN();
      if (PAGE > 0) {
        PlaySoundEffect(editor + 0x2347c, 0x50);
        ScrollScorePageLeft(editor);
      }
    }
    if (W(0x2b774) == 0 || gMusicEditTrack != 4) {
      if (dy == -1) {
        s32 page = gMusicEditTrack - 1;
        ClampInt_021de4e0(&page, 0, 4 - W(0x2b774));
        SelectMusicEditorTrack(editor, page);
        SetSpriteAnimationIndex(editor + 0x4f14, 0x110);
      }
      if (dy == 1) {
        s32 page = gMusicEditTrack + 1;
        ClampInt_021de4e0(&page, 0, 4 - W(0x2b774));
        SelectMusicEditorTrack(editor, page);
        SetSpriteAnimationIndex(editor + 0x4f14, 0x110);
      }
    }
    if (pressed & 0x4c2) {
      SetSpriteAnimationIndex(editor + 0x4f14, 0x111);
    } else {
      SetSpriteAnimationIndex(editor + 0x4f14, 0x110);
    }
  }

  if (W(0x2b740) == 1) {
    SeekTempoTiming(TIMING, VB(0x1c));
    UpdatePlayheadSprites(editor);
    if (STEP_REACHED != 0) {
      if (STEP() == MUSIC_STEPS) {
        InitTempoTiming(TIMING, 0);
        SetEntryAnimation(editor + 0x64f4, 0, PICK(6, 3, 0) + 1);
        SetEntryAnimation(editor + 0x6664, 0, PICK(6, 3, 0));
        SetControlVisibility(editor + 0x6664, 1);
        H(0x6678) = H(0x6508);
        H(0x667a) = H(0x650a);
        ClearMotion(editor + 0x6688);
        PushShownMotionKeyframe(editor + 0x6688, 0, -1, 0, 0, 1);
        PushShownMotionKeyframe(editor + 0x6688, 0x5a, -1, 0x48, 0, 0);
        if (MODE() == 3) {
          SelectSoundPanelEntry_021e50c4(editor, editor + 0x342c);
          ShowMessageBarText(editor, 0);
          ShowTimedBarText(editor, GetMessageString(gMessageBank, 0x130062), 0);
        }
      } else {
        if (MODE() == 3) {
          if (STEP() == -4) {
            SetControlVisibility(editor + 0x1a84c, 0);
          }
          if (STEP() == 0) {
            CopyTilemapRectangle(gBgLayers, 3, 1, 0x18, 0x13, editor + 0x25d8, 3, 1);
            SetControlVisibility(editor + 0x1a774, 0);
            SetControlVisibility(editor + 0x1ab2c, 1);
            for (int i = 0; i < 2; i++) {
              for (int j = 0; j < 3; j++) {
                u8 *e = editor + i * 0x4a4 + j * 0x18c;
                s16 flags = i == 0 ? 0x10 : 0x20;
                *(s32 *)(e + 0x2235c) = ((j - 1) * 0x1c + 0x7c) << 12;
                *(s32 *)(e + 0x22360) = i == 0 ? 0x5c000 : 0x11c000;
                *(s32 *)(e + 0x2236c) = ((j << 11) - 0x800) << 12;
                *(s32 *)(e + 0x22370) = ((1 - j) * -3) << 12;
                *(s32 *)(e + 0x22374) = ((j << 2) - 4) << 12;
                *(s32 *)(e + 0x22364) = 0x8000;
                *(s32 *)(e + 0x22368) = 0x200;
                SetControlVisibility(e + 0x221ec, 1);
                *(s16 *)(e + 0x22358) = flags | 8;
                *(s32 *)(editor + 0x94) = *(s32 *)(gNoteEditorCallbacks + 0x278);
                *(s32 *)(editor + 0x98) = *(s32 *)(gNoteEditorCallbacks + 0x27c) - 0x70;
              }
            }
          }
        }
        s32 st = STEP();
        if (st % 4 == 0) {
          if (MODE() == 3) {
            if (st != -20) {
              PlaySoundEffect(editor + 0x2347c, 0x49);
              NNS_SndPlayerSetVolume(editor + 0x2347c, 0x10);
            }
            if (STEP() == -4) {
              PlaySoundEffect(editor + 0x2347c, 0x48);
            }
            if (STEP() == -8) {
              PlaySoundEffect(editor + 0x2347c, 0x47);
            }
            if (STEP() == -12) {
              PlaySoundEffect(editor + 0x2347c, 0x46);
            }
            if (STEP() == -16) {
              PlaySoundEffect(editor + 0x2347c, 0x45);
            }
          } else {
            s32 q = st / 4;
            if (q >= 0 && q < 8) {
              SetEntryAnimation(editor + 0x16964 + q * 0x170, 0, 1);
            }
          }
        }

        if (STEP() >= 0) {
          for (int k = 0; k < 5; k++) {
            SetControlVisibility(editor + 0x6214 + (k + 0x2c) * 0x170, 0);
          }
          if (MODE() == 3 && gMusicEditTrack != 4) {
            s32 pick = GetSungNote(editor + 0x2bf78, 8);
            if (pick != 0) {
              pick -= 0x2b; /* to a note slot 0-24 */
              ClampInt_021de4e0(&pick, 0, 0x18);
              s32 cur = STEP();
              if (cur != 0 && pick == SB(0x2cfb0) &&
                  (!(B(0x2cf54) & 4) || B(0x2cf4c) == 0)) {
                EDIT_NOTE(gMusicEditTrack, cur) = (u8)MUSIC_NO_NOTE;
              } else {
                EDIT_NOTE(gMusicEditTrack, cur) = pick;
                B(0x2cfb0) = pick;
                SetEntryAnimation(editor + 0x1ad74, 0, 1);
                s32 s = STEP();
                int r = RandomRangeInclusive_01ff80b4(gRandom, 0, 1);
                SetEntryAnimation(editor + 0x1ac04 + (s % 8 + 2) * 0x170, 1, r);
              }
            } else {
              B(0x2cfb0) = 0xff;
              EDIT_NOTE(gMusicEditTrack, STEP()) = (u8)MUSIC_NO_NOTE;
            }
            RefreshScoreNoteSprites(editor);
            RefreshPatternOverview(editor);
          }
        }

        if (STEP() >= 0) {
          int any = 0;
          for (int i = 0; i < 4; i++) {
            if (MODE() == 3 && gMusicEditTrack == i) {
              continue;
            }
            if (gMusicEditorMode != 0 && B(0x2be68) == 0 && gMusicEditTrack != i) {
              continue;
            }
            u8 *icon = editor + 0x6214 + (i + 0x2c) * 0x170;
            SetControlVisibility(icon, 0);
            s8 v = (s8)EDIT_NOTE(i, STEP());
            if (v == MUSIC_NO_NOTE) {
              continue;
            }
            any = 1;
            if (W(0x22c00) == 0 && target_0219f010[0xd0] != 0) {
              PlayMelodicTrackNote(editor, i + 0xb, i, v, 1, 0);
            }
            *(s16 *)(editor + i * 0x170 + 0xa168) = STEP() * 6 + 0x23;
            SetControlVisibility(icon, 1);
            SetEntryAnimation(icon, 0, 1);
            if (gMusicEditTrack == i) {
              SetSpriteAnimationIndex(editor + 0xb08c + STEP() * 0x170 + 0xc8,
                              (s16)(gMusicEditTrack * 2 + 0x32));
            }
          }
          if (gMusicEditorMode == 0 || B(0x2be68) != 0 || gMusicEditTrack == 4) {
            for (int i = 0; i < 4; i++) {
              s8 v = (s8)EDIT_DRUM(i, STEP());
              if (v == MUSIC_NO_NOTE) {
                continue;
              }
              any = 1;
              if (W(0x22c00) == 0 && target_0219f010[0xd0] != 0) {
                PlayDrumTrackNote(editor, 0xf, v, 1, 0);
              }
              H(0xa728) = STEP() * 6 + 0x23;
              SetControlVisibility(editor + 0xa714, 1);
              SetEntryAnimation(editor + 0xa714, 0, 1);
              if (gMusicEditTrack == 4) {
                SetSpriteAnimationIndex(editor + 0xb08c + (STEP() + i * 32) * 0x170 + 0xc8, (s16)(v + 0x98));
              }
            }
          }
          if (any) {
            s16 label = PICK(0x96, 0x93, 0x90);
            SetEntryAnimation(editor + 0x64f4, 0, PICK(6, 3, 0) + 2);
            ClearMotion(editor + 0x6518);
            PushAnimationChangeKeyframe(editor + 0x6518, 0, -1);
            PushAnimationChangeKeyframe(editor + 0x6518, 9, label);
          }
        }
      }
    }
  }

  if (MODE() == 1) {
    u16 x = GetTouchHistoryEntry(gTouchInput, 12)[0];
    if (GetTouchHistoryEntry(gTouchInput, 0)[0] == x) {
      u16 y = GetTouchHistoryEntry(gTouchInput, 12)[1];
      if (GetTouchHistoryEntry(gTouchInput, 0)[1] == y) {
        StopSoundPlayer(editor + 0x23484, 0);
      }
    }
  }
  Obj *child = (Obj *)(editor + 0x38);
  child->vt[3](child, VB(0x1c));
  UpdateMicPitchLevel(editor + 0x2bf78);
  DrawNextMessageGlyph(editor);
  UpdatePromptPaletteCycle(editor, 0x20, VB(0x1c));
  if (MODE() == 3) {
    ResetEditorIdleTimer(editor);
  }
  if (target_021a2c4c != 0 && CountDownIdleTimer(editor) != 0) {
    u8 *q = target_021a2c4c;
    if (*(u32 *)(q + 4) < 0x34bc0) {
      *(u32 *)(q + 4) = *(u32 *)(q + 4) + 1;
    }
  }
  IncrementCounter(editor, gMusicEditTempo != -1);
}
