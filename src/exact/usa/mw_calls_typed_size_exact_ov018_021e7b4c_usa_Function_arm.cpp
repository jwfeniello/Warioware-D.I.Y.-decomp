/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScoreGridNoteTouch_021e7b4c ov018_021e7b4c_usa_Function
#define gMusicEditTrack target_021a2c48
#define UpdateSoundPanelSelectionFlag target_021eb4fc
#define _s32_div_f target_020b3f68
#define ClampInt_021de4e0 target_021de4e0
#define ApplySpriteOnce target_02005bbc
#define CopyTrackSettingsFromEditor target_021e973c
#define DrawScoreGridTiles target_021ea40c
#define StartWidgetMotionDefault target_0200d75c
#define PlaySoundEffect target_02005ba4
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define IsSoundSlotEnabled target_021ec084
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e6d90 target_021e6d90
#define UpdateAnimationTimer target_0200d814
#define SetBarSpriteAndPosition target_021eb22c
#define PlayMelodicTrackNote target_021eb994
#define StopSoundHandle_02005be0 target_02005be0
#define FindAvailableSoundNoteRow target_021ec028
#define SwapBytes target_021e81bc
#define PlayDrumTrackNote target_021ebb68
#define RemoveDuplicateDrumNotes target_021eb550
#define RevertPendingScoreEdit target_021e9fbc
#define StartPanelScrollTracks target_021e01e4
#define PositionScrollWidget_021e9894 target_021e9894
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define RefreshScoreNoteSprites target_021ea7ec
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef int s32;

#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" int IsSoundSlotEnabled(void *);
extern "C" void CopyTrackSettingsFromEditor(void *);
extern "C" u16 *GetTouchHistoryEntry(void *, int);
extern "C" int GetTouchYRelative_021e6d90(void *, int);
extern "C" int _s32_div_f(int, int);
extern "C" void ClampInt_021de4e0(int *, int, int);
extern "C" void DrawScoreGridTiles(void *);
extern "C" void UpdateSoundPanelSelectionFlag(void *);
extern "C" void UpdateAnimationTimer(void *);
extern "C" void StartWidgetMotionDefault(void *, int, int, int, int, int);
extern "C" void SetBarSpriteAndPosition(void *, int);
extern "C" void PlayMelodicTrackNote(void *, int, int, int, int, int);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void ApplySpriteOnce(void *, int);
extern "C" void StopSoundHandle_02005be0(void *, int);
extern "C" int FindAvailableSoundNoteRow(void *, int, int);
extern "C" void SwapBytes(u8 *, u8 *);
extern "C" void PlayDrumTrackNote(void *, int, int, int, int);
extern "C" void RemoveDuplicateDrumNotes(void *, int);
extern "C" void RevertPendingScoreEdit(void *);
extern "C" void StartPanelScrollTracks(void *);
extern "C" void PositionScrollWidget_021e9894(void *);
extern "C" void UpdateNoteSelectionHighlight_021eaf3c(void *);
extern "C" void RefreshScoreNoteSprites(void *);
extern "C" void target_021eac94(void *);
extern "C" u8 target_020c97d8[];
extern "C" int gMusicEditTrack;
struct Grid { s8 a[4][32]; s8 b[4][32]; };
struct GridX { s8 a[4][32]; s8 b[4][32]; u8 rest[0x114 - 0x100]; };
struct Rec { u8 pad[7]; Grid grid; u8 rest[0x114 - 0x107]; };
extern "C" Rec *gMusicEditSong;
extern "C" int gMusicEditPatternIndex;

struct Sub24 { u8 b[0x10]; };
struct Entry {
  u8 pad0[0x16];
  s16 y;
  u8 pad18[0xc];
  Sub24 anim;
  u8 rest[0x170 - 0x34];
};
struct Big {
  u8 pad0[0x26c2];
  s16 mode;
  u8 pad26c4[0x4b8d - 0x26c4];
  u8 f0 : 6;
  u8 busy : 1;
  u8 f7 : 1;
  u8 pad4b8e[0xb08c - 0x4b8e];
  Entry ents[0x100];
  u8 pad2208c[0x2347c - (0xb08c + 0x100 * 0x170)];
  u8 sndA[8];
  u8 sndB[8];
  u8 pad2348c[0x2b744 - 0x2348c];
  s32 st;
  s32 pad748;
  s32 col0;
  s32 pad750;
  s32 cur;
  Entry *curEnt;
  s32 pad75c[2];
  s32 f764;
  u8 f768;
  u8 f769;
  u8 pad76a[6];
  u8 f770;
  u8 f771;
  u8 pad772[2];
  s32 f774;
  u8 pad778[0x2bef8 - 0x2b778];
  s32 px;
  s32 py;
  s32 x0;
  s32 y0;
  s32 x1;
  s32 y1;
  s32 f10;
  s32 f14;
  s32 f18;
};

#define REC() (&gMusicEditSong[gMusicEditPatternIndex])
#define BASE() ((u8 *)REC())

