/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragScoreNoteOrSelection ov018_021e8754_usa_Function
#define _s32_div_f target_020b3f68
#define gMusicEditTrack target_021a2c48
#define ClampInt_021de4e0 target_021de4e0
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define DrawScoreGridTiles target_021ea40c
#define ResetEditorIdleTimer target_02039d3c
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshDrumColumnNotes target_021ea6a8
#define RefreshPatternOverview target_021eac94
#define PlaySoundOnce target_02005bbc
#define gTouchInput target_020c97d8
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e6d90 target_021e6d90
#define PlayMelodicTrackNote target_021eb994
#define PlayDrumTrackNote target_021ebb68
#define ShowDrawnNoteLabel target_021eb22c
#define FindAvailableSoundNoteRow target_021ec028
#define SwapBytes target_021e81bc
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define ShowTrackSelectionControls target_021ea1b8
#define PasteSelectedNotes target_021e9dac
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"
struct Self;

extern "C" {
extern u8 gTouchInput[];
extern int gMusicEditTrack;
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
unsigned short *GetTouchHistoryEntry(void *, int);
int GetTouchYRelative_021e6d90(u8 *, int);
int _s32_div_f(int, int);
void ClampInt_021de4e0(int *, int, int);
void ClearMotion(u8 *);
void PushShownMotionKeyframe(u8 *, int, int, int, int, int);
void PlayMelodicTrackNote(Self *, int, int, int, int, int);
void PlayDrumTrackNote(Self *, int, int, int, int);
void RefreshScoreNoteSprites(Self *);
void ShowDrawnNoteLabel(Self *, int);
int FindAvailableSoundNoteRow(Self *, int);
void SwapBytes(u8 *, u8 *);
void RefreshDrumColumnNotes(Self *, int);
void RefreshPatternOverview(Self *);
void DrawScoreGridTiles(Self *);
void ResetEditorIdleTimer(Self *);
void UpdateNoteSelectionHighlight_021eaf3c(Self *);
void PlaySoundOnce(u8 *, int);
void ShowTrackSelectionControls(Self *);
// 021e9dac reaches a copy helper (020956d8) that the comparison counts as reading r3;
// retail leaves the 0x2bf04 bound there, so it is passed explicitly.
void PasteSelectedNotes(Self *);
}

struct Self;
struct Bits { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; };

/* A 368-byte note sprite control. */
struct Spr {
    u8 pad0[0x16];
    short y;            /* 0x16 */
    u8 pad18[0x24 - 0x18];
    u8 anim[0x38 - 0x24]; /* 0x24 motion animation */
    short dx;           /* 0x38 motion offset */
    short dy;
    u8 pad3c[0x170 - 0x3c];
};

/* The music editor. */
struct Self {
    u8 pad0[0x26c2];
    short choice;       /* 0x26c2: entry chosen in the list at 0x25ec */
    u8 pad26c4[0x4b8d - 0x26c4];
    Bits fl;            /* 0x4b8d */
    u8 pad4b8e[0xb08c - 0x4b8e];
    Spr spr[16];        /* 0xb08c: one note sprite per step */
    u8 padspr[0x23484 - (0xb08c + 16 * 0x170)];
    u8 snd[0x2b744 - 0x23484]; /* 0x23484 sound player */
    int editMode;         /* 0x2b744: 1 selecting a range, 3 moving it */
    int f2b748;
    int firstVisibleStep; /* 0x2b74c */
    int f2b750;
    int cursorStep;       /* 0x2b754: step of the note being dragged, or -1 */
    Spr *cursorSprite;    /* 0x2b758 */
    int f2b75c;
    int f2b760;
    int f2b764;
    u8 pad2b768[0x2bef8 - 0x2b768];
    int dragStartX;       /* 0x2bef8: touch position where the drag began */
    int dragStartY;
    int selectionLeft;    /* 0x2bf00: x of the selection, on the 12-pixel step grid */
    int selectionY;       /* 0x2bf04 */
    int selectionRight;   /* 0x2bf08 */
    int f2bf0c;
    int moveX;            /* 0x2bf10: how far the selection is dragged */
    int moveY;            /* 0x2bf14 */
};
#define CUR (s->cursorStep)
#define PTR (s->cursorSprite)
/* The edited pattern's notes as one flat array (drums from GRID + 0x80). */
#define GRID (gMusicEditSong->patterns[gMusicEditPatternIndex].notes[0])
#define PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])

