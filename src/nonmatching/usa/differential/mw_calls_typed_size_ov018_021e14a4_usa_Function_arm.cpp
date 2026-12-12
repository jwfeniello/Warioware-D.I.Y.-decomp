/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gMusicEditTrack target_021a2c48
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTouchHistoryEntry target_02005950
#define ClampInt_021de4e0 target_021de4e0
#define SelectMusicEditorTrack target_021eb670
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotionDefault target_0200d75c
#define StartAnimationSimple target_0200d730
#define StartAnimatedSoundNotes target_021ec0dc
#define FillBufferRange target_01ff8398
#define DrawDashedCanvasRectangle target_02013820
#define GetSpriteTileOffsetForEngine target_020168f8
#define ConfigureScoreTouchRegion target_021ea214
#define ScrollScorePageRight target_021e9080
#define ScrollScorePageLeft target_021e919c
#define ComputeMusicPlaybackPosition target_02034728
#define UpdatePlayheadSprites target_021eb160
#define InitTempoTiming target_020346e8
#define SelectSoundPanelEntry_021e50c4 target_021e50c4
#define SetWidgetValueAndAnimate target_02039324
#define GetMessageString target_0200c3cc
#define AnimatePromptText target_0203956c
#define CopyTilemapRectangle target_0200906c
#define NNS_SndPlayerSetVolume target_0208c368
#define GetSampledValueByte target_02018490
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define RefreshScoreNoteSprites target_021ea7ec
#define PlayMelodicTrackNote target_021eb994
#define PlayDrumTrackNote target_021ebb68
#define StopSoundHandle_02005be0 target_02005be0
#define UpdateMicPitchLevel target_02018410
#define DrawNextMessageGlyph target_02039198
#define UpdatePaletteScrollAnimation target_020378f8
#define ResetEditorIdleTimer target_02039d3c
#define DecrementCounter_02039d1c target_02039d1c
#define IncrementCounter target_02039d4c
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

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
void FillBufferRange(void *, int);
void DrawDashedCanvasRectangle(void *, s32, s32, s32, s32, int, int, s32 *);
void GetSpriteTileOffsetForEngine(void *);
void ConfigureScoreTouchRegion(void *);
void PlaySoundEffect(void *, int);
void ScrollScorePageRight(void *);
void ScrollScorePageLeft(void *);
void ClampInt_021de4e0(s32 *, int, int);
void SelectMusicEditorTrack(void *, s32);
void SetSpriteAnimationIndex(void *, int);
void ComputeMusicPlaybackPosition(void *, s32);
void UpdatePlayheadSprites(void *);
void InitTempoTiming(void *, int);
void SetEntryAnimation(void *, int, int);
void UpdateAnimationTimer(void *);
void StartWidgetMotionDefault(void *, int, int, int, int, int);
void SelectSoundPanelEntry_021e50c4(void *, void *);
void SetWidgetValueAndAnimate(void *, int);
int GetMessageString(void *, int);
void AnimatePromptText(void *, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void NNS_SndPlayerSetVolume(void *, int);
int GetSampledValueByte(void *, int);
int RandomRangeInclusive_01ff80b4(void *, int, int);
void RefreshScoreNoteSprites(void *);
void target_021eac94(void *);
void PlayMelodicTrackNote(void *, int, int, int, int, int);
void PlayDrumTrackNote(void *, int, int, int, int);
void StartAnimationSimple(void *, int, int);
u16 *GetTouchHistoryEntry(void *, int);
void StopSoundHandle_02005be0(void *, int);
void UpdateMicPitchLevel(void *);
void DrawNextMessageGlyph(void *);
void UpdatePaletteScrollAnimation(void *, int, s32);
void ResetEditorIdleTimer(void *);
int DecrementCounter_02039d1c(void *);
void IncrementCounter(void *, int);

extern u8 target_021a2b3c[];
extern s32 target_021a2c24;
extern s32 gMusicEditTrack;
extern s32 target_021a2c40;
extern u8 *gMusicEditSong;
extern s32 gMusicEditPatternIndex;
extern u8 *target_021a2c4c;
extern s32 target_020c0b60;
extern u8 target_020c0b57;
extern u8 target_020c975c[];
extern u8 target_020c94f4[];
extern Pair target_020bfc00;
extern u8 target_02207820[];
extern u8 target_0219f010[];
extern u8 target_021a0ad0[];
extern u8 gMessageBank[];
extern u8 target_01ffe200[];
extern u8 target_020c97d8[];
}

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(s16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define SB(o) (*(s8 *)(self + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define VB(o) (*(s32 *)(self + ((s32 *)*(u8 **)self)[-3] + (o)))
#define MODE() H(0x26c2)
#define STATE() W(0x2be58)
#define VOLUME() SB(0x2b768)
#define SLOTS() (gMusicEditSong + gMusicEditPatternIndex * 0x114)
#define SET_ORIGIN()                              \
  do {                                            \
    *(u32 *)(self + 0x94) = target_020bfc00.a;    \
    *(u32 *)(self + 0x98) = target_020bfc00.b;    \
  } while (0)
#define PICK(a, b, c) (MODE() == 3 ? (a) : (target_021a2c40 == 1 ? (b) : (c)))

extern "C" void ov018_021e14a4_usa_Function(u8 *self) {
  if ((target_021a2b3c[5] & 2) && target_021a2c24 != 3 && !(B(0x58) & 0x80) &&
      gMusicEditTrack != 4 && MODE() != 3 && !(B(0x21cf4) & 0x80) && !(B(0x21c2d) & 0x40) &&
      !(B(0x21cf5) & 0x40) && !(B(0x4b8d) & 0x40) && !(B(0x21dbc) & 8)) {
    StartAnimatedSoundNotes(self);
  }

  s8 delta = SB(0x2b769);
  u32 pressed = target_020c975c[0x78] ? *(u32 *)target_020c975c : 0;
  u32 held = target_020c975c[0x78] ? *(u32 *)(target_020c975c + 8) : 0;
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

  G(0xc4) = W(0x2b74c) * 12;
  W(0x2b764) = W(0x2b764) + VB(0x1c);
  if (W(0x2b764) >= 0x1e000) {
    W(0x2b764) = W(0x2b764) - 0x1e000;
  }
  if (W(0x2b758) != 0) {
    SetControlVisibility(*(void **)(self + 0x2b758), W(0x2b764) <= 0xa000);
  }

  s32 phase = W(0x2b744);
  if (phase == 1 || phase == 2 || phase == 3) {
    s32 speed = VB(0x18) >> 12;
    FillBufferRange(self + 0x2be78, 0);
    DrawDashedCanvasRectangle(self + 0x2be78, W(0x2bf00) + W(0x2bf10) + 1, W(0x2bf04) + W(0x2bf14),
                    W(0x2bf08) - 1 + W(0x2bf10), W(0x2bf0c) - 1 + W(0x2bf14), 1, 12, &speed);
    GetSpriteTileOffsetForEngine(self + 0x2be6c);
    ConfigureScoreTouchRegion(self);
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
      if (W(0x2b74c) < 16) {
        PlaySoundEffect(self + 0x2347c, 0x50);
        ScrollScorePageRight(self);
      }
    }
    if (dx == -1) {
      SET_ORIGIN();
      if (W(0x2b74c) > 0) {
        PlaySoundEffect(self + 0x2347c, 0x50);
        ScrollScorePageLeft(self);
      }
    }
    if (W(0x2b774) == 0 || gMusicEditTrack != 4) {
      if (dy == -1) {
        s32 page = gMusicEditTrack - 1;
        ClampInt_021de4e0(&page, 0, 4 - W(0x2b774));
        SelectMusicEditorTrack(self, page);
        SetSpriteAnimationIndex(self + 0x4f14, 0x110);
      }
      if (dy == 1) {
        s32 page = gMusicEditTrack + 1;
        ClampInt_021de4e0(&page, 0, 4 - W(0x2b774));
        SelectMusicEditorTrack(self, page);
        SetSpriteAnimationIndex(self + 0x4f14, 0x110);
      }
    }
    if (pressed & 0x4c2) {
      SetSpriteAnimationIndex(self + 0x4f14, 0x111);
    } else {
      SetSpriteAnimationIndex(self + 0x4f14, 0x110);
    }
  }

  if (W(0x2b740) == 1) {
    ComputeMusicPlaybackPosition(self + 0x2be4c, VB(0x1c));
    UpdatePlayheadSprites(self);
    if (B(0x2be64) != 0) {
      if (STATE() == 0x20) {
        InitTempoTiming(self + 0x2be4c, 0);
        SetEntryAnimation(self + 0x64f4, 0, PICK(6, 3, 0) + 1);
        SetEntryAnimation(self + 0x6664, 0, PICK(6, 3, 0));
        SetControlVisibility(self + 0x6664, 1);
        H(0x6678) = H(0x6508);
        H(0x667a) = H(0x650a);
        UpdateAnimationTimer(self + 0x6688);
        StartWidgetMotionDefault(self + 0x6688, 0, -1, 0, 0, 1);
        StartWidgetMotionDefault(self + 0x6688, 0x5a, -1, 0x48, 0, 0);
        if (MODE() == 3) {
          SelectSoundPanelEntry_021e50c4(self, self + 0x342c);
          SetWidgetValueAndAnimate(self, 0);
          AnimatePromptText(self, GetMessageString(gMessageBank, 0x130062), 0);
        }
      } else {
        if (MODE() == 3) {
          if (STATE() == -4) {
            SetControlVisibility(self + 0x1a84c, 0);
          }
          if (STATE() == 0) {
            CopyTilemapRectangle(target_021a0ad0, 3, 1, 0x18, 0x13, self + 0x25d8, 3, 1);
            SetControlVisibility(self + 0x1a774, 0);
            SetControlVisibility(self + 0x1ab2c, 1);
            for (int i = 0; i < 2; i++) {
              for (int j = 0; j < 3; j++) {
                u8 *e = self + i * 0x4a4 + j * 0x18c;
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
                *(s32 *)(self + 0x94) = *(s32 *)(target_02207820 + 0x278);
                *(s32 *)(self + 0x98) = *(s32 *)(target_02207820 + 0x27c) - 0x70;
              }
            }
          }
        }
        s32 st = STATE();
        if (st % 4 == 0) {
          if (MODE() == 3) {
            if (st != -20) {
              PlaySoundEffect(self + 0x2347c, 0x49);
              NNS_SndPlayerSetVolume(self + 0x2347c, 0x10);
            }
            if (STATE() == -4) {
              PlaySoundEffect(self + 0x2347c, 0x48);
            }
            if (STATE() == -8) {
              PlaySoundEffect(self + 0x2347c, 0x47);
            }
            if (STATE() == -12) {
              PlaySoundEffect(self + 0x2347c, 0x46);
            }
            if (STATE() == -16) {
              PlaySoundEffect(self + 0x2347c, 0x45);
            }
          } else {
            s32 q = st / 4;
            if (q >= 0 && q < 8) {
              SetEntryAnimation(self + 0x16964 + q * 0x170, 0, 1);
            }
          }
        }

        if (STATE() >= 0) {
          for (int k = 0; k < 5; k++) {
            SetControlVisibility(self + 0x6214 + (k + 0x2c) * 0x170, 0);
          }
          if (MODE() == 3 && gMusicEditTrack != 4) {
            s32 pick = GetSampledValueByte(self + 0x2bf78, 8);
            if (pick != 0) {
              pick -= 0x2b;
              ClampInt_021de4e0(&pick, 0, 0x18);
              s32 cur = STATE();
              if (cur != 0 && pick == SB(0x2cfb0) &&
                  (!(B(0x2cf54) & 4) || B(0x2cf4c) == 0)) {
                SLOTS()[gMusicEditTrack * 32 + cur + 7] = 0xff;
              } else {
                SLOTS()[gMusicEditTrack * 32 + cur + 7] = pick;
                B(0x2cfb0) = pick;
                SetEntryAnimation(self + 0x1ad74, 0, 1);
                s32 s = STATE();
                int r = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 1);
                SetEntryAnimation(self + 0x1ac04 + (s % 8 + 2) * 0x170, 1, r);
              }
            } else {
              B(0x2cfb0) = 0xff;
              SLOTS()[gMusicEditTrack * 32 + STATE() + 7] = 0xff;
            }
            RefreshScoreNoteSprites(self);
            target_021eac94(self);
          }
        }

        if (STATE() >= 0) {
          int any = 0;
          for (int i = 0; i < 4; i++) {
            if (MODE() == 3 && gMusicEditTrack == i) {
              continue;
            }
            if (target_020c0b57 != 0 && B(0x2be68) == 0 && gMusicEditTrack != i) {
              continue;
            }
            u8 *icon = self + 0x6214 + (i + 0x2c) * 0x170;
            SetControlVisibility(icon, 0);
            s8 v = (s8)SLOTS()[i * 32 + STATE() + 7];
            if (v == -1) {
              continue;
            }
            any = 1;
            if (W(0x22c00) == 0 && target_0219f010[0xd0] != 0) {
              PlayMelodicTrackNote(self, i + 0xb, i, v, 1, 0);
            }
            *(s16 *)(self + i * 0x170 + 0xa168) = STATE() * 6 + 0x23;
            SetControlVisibility(icon, 1);
            SetEntryAnimation(icon, 0, 1);
            if (gMusicEditTrack == i) {
              SetSpriteAnimationIndex(self + 0xb08c + STATE() * 0x170 + 0xc8,
                              (s16)(gMusicEditTrack * 2 + 0x32));
            }
          }
          if (target_020c0b57 == 0 || B(0x2be68) != 0 || gMusicEditTrack == 4) {
            for (int i = 0; i < 4; i++) {
              s8 v = (s8)SLOTS()[i * 32 + STATE() + 0x87];
              if (v == -1) {
                continue;
              }
              any = 1;
              if (W(0x22c00) == 0 && target_0219f010[0xd0] != 0) {
                PlayDrumTrackNote(self, 0xf, v, 1, 0);
              }
              H(0xa728) = STATE() * 6 + 0x23;
              SetControlVisibility(self + 0xa714, 1);
              SetEntryAnimation(self + 0xa714, 0, 1);
              if (gMusicEditTrack == 4) {
                SetSpriteAnimationIndex(self + 0xb08c + (STATE() + i * 32) * 0x170 + 0xc8, (s16)(v + 0x98));
              }
            }
          }
          if (any) {
            s16 label = PICK(0x96, 0x93, 0x90);
            SetEntryAnimation(self + 0x64f4, 0, PICK(6, 3, 0) + 2);
            UpdateAnimationTimer(self + 0x6518);
            StartAnimationSimple(self + 0x6518, 0, -1);
            StartAnimationSimple(self + 0x6518, 9, label);
          }
        }
      }
    }
  }

  if (MODE() == 1) {
    u16 x = GetTouchHistoryEntry(target_020c97d8, 12)[0];
    if (GetTouchHistoryEntry(target_020c97d8, 0)[0] == x) {
      u16 y = GetTouchHistoryEntry(target_020c97d8, 12)[1];
      if (GetTouchHistoryEntry(target_020c97d8, 0)[1] == y) {
        StopSoundHandle_02005be0(self + 0x23484, 0);
      }
    }
  }
  Obj *child = (Obj *)(self + 0x38);
  child->vt[3](child, VB(0x1c));
  UpdateMicPitchLevel(self + 0x2bf78);
  DrawNextMessageGlyph(self);
  UpdatePaletteScrollAnimation(self, 0x20, VB(0x1c));
  if (MODE() == 3) {
    ResetEditorIdleTimer(self);
  }
  if (target_021a2c4c != 0 && DecrementCounter_02039d1c(self) != 0) {
    u8 *q = target_021a2c4c;
    if (*(u32 *)(q + 4) < 0x34bc0) {
      *(u32 *)(q + 4) = *(u32 *)(q + 4) + 1;
    }
  }
  IncrementCounter(self, target_020c0b60 != -1);
}