extern "C" void HandleScoreGridNoteTouch_021e7b4c(Big *S, u8 *p) {
  if (IsSoundSlotEnabled(S) != 0)
    return;
  if (S->busy || S->f771 != 0)
    return;
  S->f771 = 1;
  if (S->mode == 0)
    CopyTrackSettingsFromEditor(S);
  int id = p[0x1e];
  int py = I16(p, 0x10);
  u16 *hp = GetTouchHistoryEntry(target_020c97d8, id);
  int x = (s16)(*hp - py);
  int y = GetTouchYRelative_021e6d90(p, id);
  int b;
  int a;
  int c;
  int d;
  a = _s32_div_f(x + 0x60, 0xc);
  ClampInt_021de4e0(&a, 0, 0xf);
  b = a;
  int r7 = S->col0 + a;
  ClampInt_021de4e0(&b, 0, 0x1f);
  if (gMusicEditTrack != 4) {
    c = _s32_div_f(0x4a - y, 6);
    ClampInt_021de4e0(&c, 0, 0x18);
    int mode = S->mode;
    int old = REC()->grid.a[gMusicEditTrack][r7];
    int r8 = c;
    switch (mode) {
    case 0:
      S->cur = r7;
      DrawScoreGridTiles(S);
      UpdateSoundPanelSelectionFlag(S);
      REC()->grid.a[gMusicEditTrack][S->cur] = r8;
      S->curEnt = &S->ents[S->cur];
      S->curEnt->y = -r8 * 6 + 0x48;
      if (old != -1) {
        UpdateAnimationTimer(&S->curEnt->anim);
        StartWidgetMotionDefault(&S->curEnt->anim, 0, -1, 0, (s16)((r8 - old) * 6), 4);
        StartWidgetMotionDefault(&S->curEnt->anim, 8, -1, 0, 0, 0);
      }
      SetBarSpriteAndPosition(S, r8);
      PlayMelodicTrackNote(S, 0xb, gMusicEditTrack, r8, 0, 0);
      break;
    case 1:
      if (r8 == old) {
        PlaySoundEffect(S->sndA, 0x57);
        if (S->f770 == 0) {
          CopyTrackSettingsFromEditor(S);
          S->f770 = 1;
        }
        REC()->grid.a[gMusicEditTrack][r7] = -1;
      }
      ApplySpriteOnce(S->sndB, 0x56);
      break;
    case 2:
      break;
    }
  } else {
    d = _s32_div_f(0x4e - y, 0xb);
    ClampInt_021de4e0(&d, 0, 0xd);
    int sb = d;
    int r = FindAvailableSoundNoteRow(S, r7, sb);
    switch (S->mode) {
    case 0:
      if (r == -1) {
        S->cur = -1;
        return;
      }
      GridX *g = &((GridX *)&gMusicEditSong->grid)[gMusicEditPatternIndex];
      SwapBytes((u8 *)&g->b[r][r7], (u8 *)&g->b[0][r7]);
      S->cur = r7;
      DrawScoreGridTiles(S);
      UpdateSoundPanelSelectionFlag(S);
      REC()->grid.b[0][S->cur] = sb;
      S->curEnt = &S->ents[S->cur];
      S->curEnt->y = -sb * 0xb + 0x48;
      PlayDrumTrackNote(S, 0xf, sb, 0, 0);
      S->f764 = 0;
      break;
    case 1:
      int found = 0;
      for (int i = 0; i < 4; i++) {
        if (sb != -1 && sb == ((Rec *)(BASE() + r7))->grid.b[i][0]) {
          if (S->f770 == 0) {
            CopyTrackSettingsFromEditor(S);
            S->f770 = 1;
          }
          ((Rec *)(BASE() + r7))->grid.b[i][0] = -1;
          found = 1;
        }
      }
      if (found) {
        PlaySoundEffect(S->sndA, 0x57);
        RemoveDuplicateDrumNotes(S, r7);
      }
      ApplySpriteOnce(S->sndB, 0x56);
      break;
    }
  }
  if (S->mode == 2) {
    UpdateSoundPanelSelectionFlag(S);
    switch (S->st) {
    case 1:
    case 3:
      break;
    case 2: {
      int x0 = S->x0;
      int y0 = S->y0;
      int x1 = S->x1;
      int y1 = S->y1;
      int cx = x + 0x60;
      int cy = y + 0x4c;
      if (cx >= x0 && cx <= x1 && cy >= y0 && cy <= y1) {
        S->px = x;
        S->py = y;
        S->st = 3;
        ApplySpriteOnce(S->sndB, 0x32);
      } else {
        RevertPendingScoreEdit(S);
        UpdateSoundPanelSelectionFlag(S);
        S->f774 = 0;
        StartPanelScrollTracks(S);
      }
      break;
    }
    default: {
      S->f769 = 1;
      S->f18 = gMusicEditTrack;
      S->st = 1;
      S->px = x;
      S->py = y;
      int v = _s32_div_f(S->px + 0x60, 0xc);
      int t = v * 0xc;
      S->x0 = t;
      S->x1 = t + 0xc;
      S->y0 = 0;
      S->y1 = 0x98;
      S->f10 = 0;
      S->f14 = 0;
      PositionScrollWidget_021e9894(S);
      DrawScoreGridTiles(S);
      UpdateSoundPanelSelectionFlag(S);
      UpdateNoteSelectionHighlight_021eaf3c(S);
      StopSoundHandle_02005be0(S->sndB, 0);
      ApplySpriteOnce(S->sndB, 0x2f);
      break;
    }
    }
  }
  RefreshScoreNoteSprites(S);
  target_021eac94(S);
}
