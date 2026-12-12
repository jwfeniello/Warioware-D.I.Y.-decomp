/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define DecodeClampedDate target_021eff84
#define _s32_div_f target_020b3f68
#define CopyTransferThreeCharCode target_021deb70
#define GetMessageString target_0200c3cc
#define CopyNumberSeparatorString target_021debb4
#define gMessageBank target_021a2760
#define IsTransferEntryRecent target_021efa98
#define GetTransferColumn0A24 target_021f0a24
#define GetTransferColumn0B84 target_021f0b84
#define DrawSceneText_02201974 target_02201974
#define gScreens target_020c94f4
#define IsTransferWidgetInactive target_02202b90
#define IsTransferRecordScrolling target_021f2d08
#define ParseTransferDate target_021de888
#define SetupBgWithResource target_02008fc8
#define GetTransferRecordSlotAtOffset target_021f5b68
#define GetTransferRecordData target_021f5bb4
#define GetTransferRecordByte target_021f5c58
#define ClampKeyboardValues target_0203d36c
#define GetTransferRecordActionValue target_021f5cd0
#define SetSpriteAnimationIndex target_0200aa2c
#define QueueCanvasToVramDmaCopy target_01ff87fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;

extern "C" s32 IsTransferWidgetInactive(u8 *self);
extern "C" s32 IsTransferRecordScrolling(u8 *self);
extern "C" void ParseTransferDate(s32 *a, s32 *b, s32 *c, u8 *entry);
extern "C" s32 IsTransferEntryRecent(u8 *self, s32 a, s32 b, s32 c);
extern "C" void SetControlVisibility(u8 *obj, s32 visible);
extern "C" u8 *GetMessageString(void *obj, s32 id);
extern "C" void SetupBgWithResource(void *obj, s32 a, u8 *tex, s32 b, s32 c);
extern "C" s32 GetTransferRecordSlotAtOffset(u8 *self, s32 index);
extern "C" u8 *GetTransferRecordData(u8 *self, s32 id);
extern "C" s32 GetTransferRecordByte(u8 *self, s32 id);
extern "C" void ClampKeyboardValues(u8 *obj, u8 *item, s32 zero);
extern "C" s32 GetTransferRecordActionValue(u8 *self, s32 id);
extern "C" u8 *GetTransferColumn0A24(u8 *self, s32 id);
extern "C" u8 *GetTransferColumn0B84(u8 *self, s32 id);
extern "C" void DecodeClampedDate(u8 *self, s32 *a, s32 *b, s32 *c, u8 *entry);
extern "C" void SetSpriteAnimationIndex(u8 *obj, s32 anim);
extern "C" void DrawSceneText_02201974(u8 *self, u8 *text, s32 x, s32 y, s32 a, s32 b);
extern "C" u64 _s32_div_f(s32 num, s32 den);
extern "C" void CopyTransferThreeCharCode(u8 *buf, s32 digit);
extern "C" void CopyNumberSeparatorString(u8 *buf);
extern "C" void QueueCanvasToVramDmaCopy(u8 *obj, s32 a, s32 b, s32 c, s32 d);

