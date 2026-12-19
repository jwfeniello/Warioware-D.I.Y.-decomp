/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorAreaSelection ov019_021eb874_usa_Function
#define gKeyInput target_020c975c
#define ResetEditorStageControls target_022011e0
#define StopSoundPlayer target_02005be0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define SnapEditorRegionToGrid target_021fd3ac
#define PlaySoundOnce target_02005bbc
#define PlaySoundEffect target_02005ba4
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define StartEditorObjectMotionPreview target_021f908c
#define UpdateRegionPopupButtons target_021fc8a0
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8 gKeyInput[];
extern u8 gMessageBank[];
void ResetEditorStageControls(u8 *o, int v);
u32 GetMessageString(u8 *p, u32 id);
void DrawPromptTextLayer(u8 *o, u8 *p, u32 v);
void SnapEditorRegionToGrid(u8 *o);
void PlaySoundOnce(u8 *p, int v);
void PlaySoundEffect(u8 *p, int v);
void StopSoundPlayer(u8 *p, int v);
void SetMicrogameObjectPosAndUpdateOthers(u8 *p, s32 idx, s32 x, s32 y);
void SubmitMicrogameObjectPosition(u8 *p, s32 a, s32 b, int c);
void StartEditorObjectMotionPreview(u8 *o);
void UpdateRegionPopupButtons(u8 *o);
}

#define B(off) (*(u8 *)(o + (off)))
#define W(off) (*(s32 *)(o + (off)))
#define H(off) (*(s16 *)(o + (off)))

#define PAD_ON (gKeyInput[0x78] != 0)
#define PAD_HELD (PAD_ON ? *(u32 *)(gKeyInput + 0) : 0)
#define PAD_TRIG (PAD_ON ? *(u32 *)(gKeyInput + 8) : 0)

/* keep the pair (a, b) inside [-0x1ff, 0x1ff] by shifting both by the overshoot of `chk` */
#define SHIFT_LOW(chk, a, b)                                                      \
    if (H(chk) < -0x1ff) {                                                        \
        s32 d = -0x1ff - H(chk);                                                  \
        H(a) = H(a) + d;                                                          \
        H(b) = H(b) + d;                                                          \
    }
#define SHIFT_HIGH(chk, a, b)                                                     \
    if (H(chk) > 0x1ff) {                                                         \
        s32 d = 0x1ff - H(chk);                                                   \
        H(a) = H(a) + d;                                                          \
        H(b) = H(b) + d;                                                          \
    }
#define OBJ_AT(off) (*(s32 *)(o + W(0x2b768) * 0x2a14 + (off)))

/* Every frame on an area question: moves the area with the D-pad or the A,
 * B, X and Y buttons (8 pixels at a time, on the grid, while L or R is
 * held), keeps it on the stage, moves the previewed object with it and
 * restarts the preview when it stops. Without an area, after 8 seconds it
 * shows "Drag to create a rectangular area!". */
extern "C" void UpdateEditorAreaSelection(u8 *o, u8 *ev)
{
    if (B(0x2b854) != 0)
        return;
    if (B(0x58) & 0x80)
        return;
    if (ev[0x20] & 0x80)
        return;
    if (!(ev[0x20] & 0x08))
        return;
    if (ev[0x21] & 0x40)
        return;

    if (W(0x2b828) >= 0)
        W(0x2b828)++;
    if (W(0x2b828) == 0x78)
        ResetEditorStageControls(o, 1);

    if (B(0x2b82c) == 0) {
        if (W(0x2b828) >= 0x1e0) {
            W(0x2b828) = -1;
            DrawPromptTextLayer(o, o + 0x2528, GetMessageString(gMessageBank, 0x140097));
        }
    } else {
        if (W(0x2b828) == -1)
            W(0x2b828) = 0x78;
        if (W(0x2b828) > 0x78) {
            W(0x2b828) = 0x78;
            ResetEditorStageControls(o, 1);
        }
    }

    s16 x0 = H(0x2b82e);
    s16 y0 = H(0x2b830);
    s16 x1 = H(0x2b832);
    s16 y1 = H(0x2b834);
    s16 nx0 = x0, ny0 = y0;
    u32 trig = PAD_TRIG;
    int step = (PAD_HELD & 0x300) ? 8 : 1;

    if ((trig & 0x40) || (trig & 0x400)) {
        ny0 = (s16)(ny0 - step);
        y1 = (s16)(y1 - step);
    }
    if ((trig & 0x80) || (trig & 0x2)) {
        ny0 = (s16)(ny0 + step);
        y1 = (s16)(y1 + step);
    }
    if ((trig & 0x10) || (trig & 0x1)) {
        nx0 = (s16)(nx0 + step);
        x1 = (s16)(x1 + step);
    }
    if ((trig & 0x20) || (trig & 0x800)) {
        nx0 = (s16)(nx0 - step);
        x1 = (s16)(x1 - step);
    }
    H(0x2b82e) = nx0;
    H(0x2b830) = ny0;
    H(0x2b832) = x1;
    H(0x2b834) = y1;
    if (step == 8)
        SnapEditorRegionToGrid(o);

    SHIFT_LOW(0x2b82e, 0x2b82e, 0x2b832)
    SHIFT_LOW(0x2b832, 0x2b82e, 0x2b832)
    SHIFT_HIGH(0x2b82e, 0x2b82e, 0x2b832)
    SHIFT_HIGH(0x2b832, 0x2b82e, 0x2b832)
    SHIFT_LOW(0x2b830, 0x2b830, 0x2b834)
    SHIFT_LOW(0x2b834, 0x2b830, 0x2b834)
    SHIFT_HIGH(0x2b830, 0x2b830, 0x2b834)
    SHIFT_HIGH(0x2b834, 0x2b830, 0x2b834)

    if (B(0x2b82c) != 0) {
        if (H(0x2b82e) != x0 || H(0x2b830) != y0 || (PAD_HELD & 0xcf3)) {
            B(0x2b83e) = 1;
            PlaySoundOnce(o + 0x29e0, 0x32);
            s32 st = W(0x2b730);
            if (st == 9 || st == 0x2d) {
                u8 *obj = o + 0x2b9ec + W(0x2b768) * 0x2a14;
                SetMicrogameObjectPosAndUpdateOthers(o + 0x2b99c, W(0x2b768),
                                *(s32 *)(obj + 8) + ((H(0x2b82e) - x0) << 12),
                                *(s32 *)(obj + 0xc) + ((H(0x2b830) - y0) << 12));
                SubmitMicrogameObjectPosition(o + 0x2b99c, W(0x2b768), W(0x2b7f4), 0);
            } else if (st == 0x33) {
                OBJ_AT(0x2ba20) = H(0x2b82e);
                OBJ_AT(0x2ba24) = H(0x2b830);
                OBJ_AT(0x2ba28) = H(0x2b832);
                OBJ_AT(0x2ba2c) = H(0x2b834);
            }
        } else {
            if (B(0x2b83e) != 0) {
                if (W(0x2b730) != 0x16)
                    StartEditorObjectMotionPreview(o);
                B(0x2b83e) = 0;
            }
            if (B(0x29e4) != 0)
                PlaySoundEffect(o + 0x29d8, 0x33);
            StopSoundPlayer(o + 0x29e0, 0);
        }
    } else {
        StopSoundPlayer(o + 0x29e0, 0);
    }

    if (PAD_HELD != 0)
        return;
    if (B(0xcb0) & 1)
        return;
    UpdateRegionPopupButtons(o);
}
