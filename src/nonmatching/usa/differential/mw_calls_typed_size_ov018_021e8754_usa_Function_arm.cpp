/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define _s32_div_f target_020b3f68
#define ClampInt_021de4e0 target_021de4e0
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define DrawScoreGridTiles target_021ea40c
#define ResetEditorIdleTimer target_02039d3c
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshDrumColumnNotes target_021ea6a8
#define ApplySpriteOnce target_02005bbc
#define gMusicEditTrack target_021a2c48
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e6d90 target_021e6d90
#define PlayMelodicTrackNote target_021eb994
#define PlayDrumTrackNote target_021ebb68
#define SetBarSpriteAndPosition target_021eb22c
#define FindAvailableSoundNoteRow target_021ec028
#define SwapBytes target_021e81bc
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define ShowTrackSelectionControls target_021ea1b8
#define PasteSelectedNotes target_021e9dac
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Self;

extern "C" {
extern u8 target_020c97d8[];
extern int gMusicEditTrack;
struct Song { u8 head[7]; s8 grid[8][32]; u8 tail[0x114 - 7 - 256]; };
extern Song *gMusicEditSong;
extern int gMusicEditPatternIndex;
unsigned short *GetTouchHistoryEntry(void *, int);
int GetTouchYRelative_021e6d90(u8 *, int);
int _s32_div_f(int, int);
void ClampInt_021de4e0(int *, int, int);
void UpdateAnimationTimer(u8 *);
void StartWidgetMotionDefault(u8 *, int, int, int, int, int);
void PlayMelodicTrackNote(Self *, int, int, int, int, int);
void PlayDrumTrackNote(Self *, int, int, int, int);
void RefreshScoreNoteSprites(Self *);
void SetBarSpriteAndPosition(Self *, int);
int FindAvailableSoundNoteRow(Self *, int);
void SwapBytes(u8 *, u8 *);
void RefreshDrumColumnNotes(Self *, int);
void target_021eac94(Self *);
void DrawScoreGridTiles(Self *);
void ResetEditorIdleTimer(Self *);
void UpdateNoteSelectionHighlight_021eaf3c(Self *);
void ApplySpriteOnce(u8 *, int);
void ShowTrackSelectionControls(Self *);
// 021e9dac reaches a copy helper (020956d8) that the comparison counts as reading r3;
// retail leaves the 0x2bf04 bound there, so it is passed explicitly.
void PasteSelectedNotes(Self *);
}

struct Self;
struct Bits { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; };

struct Spr {
    u8 pad0[0x16];
    short y;
    u8 pad18[0x24 - 0x18];
    u8 anim[0x38 - 0x24];
    short dx;
    short dy;
    u8 pad3c[0x170 - 0x3c];
};

struct Self {
    u8 pad0[0x26c2];
    short state;
    u8 pad26c4[0x4b8d - 0x26c4];
    Bits fl;
    u8 pad4b8e[0xb08c - 0x4b8e];
    Spr spr[16];
    u8 padspr[0x23484 - (0xb08c + 16 * 0x170)];
    u8 snd[0x2b744 - 0x23484];
    int f2b744;
    int f2b748;
    int f2b74c;
    int f2b750;
    int f2b754;
    Spr *f2b758;
    int f2b75c;
    int f2b760;
    int f2b764;
    u8 pad2b768[0x2bef8 - 0x2b768];
    int f2bef8;
    int f2befc;
    int f2bf00;
    int f2bf04;
    int f2bf08;
    int f2bf0c;
    int f2bf10;
    int f2bf14;
};
#define CUR (s->f2b754)
#define PTR (s->f2b758)
#define MODE (gMusicEditTrack)
#define GRID ((s8 *)gMusicEditSong + 7 + gMusicEditPatternIndex * sizeof(Song))
#define SONG (gMusicEditSong[gMusicEditPatternIndex])

