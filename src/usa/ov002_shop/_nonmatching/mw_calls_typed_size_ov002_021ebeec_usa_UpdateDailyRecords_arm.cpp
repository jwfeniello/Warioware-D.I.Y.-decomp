/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateDailyRecords ov002_021ebeec_usa_UpdateDailyRecords
#define GetItemStatus target_0202a48c
#define SetItemStatus target_0202a478
#define GetLatestDate target_0202d3c4
#define IsTutorialScriptDone target_02034e88
#define GetDateTimeFields target_0200131c
#define LoadValidatedArchiveRecordB target_0202bddc
#define IsCreationFromThisSave target_0202878c
#define RollDailyGameSales target_021f26e0
#define ClampInt_021eaaec target_021eaaec
#define SetRecordFlagBit target_021dfe10
#define SetDailyRecordEntry target_0202a688
#define gSaveManager target_021a2d24
#define gTutorialScript target_021cc990
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int GetLatestDate(void);
int IsTutorialScriptDone(u8 *p);
void GetDateTimeFields(int day, u32 *year, u32 *month, u32 *mday, u32 *wday);
int LoadValidatedArchiveRecordB(u8 *save, u8 *data, int a, int kind, int idx);
int IsCreationFromThisSave(u8 *save, u8 *data, int a);
u32 RollDailyGameSales(u8 *data, u16 id, int days);
void ClampInt_021eaaec(int *p, int a, int now);
void SetRecordFlagBit(u8 *save, int a, int b);
int GetItemStatus(u8 *save, int a, int idx);
void SetItemStatus(u8 *save, int a, int idx, int v);
void SetDailyRecordEntry(u8 *save, int a, int idx, int v);

extern u8 gSaveManager[];
extern u8 gTutorialScript[];
extern s32 target_021ed24c[];
extern u8 gSaveWorkBuffer[];
extern s32 target_021ed3bc[];
extern u32 target_021ed3d4[];
extern u8 gSaveManagerHigh[];
}

#define SAVE gSaveManager
#define DATA gSaveWorkBuffer
#define S8(off) (*(u8 *)(SAVE + (off)))
#define S16(off) (*(u16 *)(SAVE + (off)))
#define S32(off) (*(u32 *)(SAVE + (off)))
#define ARR(base, k) ((u16 *)(SAVE + (base) + (k) * 0xb6))
#define CLAMP9999(v) ((v) > 9999 ? 9999 : (v))

extern "C" int UpdateDailyRecords(void)
{
    int last = S16(0x26);
    int now = GetLatestDate();
    int k, sl, j;
    u32 year, month, mday, wday;
    int targetWday, lastWday;

    if (last >= now)
        return 0;

    if (IsTutorialScriptDone(gTutorialScript)) {
        year = 0;
        wday = 0;
        month = 1;
        mday = 1;
        GetDateTimeFields((u16)last, &year, &month, &mday, &wday);
        targetWday = (u32)(last + 7 - wday) % 7;
        lastWday = last % 7;

        j = 0;
        for (k = 0; k < 2; k++) {
            int cnt = target_021ed24c[17 + k];
            int kind = target_021ed24c[9 + k];
            u16 *a0 = ARR(0xab4, k);
            u16 *a1 = ARR(0xc1e, k);
            u16 *a2 = ARR(0xd88, k);
            u16 *a3 = ARR(0xef2, k);
            u16 *a4 = (u16 *)(SAVE + 0x105c + k * 0x888);
            u16 *a5 = ARR(0x2154, k);
            u16 *a6 = ARR(0x22be, k);

            for (sl = 0; sl < cnt; sl++) {
                u16 *row;
                int bonus, any, start, d, w, dw, cw, day;
                int end;

                if (LoadValidatedArchiveRecordB(SAVE, DATA, 0, kind, sl) == 0)
                    continue;
                row = a4 + sl * 12;
                bonus = 0;
                if (k == 0 && IsCreationFromThisSave(SAVE, DATA, 1) != 0 && DATA[0xa5] == 0)
                    bonus = 1;
                any = 0;
                if (kind == 0)
                    start = *(u16 *)(DATA + 0xac);
                else
                    start = S16(0x2866 + sl * 2);
                d = last - start;
                w = d / 7;
                dw = d - w * 7;
                cw = lastWday;
                end = start + 0x62;
                ClampInt_021eaaec(&end, 0, now);
                if (w < 0)
                    w = 0;
                if (dw < 0)
                    dw = 0;
                for (day = last; day < end; day++) {
                    if (day < start)
                        continue;
                    {
                        int isWeekEnd = cw == targetWday;
                        u32 v = 0;
                        u32 t;
                        if (w < 12) {
                            v = RollDailyGameSales(DATA, a0[sl], d);
                            if (bonus) {
                                S32(0x2cac) += v;
                                if (S32(0x2cac) > 999999)
                                    S32(0x2cac) = 999999;
                            }
                            t = v + row[w];
                            row[w] = CLAMP9999(t);
                        }
                        a3[sl] = a2[sl];
                        a2[sl] = v;
                        t = v + a6[sl];
                        a6[sl] = CLAMP9999(t);
                        t = v + a1[sl];
                        a1[sl] = CLAMP9999(t);
                        if (isWeekEnd) {
                            a5[sl] = a6[sl];
                            a6[sl] = 0;
                        }
                        d++;
                        dw++;
                        if (dw == 7) {
                            dw = 0;
                            w++;
                        }
                        cw++;
                        if (cw == 7)
                            cw = 0;
                        any = 1;
                    }
                }
                if (S8(0x2c54) != 0)
                    continue;
                if (any && bonus) {
                    for (; j < 6; j++) {
                        if (S8(0x2c4f + j) == 0) {
                            int n;
                            u8 *src;
                            u8 *dst;
                            if (a1[sl] <= target_021ed3bc[j])
                                break;
                            S8(0x2c4f + j) = 1;
                            DATA[0x34] = 0;
                            src = DATA + 0x1c;
                            dst = SAVE + 0x2cdc + j * 25;
                            for (n = 0; n < 25; n++)
                                dst[n] = src[n];
                        }
                    }
                }
            }
        }

        for (j = 0; j < 7; j++) {
            if (S8(0x2c48 + j) == 0 && S32(0x2cac) > target_021ed3d4[j])
                S8(0x2c48 + j) = 1;
        }

        for (j = 0; j < 4; j++) {
            if (S8(0x2a82 + j) != 0 && S8(0x2a83 + j) == 0) {
                int n = j + 1;
                int i;
                int s = n * 18;
                SetRecordFlagBit(SAVE, n + 2, 1);
                for (i = s; i < s + 18; i++) {
                    if (GetItemStatus(SAVE, 0, i) == 0)
                        SetItemStatus(SAVE, 0, i, 3);
                }
                if (GetItemStatus(SAVE, 0, n + 0x5a) == 0)
                    SetItemStatus(SAVE, 0, n + 0x5a, 3);
                break;
            }
        }

        for (j = 0; j < 17; j++) {
            if (GetItemStatus(SAVE, 2, j) != 0 && GetItemStatus(SAVE, 2, j + 1) == 0) {
                int m;
                S32(0x2b2c) |= 0x100;
                for (m = 0; m < 0x5a; m += 18) {
                    int idx = j + 1 + m;
                    if (idx >= 0x5a)
                        break;
                    SetItemStatus(SAVE, 2, idx, 1);
                    SetDailyRecordEntry(SAVE, 2, idx, GetLatestDate());
                }
                break;
            }
        }
    }

    S16(0x26) = now;
    gSaveManagerHigh[0xb08] = 1;
    return 1;
}