#define STEP_WIDTH 12
#define NOTE_HEIGHT 6
#define DRUM_HEIGHT 11

/* Handles a touch being dragged on the score (`control` holds the touch
 * index at +0x1e and its left edge at +0x10). Does nothing if bit 6 of the
 * byte at 0x4b8d is set. With list entry 0 chosen it moves the dragged note
 * to the step and note slot (or drum id) under the touch, unless that step is
 * already full, animates its sprite, plays the note and redraws the score.
 * With entry 2 chosen it either stretches the selected range to the touch
 * (editMode 1) or moves the selection by whole steps and note slots, within
 * the score, and drops it into the pattern (editMode 3). */
extern "C" void DragScoreNoteOrSelection(Self *s, u8 *control) {
    int clamped[3]; /* values passed to ClampInt by address */
    if (s->fl.b6)
        return;
    int y;
    short x;
    int touch = control[0x1e];
    short left = *(short *)(control + 0x10);
    x = (short)(*GetTouchHistoryEntry(gTouchInput, touch) - left);
    y = GetTouchYRelative_021e6d90(control, touch);
    short choice = s->choice;
    switch (choice) {
    case 0: {
        int old = CUR;
        if (old == -1)
            return;
        clamped[2] = _s32_div_f(x + 0x60, STEP_WIDTH);
        ClampInt_021de4e0(&clamped[2], 0, 15);
        CUR = s->firstVisibleStep + clamped[2];
        int track = gMusicEditTrack;
        if (track != 4) {
            if (PATTERN.notes[track][CUR] != MUSIC_NO_NOTE)
                CUR = old;
        } else {
            /* the step already has four drum hits (drums[3] and drums[0]) */
            s8 *b = GRID + CUR;
            if (b[MUSIC_PATTERN_DRUMS_OFFSET + 3 * MUSIC_STEPS] != MUSIC_NO_NOTE &&
                b[MUSIC_PATTERN_DRUMS_OFFSET] != MUSIC_NO_NOTE)
                CUR = old;
        }
        if (old != CUR)
            s->f2b764 = 0;
        Spr *prev = PTR;
        PTR = &s->spr[CUR];
        if (gMusicEditTrack != 4) {
            clamped[1] = _s32_div_f(0x4a - y, NOTE_HEIGHT);
            ClampInt_021de4e0(&clamped[1], 0, 0x18);
            int r = clamped[1]; /* note slot under the touch */
            s8 *row = GRID + gMusicEditTrack * MUSIC_STEPS;
            int was = (s8)row[old];
            if (!(CUR == old && r == was)) {
                row[old] = MUSIC_NO_NOTE;
                PATTERN.notes[gMusicEditTrack][CUR] = r;
                short dy = (short)((r - was) * NOTE_HEIGHT);
                short dx = (short)((old - CUR) * STEP_WIDTH);
                if (prev) {
                    dx = (short)(dx + prev->dx);
                    dy = (short)(dy + prev->dy);
                }
                ClearMotion(PTR->anim);
                PushShownMotionKeyframe(PTR->anim, 0, -1, dx, dy, 4);
                PushShownMotionKeyframe(PTR->anim, 8, -1, 0, 0, 0);
                PTR->y = (short)(-r * NOTE_HEIGHT + 0x48);
                PlayMelodicTrackNote(s, 0xb, gMusicEditTrack, r, 0, 0);
            }
            RefreshScoreNoteSprites(s);
            ShowDrawnNoteLabel(s, r);
        } else {
            clamped[0] = _s32_div_f(0x4e - y, DRUM_HEIGHT);
            ClampInt_021de4e0(&clamped[0], 0, 0xd);
            int r = clamped[0]; /* drum id under the touch */
            s8 *row = GRID + MUSIC_PATTERN_DRUMS_OFFSET; /* drums[0] */
            int was = (s8)row[old];
            if (!(CUR == old && r == was)) {
                if (CUR != old) {
                    row[old] = MUSIC_NO_NOTE;
                    int k = FindAvailableSoundNoteRow(s, CUR);
                    s8 *b = GRID + MUSIC_PATTERN_DRUMS_OFFSET;
                    SwapBytes((u8 *)(b + k * MUSIC_STEPS + CUR), (u8 *)(b + CUR));
                }
                PATTERN.drums[0][CUR] = r;
                short dx = (short)((old - CUR) * STEP_WIDTH);
                short dy = (short)((r - was) * NOTE_HEIGHT);
                if (prev) {
                    dx = (short)(dx + prev->dx);
                    dy = (short)(dy + prev->dy);
                    ClearMotion(prev->anim);
                    prev->dx = 0;
                    prev->dy = 0;
                }
                ClearMotion(PTR->anim);
                PushShownMotionKeyframe(PTR->anim, 0, -1, dx, dy, 4);
                PushShownMotionKeyframe(PTR->anim, 8, -1, 0, 0, 0);
                PTR->y = (short)(-r * DRUM_HEIGHT + 0x48);
                PlayDrumTrackNote(s, 0xf, r, 0, 0);
            }
            RefreshDrumColumnNotes(s, old);
            RefreshDrumColumnNotes(s, CUR);
        }
        RefreshPatternOverview(s);
        DrawScoreGridTiles(s);
        ResetEditorIdleTimer(s);
        break;
    }
    case 2: {
        switch (s->editMode) {
        case 1: {
            int a = s->dragStartX;
            int oldLeft = s->selectionLeft;
            int oldRight = s->selectionRight;
            if (x >= a) {
                s->selectionLeft = _s32_div_f(a + 0x60, STEP_WIDTH) * STEP_WIDTH;
                s->selectionRight = (_s32_div_f(x + 0x60, STEP_WIDTH) + 1) * STEP_WIDTH;
            } else {
                s->selectionRight = (_s32_div_f(a + 0x60, STEP_WIDTH) + 1) * STEP_WIDTH;
                s->selectionLeft = _s32_div_f(x + 0x60, STEP_WIDTH) * STEP_WIDTH;
            }
            ClampInt_021de4e0(&s->selectionLeft, 0, 0xc0);
            ClampInt_021de4e0(&s->selectionRight, 0, 0xc0);
            DrawScoreGridTiles(s);
            if (!(s->selectionLeft == oldLeft && s->selectionRight == oldRight))
                UpdateNoteSelectionHighlight_021eaf3c(s);
            PlaySoundOnce(s->snd, 0x2f);
            ResetEditorIdleTimer(s);
            break;
        }
        case 3: {
            int oldX = s->moveX;
            int oldY = s->moveY;
            s->moveX = _s32_div_f(x - s->dragStartX, 12) * STEP_WIDTH;
            if (gMusicEditTrack != 4)
                s->moveY = _s32_div_f(y - s->dragStartY, NOTE_HEIGHT) * NOTE_HEIGHT;
            else
                s->moveY = _s32_div_f(y - s->dragStartY, DRUM_HEIGHT) * DRUM_HEIGHT;
            int lim = 0xb4 - s->selectionLeft;
            if (s->moveX > lim)
                s->moveX = lim;
            lim = 0xc - s->selectionRight;
            if (s->moveX < lim)
                s->moveX = lim;
            int lo;
            if (gMusicEditTrack != 4) {
                lim = 0x90 - s->selectionY;
                if (s->moveY > lim)
                    s->moveY = lim;
                lo = -0x90 - s->selectionY;
            } else {
                lim = 0x8f - s->selectionY;
                if (s->moveY > lim)
                    s->moveY = lim;
                lo = -0x8f - s->selectionY;
            }
            if (s->moveY < lo)
                s->moveY = lo;
            if (!(s->moveX == oldX && s->moveY == oldY))
                ShowTrackSelectionControls(s);
            PasteSelectedNotes(s);
            RefreshScoreNoteSprites(s);
            RefreshPatternOverview(s);
            DrawScoreGridTiles(s);
            ResetEditorIdleTimer(s);
            PlaySoundOnce(s->snd, 0x32);
            break;
        }
        }
        break;
    }
    }
}