extern "C" void ov018_021e8754_usa_Function(Self *s, u8 *w) {
    int loc[3];
    if (s->fl.b6)
        return;
    int y;
    short x;
    int idx = w[0x1e];
    short wx = *(short *)(w + 0x10);
    x = (short)(*GetTouchHistoryEntry(target_020c97d8, idx) - wx);
    y = GetTouchYRelative_021e6d90(w, idx);
    short state = s->state;
    switch (state) {
    case 0: {
        int old = CUR;
        if (old == -1)
            return;
        loc[2] = _s32_div_f(x + 0x60, 12);
        ClampInt_021de4e0(&loc[2], 0, 15);
        CUR = s->f2b74c + loc[2];
        int mode = MODE;
        if (mode != 4) {
            if (SONG.grid[mode][CUR] != -1)
                CUR = old;
        } else {
            s8 *b = GRID + CUR;
            if (b[7 * 32] != -1 && b[4 * 32] != -1)
                CUR = old;
        }
        if (old != CUR)
            s->f2b764 = 0;
        Spr *prev = PTR;
        PTR = &s->spr[CUR];
        if (MODE != 4) {
            loc[1] = _s32_div_f(0x4a - y, 6);
            ClampInt_021de4e0(&loc[1], 0, 0x18);
            int r = loc[1];
            s8 *row = GRID + MODE * 32;
            int was = (s8)row[old];
            if (!(CUR == old && r == was)) {
                row[old] = -1;
                SONG.grid[MODE][CUR] = r;
                short dy = (short)((r - was) * 6);
                short dx = (short)((old - CUR) * 12);
                if (prev) {
                    dx = (short)(dx + prev->dx);
                    dy = (short)(dy + prev->dy);
                }
                UpdateAnimationTimer(PTR->anim);
                StartWidgetMotionDefault(PTR->anim, 0, -1, dx, dy, 4);
                StartWidgetMotionDefault(PTR->anim, 8, -1, 0, 0, 0);
                PTR->y = (short)(-r * 6 + 0x48);
                PlayMelodicTrackNote(s, 0xb, MODE, r, 0, 0);
            }
            RefreshScoreNoteSprites(s);
            SetBarSpriteAndPosition(s, r);
        } else {
            loc[0] = _s32_div_f(0x4e - y, 11);
            ClampInt_021de4e0(&loc[0], 0, 0xd);
            int r = loc[0];
            s8 *row = GRID + 0x80;
            int was = (s8)row[old];
            if (!(CUR == old && r == was)) {
                if (CUR != old) {
                    row[old] = -1;
                    int k = FindAvailableSoundNoteRow(s, CUR);
                    s8 *b = GRID + 0x80;
                    SwapBytes((u8 *)(b + k * 32 + CUR), (u8 *)(b + CUR));
                }
                SONG.grid[4][CUR] = r;
                short dx = (short)((old - CUR) * 12);
                short dy = (short)((r - was) * 6);
                if (prev) {
                    dx = (short)(dx + prev->dx);
                    dy = (short)(dy + prev->dy);
                    UpdateAnimationTimer(prev->anim);
                    prev->dx = 0;
                    prev->dy = 0;
                }
                UpdateAnimationTimer(PTR->anim);
                StartWidgetMotionDefault(PTR->anim, 0, -1, dx, dy, 4);
                StartWidgetMotionDefault(PTR->anim, 8, -1, 0, 0, 0);
                PTR->y = (short)(-r * 11 + 0x48);
                PlayDrumTrackNote(s, 0xf, r, 0, 0);
            }
            RefreshDrumColumnNotes(s, old);
            RefreshDrumColumnNotes(s, CUR);
        }
        target_021eac94(s);
        DrawScoreGridTiles(s);
        ResetEditorIdleTimer(s);
        break;
    }
    case 2: {
        switch (s->f2b744) {
        case 1: {
            int a = s->f2bef8;
            int o0 = s->f2bf00;
            int o8 = s->f2bf08;
            if (x >= a) {
                s->f2bf00 = _s32_div_f(a + 0x60, 12) * 12;
                s->f2bf08 = (_s32_div_f(x + 0x60, 12) + 1) * 12;
            } else {
                s->f2bf08 = (_s32_div_f(a + 0x60, 12) + 1) * 12;
                s->f2bf00 = _s32_div_f(x + 0x60, 12) * 12;
            }
            ClampInt_021de4e0(&s->f2bf00, 0, 0xc0);
            ClampInt_021de4e0(&s->f2bf08, 0, 0xc0);
            DrawScoreGridTiles(s);
            if (!(s->f2bf00 == o0 && s->f2bf08 == o8))
                UpdateNoteSelectionHighlight_021eaf3c(s);
            ApplySpriteOnce(s->snd, 0x2f);
            ResetEditorIdleTimer(s);
            break;
        }
        case 3: {
            int o10 = s->f2bf10;
            int o14 = s->f2bf14;
            s->f2bf10 = _s32_div_f(x - s->f2bef8, 12) * 12;
            if (MODE != 4)
                s->f2bf14 = _s32_div_f(y - s->f2befc, 6) * 6;
            else
                s->f2bf14 = _s32_div_f(y - s->f2befc, 11) * 11;
            int lim = 0xb4 - s->f2bf00;
            if (s->f2bf10 > lim)
                s->f2bf10 = lim;
            lim = 0xc - s->f2bf08;
            if (s->f2bf10 < lim)
                s->f2bf10 = lim;
            int lo;
            if (MODE != 4) {
                lim = 0x90 - s->f2bf04;
                if (s->f2bf14 > lim)
                    s->f2bf14 = lim;
                lo = -0x90 - s->f2bf04;
            } else {
                lim = 0x8f - s->f2bf04;
                if (s->f2bf14 > lim)
                    s->f2bf14 = lim;
                lo = -0x8f - s->f2bf04;
            }
            if (s->f2bf14 < lo)
                s->f2bf14 = lo;
            if (!(s->f2bf10 == o10 && s->f2bf14 == o14))
                ShowTrackSelectionControls(s);
            PasteSelectedNotes(s);
            RefreshScoreNoteSprites(s);
            target_021eac94(s);
            DrawScoreGridTiles(s);
            ResetEditorIdleTimer(s);
            ApplySpriteOnce(s->snd, 0x32);
            break;
        }
        }
        break;
    }
    }
}