extern "C" u8 *target_021a2b90;
extern "C" s8 target_02203af8[];
extern "C" s8 target_02203aec[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 gMessageBank[];
extern "C" u8 gScreens[];

#define GI(g, o) (*(s32 *)((g) + (o)))

struct Locals {
    s32 ec;
    s32 f0;
    s32 c4;
    s32 b4;
    s32 a4;
    s32 c;
    s32 b;
    s32 a;
    u8 buf[0x20];
};

extern "C" s32 ov005_021f478c_usa_Function(u8 *self, s32 draw, s32 force)
{
    Locals l;
    u8 *G;
    s32 page, isMode1, isMode2, hide, kind, count, rows, cols;
    u8 *tex;
    s32 scroll, okA, top, bottom, scale;
    u8 *str0, *str1, *str2;
    s32 nrows, total;
    s32 x1, y88, y84, y80, x8c, h10;
    s32 row;

    if (self[0x25dc] == 0 && force == 0) {
        return 0;
    }
    if (IsTransferWidgetInactive(self) == 0 && force == 0) {
        return 0;
    }
    G = target_021a2b90 + 0x364;
    page = GI(G, 0xc04);
    if (page < 0) {
        page = 0;
    }
    isMode1 = GI(target_021a2b90, 0xf64) == 1;
    isMode2 = GI(target_021a2b90, 0xf64) == 2;
    hide = IsTransferRecordScrolling(self);
    kind = GI(G, 0xc00);
    count = GI(G, 0xc38);
    rows = target_02203af8[kind];
    cols = target_02203aec[kind];
    tex = 0;
    if (draw != 0) {
        if (kind == 0) {
            tex = self + 0x28a20;
        } else if (kind == 1) {
            tex = self + 0x28a48;
        } else if (kind == 2) {
            tex = self + 0x28a70;
        }
    }
    scroll = GI(G, 0xc14);
    okA = 0;
    if (isMode2 && GI(target_021a2b90, 0x1738) != 0) {
        u8 *g2 = target_021a2b90;
        l.a = 2000;
        l.b = 1;
        l.c = 1;
        ParseTransferDate(&l.a, &l.b, &l.c, g2 + 0x1a64 + GI(G, 0xc30) * 0xb0 + 0xa);
        okA = IsTransferEntryRecent(self, l.a, l.b, l.c);
    }
    {
        s32 m = GI(target_021a2b90, 0xf64) == 2 ? 0x58 : 0x35;
        s32 t = (isMode2 ? 0x58 : 0x30) - scroll;
        top = m - t;
        bottom = 0xa6 - t;
    }
    if (draw != 0) {
        u8 *obj = self + 0x28c00;
        s32 i;
        (*(void (**)(u8 *, s32))(*(u8 **)(self + 0x28c14) + 4))(obj, 0);
        for (i = 0; i < 8; i++) {
            SetControlVisibility(self + 0x14694 + i * 0x170, 0);
            SetControlVisibility(self + 0x15214 + i * 0x174, 0);
            SetControlVisibility(self + 0x15db4 + i * 0x170, 0);
            SetControlVisibility(self + 0x16934 + i * 0x170, 0);
        }
    }
    scale = (*(u16 *)(target_021a0b0c + 0xe) == 1 ? 1 : 2) * 0xa0;
    str0 = 0;
    str1 = 0;
    str2 = 0;
    if (draw != 0) {
        str0 = GetMessageString(gMessageBank, 0x700a9);
        str1 = GetMessageString(gMessageBank, 0x700a8);
        str2 = GetMessageString(gMessageBank, 0x700a7);
    }
    nrows = rows + (scroll != 0 ? 1 : 0);
    total = nrows * cols;
    x1 = cols == 1 ? 0x72 : 0;
    x8c = 0x76 - (cols == 1 ? 0 : 0x39);
    h10 = cols == 1 ? 0x72 : 0x39;
    y88 = (isMode2 ? 0x28 : 0) + 0x46;
    y84 = (cols == 1 ? 0x72 : 0) + 0x15;
    y80 = (isMode2 ? 0x28 : 0) + 0x49;

    for (row = 0; row < nrows; row++) {
        s32 rowBase = row * cols;
        s32 first = page * cols + rowBase;
        s32 x0, rowY, dy;
        s16 yA, yB, yC;
        s32 col;

        if (draw != 0) {
            s32 v;
            if (first >= count) {
                v = isMode1 ? 1 : 2;
            } else {
                v = first + cols > count ? 1 : 0;
            }
            SetupBgWithResource(target_021a0b0c, scale * row, tex, scale * v, scale);
        }
        x0 = x1 + 0x25;
        dy = row * 0x28 - scroll;
        rowY = row * 0x28 + 0xa;
        yA = y88 + dy;
        yB = y80 + dy;
        yC = y88 + 9 + dy;

        for (col = 0; col < cols; col++) {
            s32 idx = first + col;
            s32 id, isNone, isDone, has, slot, st;
            u8 *item;

            if (idx >= GI(G, 0xc38)) {
                break;
            }
            id = GetTransferRecordSlotAtOffset(self, idx - GI(G, 0xc04) * cols);
            item = GetTransferRecordData(self, id);
            st = GetTransferRecordByte(self, id);
            isNone = st == 0;
            isDone = st == 2;
            has = item != 0;
            slot = col + rowBase;
            if (slot < 8 && slot < total) {
                s16 xa = x8c + col * 0x72;
                s16 xb;
                u8 *o;
                s32 vis, anim;

                if (!hide) {
                    o = self + 0x14694 + slot * 0x170;
                    SetControlVisibility(o, has);
                    *(s16 *)(o + 0x14) = xa;
                    *(s16 *)(o + 0x16) = yA;
                    *(u16 *)(o + 0x1a) = (u16)h10;
                }
                xb = y84 + col * 0x72;
                o = self + 0x15214 + slot * 0x174;
                SetControlVisibility(o, has);
                if (has && item != 0) {
                    *(s16 *)(o + 0x14) = xb;
                    *(s16 *)(o + 0x16) = yB;
                    ClampKeyboardValues(o, item, 0);
                    o[0x172] = (o[0x172] & ~1) | (GetTransferRecordActionValue(self, id) & 1);
                }
                o = self + 0x15db4 + slot * 0x170;
                vis = 1;
                anim = 0x58;
                if (!isNone) {
                    if (isDone) {
                        vis = 0;
                    } else {
                        s32 ok = 0;
                        s32 k;
                        l.a4 = 0;
                        l.b4 = 1;
                        l.c4 = 1;
                        k = GI(G, 0xc00);
                        if (k == 0) {
                            DecodeClampedDate(self, &l.a4, &l.b4, &l.c4, GetTransferColumn0A24(self, id));
                        } else if (k == 1) {
                            DecodeClampedDate(self, &l.a4, &l.b4, &l.c4, GetTransferColumn0B84(self, id));
                        } else if (k == 2) {
                            ok = okA;
                        }
                        if (l.a4 != 0) {
                            ok = IsTransferEntryRecent(self, l.a4, l.b4, l.c4);
                        }
                        if (ok != 0) {
                            anim = 0x66;
                        } else {
                            vis = 0;
                        }
                    }
                }
                SetControlVisibility(o, vis);
                SetSpriteAnimationIndex(o + 0xc8, anim);
                *(s16 *)(o + 0x14) = xb;
                *(s16 *)(o + 0x16) = yB;
                if (isMode1) {
                    u16 n;
                    o = self + 0x16934 + slot * 0x170;
                    SetControlVisibility(o, (slot < total && !isDone) ? 1 : 0);
                    *(s16 *)(o + 0x14) = 0x46;
                    *(s16 *)(o + 0x16) = yC;
                    n = (u16)((has ? (id + 1) * 5 : 0) + 0x1c5);
                    *(u16 *)(o + 0x164) = (*(u16 *)(o + 0x164) & 0xfc00) | (n & 0x3ff);
                }
            }
            if (draw != 0) {
                s32 y = rowY;
                s32 xoff = 0;
                u8 *s;
                if (rowY + 9 >= top && rowY < bottom) {
                    if (isNone) {
                        s = str0;
                    } else if (isDone) {
                        s = str2;
                    } else {
                        item[0x34] = 0;
                        s = item + 0x1c;
                    }
                    DrawSceneText_02201974(self, s, x0, rowY, 0, 1);
                }
                if (isMode2) {
                    y += 0xf;
                } else {
                    y += 0xd;
                    xoff = 6;
                }
                if (y + 9 >= top && y < bottom) {
                    if (isMode2) {
                        if (isNone) {
                            s = str0;
                        } else if (isDone) {
                            s = str0;
                        } else {
                            item[0x5a] = 0;
                            s = item + 0x48;
                        }
                    } else if (isNone || isDone) {
                        s = str1;
                    } else {
                        s32 k;
                        u64 d;
                        l.f0 = 1;
                        l.ec = 1;
                        k = GI(G, 0xc00);
                        if (k == 0) {
                            DecodeClampedDate(self, 0, &l.f0, &l.ec, GetTransferColumn0A24(self, id));
                        } else if (k == 1) {
                            DecodeClampedDate(self, 0, &l.f0, &l.ec, GetTransferColumn0B84(self, id));
                        }
                        if (l.f0 >= 10) {
                            d = _s32_div_f(l.f0, 10);
                            CopyTransferThreeCharCode(l.buf, (s32)d);
                        } else {
                            CopyNumberSeparatorString(l.buf);
                        }
                        d = _s32_div_f(l.f0, 10);
                        CopyTransferThreeCharCode(l.buf + 3, (s32)(d >> 32));
                        CopyNumberSeparatorString(l.buf + 6);
                        if (l.ec >= 10) {
                            d = _s32_div_f(l.ec, 10);
                            CopyTransferThreeCharCode(l.buf + 9, (s32)d);
                        } else {
                            CopyNumberSeparatorString(l.buf + 9);
                        }
                        d = _s32_div_f(l.ec, 10);
                        CopyTransferThreeCharCode(l.buf + 0xc, (s32)(d >> 32));
                        l.buf[0xf] = 0;
                        s = l.buf;
                    }
                    DrawSceneText_02201974(self, s, x0 + xoff, y, 0, 1);
                }
            }
            x0 += 0x72;
        }
    }

    if (draw != 0) {
        s32 sc = GI(G, 0xc14);
        s32 b = (sc / 8) << 10;
        s32 v;
        QueueCanvasToVramDmaCopy(self + 0x28bd8, 0x16, b, b + 0x20, ((isMode2 ? 2 : 3) * 5 + 1) << 10);
        v = scroll + (isMode2 ? -0x58 : -0x30);
        *(s32 *)(gScreens + 0xc8) = v;
        *(s32 *)(gScreens + 0xd0) = v;
        self[0x25dc] = 0;
    }
    return 1;
}
