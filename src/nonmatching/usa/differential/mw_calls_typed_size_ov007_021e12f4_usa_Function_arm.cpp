/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gNoCallback target_020bfc00
#define CopyWordPair_021e16f4 target_021e16f4
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define OpenSelectedRecordSlot target_021e2be8
#define DrawRecordCardLabels target_021e30b0
#define ComputePlaybackTempoStep target_021e40bc
#define UpdateSceneControls_021e3714 target_021e3714
#define InitTempoTiming target_020346e8
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define CUR W(T, 0x960)
#define SRC W(T, 0x95c)
#define TOP W(T, 0x940)
#define REC(i) (s + 0x11388 + (i) * 8)
#define OFF(i) W(s, 0x11968 + (i) * 4)
#define SLOT(j) ((s32 *)(s + 0x11944 + (j) * 4))

extern "C" {
extern s32 gNoCallback[];
void PlaySoundEffectAlt(u8 *, s32);
void PlaySoundEffect(u8 *, s32);
void SetControlVisibility(u8 *, s32);
void CopyWordPair_021e16f4(u8 *, u8 *);
s32 OpenSelectedRecordSlot(u8 *, s32);
void DrawRecordCardLabels(u8 *);
void ComputePlaybackTempoStep(u8 *);
void UpdateSceneControls_021e3714(u8 *);
void InitTempoTiming(u8 *, s32);
}

extern "C" void ov007_021e12f4_usa_Function(u8 *s, u8 *w)
{
    s32 save[2];
    W(w, 0x74) = gNoCallback[0];
    W(w, 0x78) = gNoCallback[1];
    W(w, 0x5c) = gNoCallback[0];
    W(w, 0x60) = gNoCallback[1];
    s[0x19050] = 0;
    PlaySoundEffectAlt(s + 0xf350, 1);
    PlaySoundEffect(s + 0xf350, 0x33);
    for (s32 i = 0x2b; i <= 0x2e; i++)
        SetControlVisibility(s + 0x51fc + i * 0x170, 0);

    u8 *T = s + 0x11000;
    if (CUR != -1) {
        if (CUR == SRC || CUR == SRC + 1)
            return;
        save[0] = W(REC(SRC), 0);
        save[1] = W(REC(SRC), 4);
        s32 i = SRC;
        if (CUR < i) {
            for (; i > CUR; i--) {
                CopyWordPair_021e16f4(REC(i), REC(i - 1));
                OFF(i) = -16;
            }
            CopyWordPair_021e16f4(REC(CUR), (u8 *)save);
            OFF(CUR) = -((CUR - SRC) << 4);
            if (SRC > TOP + 5) {
                for (s32 j = 0; j < 6; j++) {
                    s32 *p = SLOT(j);
                    s32 v = *p;
                    if (v >= CUR && v < SRC)
                        *p = v + 1;
                    if (*p > TOP + 5)
                        *p = CUR;
                }
            } else {
                for (s32 j = 0; j < 6; j++) {
                    s32 *p = SLOT(j);
                    s32 v = *p;
                    s32 c = CUR;
                    if (v >= c && v < SRC)
                        *p = v + 1;
                    else if (SRC == v)
                        *p = c;
                }
            }
            W(s, 0x11c40) = CUR;
        } else {
            for (; i < CUR - 1; i++) {
                CopyWordPair_021e16f4(REC(i), REC(i + 1));
                OFF(i) = 16;
            }
            CopyWordPair_021e16f4(REC(CUR - 1), (u8 *)save);
            OFF(CUR - 1) = -((CUR - 1 - SRC) << 4);
            if (SRC < TOP) {
                for (s32 j = 0; j < 6; j++) {
                    s32 *p = SLOT(j);
                    s32 v = *p;
                    if (v <= CUR - 1 && v > SRC)
                        *p = v - 1;
                    if (*p >= TOP + 5)
                        *p = CUR - 1;
                }
            } else {
                for (s32 j = 0; j < 6; j++) {
                    s32 *p = SLOT(j);
                    s32 c2 = CUR - 1;
                    s32 v = *p;
                    if (v <= c2 && v > SRC)
                        *p = v - 1;
                    else if (SRC == v)
                        *p = c2;
                }
            }
            W(s, 0x11c40) = CUR - 1;
        }
    }
    W(s, 0x11c38) = 8;
    if (OpenSelectedRecordSlot(s, W(s, 0x11c44 + W(s, 0x11c40) * 4)) != 0) {
        DrawRecordCardLabels(s);
        u8 *p = *(u8 **)(s + 0x11fb0);
        W(s, 0x11f18) = p[0x100];
        s32 b = (*(u8 **)(s + 0x11fb0))[0x101];
        W(s, 0x11f1c) = (b == -1) ? 0x78 : b * 10 + 0x3c;
        ComputePlaybackTempoStep(s);
    } else {
        UpdateSceneControls_021e3714(s);
    }
    InitTempoTiming(s + 0x11f14, 0);
}
