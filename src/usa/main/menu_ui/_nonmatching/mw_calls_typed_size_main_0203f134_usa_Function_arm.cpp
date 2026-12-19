/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpShelf main_0203f134_usa_Function
#define SetControlVisibility target_0200ea20
#define gShelfHandlers target_020c1bf4
#define GetItemStatus target_0202a48c
#define _s32_div_f target_020b3f68
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define gNoCallback target_020bfc00
#define IsCreationHeaderValid target_0202da58
#define PushShownMotionKeyframe target_0200d75c
#define SetShelfMediaLook target_0203d36c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadCharacterDataFile target_0200897c
#define GetShelfSlotEntry target_0202a41c
#define IsSameCreation target_0202daa4
#define ClearMotion target_0200d814
#define LoadCreationHeaderFrom target_0202bd54
#define SetRomDirectory target_0200136c
#define AllocWithFlags target_02002730
#define MIi_CpuCopyFast target_020955c4
#define InitSpriteImage target_02009e34
#define InitSpriteImageAnimation target_0200a9fc
#define GetSpriteTileNumber target_0200aa84
#define DestructSpriteImage target_02009ec8
#define PlaceDisplayObjectAt target_0200ef78
#define PlaceDisplayObject target_0200ef44
#define OperatorNew target_02002840
#define GetShelfSlotY target_02040340
#define GetShelfSlotX target_020402fc
#define SetMotionOffset target_0200e560
#define IsCreationFromThisSave target_0202878c
#define OperatorDelete_02002878 target_02002878
#define ClearGameSlotTables target_02028b90
#define FillTilemapRange target_02008e20
#define SetTilemapCell target_020094f0
#define ScrollShelfBackground target_0203fd00
#define UpdateShelfPageArrows target_0203fe00
#define UpdateShelfPageTabs target_0203fe68
#define SetEntryAnimation target_02011960
#define MoveShelfSlotCursor target_0203ff2c
#define ClearGame target_0202e7c0
#define InitBlankRecord target_02031ebc
#define ClearComic target_020320d0
#define str_Menu_Shop_020c1fbc target_020c1fbc
#define str_ShopO_ShelfG_NCGR target_020c1fc8
#define str_ShopO_ShelfM_NCGR target_020c1fdc
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;

#define F(base, type, off) (*(type *)((u8 *)(base) + (off)))

extern "C" void SetRomDirectory(void *);
extern "C" s32 AllocWithFlags(s32, s32);
extern "C" void MIi_CpuCopyFast(void *, s32, s32);
extern "C" void InitSpriteImage(void *);
extern "C" void InitSpriteImageAnimation(void *);
extern "C" void SetSpriteAnimationIndex(void *, s32);
extern "C" s32 GetSpriteTileNumber(void *, s32, s32);
extern "C" void LoadCharacterDataFile(s32, void *, s32, s32, s32, s32);
extern "C" void DestructSpriteImage(void *);
extern "C" s16 GetShelfSlotEntry(s32, u32, s32);
extern "C" s32 GetItemStatus(s32, u32, s32);
extern "C" s32 IsCreationHeaderValid(void *);
extern "C" s32 IsSameCreation(void *, void *);
extern "C" u64 _s32_div_f(s32, s32);
extern "C" void PlaceDisplayObjectAt(void *, void *);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void ClearMotion(void *);
extern "C" void PushShownMotionKeyframe(void *, s32, s32, s32, s32, s32);
extern "C" void PlaceDisplayObject(void *, s32, s32);
extern "C" u8 *OperatorNew(s32);
extern "C" s32 LoadCreationHeaderFrom(void *, void *, u32, s32, s32, s32);
extern "C" s16 GetShelfSlotY(void *, s32, s32);
extern "C" s16 GetShelfSlotX(void *, s32, s32);
extern "C" void SetMotionOffset(void *, s32, s32);
extern "C" s32 IsCreationFromThisSave(s32, void *, s32);
extern "C" void SetShelfMediaLook(void *, void *, u32);
extern "C" void OperatorDelete_02002878(void *);
extern "C" void ClearGameSlotTables(s32, u32, s32, s32);
extern "C" void FillTilemapRange(void *, s32);
extern "C" void SetTilemapCell(s32, u32, u32, s32);
extern "C" void ScrollShelfBackground(void *);
extern "C" void UpdateShelfPageArrows(void *);
extern "C" void UpdateShelfPageTabs(void *);
extern "C" void SetEntryAnimation(void *, s32, s32);
extern "C" void MoveShelfSlotCursor(void *, s32);
extern "C" void ClearGame(void *);
extern "C" void InitBlankRecord(void *);
extern "C" void ClearComic(void *);

extern "C" u8 str_Menu_Shop_020c1fbc[];
extern "C" u8 str_ShopO_ShelfG_NCGR[];
extern "C" u8 str_ShopO_ShelfM_NCGR[];
extern "C" u8 gSaveManager[];
extern "C" u8 target_021c5d28[];
extern "C" u8 gShelfHandlers[];
extern "C" u8 gSaveWorkBuffer[];
extern "C" u8 gNoCallback[];
extern "C" u8 gSaveManagerHigh[];
extern "C" u8 target_021a0af8[];

#define RESULT_KIND(h, e) (F(e, u8, 0xE8) == 0 ? 0 : (IsCreationFromThisSave(h, e, 1) != 0 ? 1 : 2))
#define SET_KIND(o, k) (F(o, u8, 0x172) = (u8)((F(o, u8, 0x172) & ~6) | ((((u32)(u8)(k)) << 30) >> 29)))

/* Fills the shelf with the creations of one source (`mode` is Shelf.source,
 * `sel` the slot selected, `page` the page shown or -1 for the one with the
 * selection). Copies the save record to edit the order on, counts the pages
 * (the shop items' only as far as they are unlocked), picks the slot to
 * select, puts the strip on its page, and then goes through the slots: each
 * one that holds a creation gets its package look and its marks (an item
 * not obtained yet is locked; one that is also in the other storage is
 * marked when flagC is set). Last the extra slot, the background on main BG2
 * and the page tabs and arrows. */
extern "C" void SetUpShelf(u8 *self, s32 mode, s32 sel, s32 page, s32 bg, u8 flagA, u8 flagB, u8 flagC) {
    u8 buf[0xA4];
    s32 i;

    SetRomDirectory(str_Menu_Shop_020c1fbc);
    if (F(self, s32, 0x99E0) == 0) {
        F(self, s32, 0x99E0) = AllocWithFlags(0x3000, 0);
    }
    MIi_CpuCopyFast(gSaveManager, F(self, s32, 0x99E0), 0x3000);
    F(self, s32, 0x9988) = mode;
    F(self, s32, 0x9990) = sel;
    F(self, s32, 0xE4) = bg;
    F(self, u8, 0x99A0) = flagC;
    if (F(self, s32, 0x9988) == 1) {
        s32 y;
        InitSpriteImage(buf);
        F(buf, s32, 0x18) = F(self, s32, 0xD8);
        F(buf, s32, 0x1C) = F(self, s32, 0xDC);
        if (F(buf, s32, 0x1C) != 0) {
            InitSpriteImageAnimation(buf);
            SetSpriteAnimationIndex(buf, 0);
        }
        SetSpriteAnimationIndex(buf, 0x95);
        y = GetSpriteTileNumber(buf, 0, bg);
        y = F(self, u16, 0xE0) + y;
        switch (F(self, u32, 0x9984)) {
        case 0:
        case 1:
            LoadCharacterDataFile(0x18, str_ShopO_ShelfG_NCGR, y << 7, 0, 0x280, 0);
            break;
        case 2:
            LoadCharacterDataFile(0x18, str_ShopO_ShelfM_NCGR, y << 7, 0, 0x280, 0);
            break;
        }
        DestructSpriteImage(buf);
    }
    if ((u32)F(self, s32, 0x9988) <= 2) {
        F(self, s32, 0x9998) = 5;
    }
    if (F(self, u32, 0x9984) == 0 && F(self, s32, 0x9988) == 1) {
        for (i = 1; i < 5; i++) {
            if (gSaveManager[i + 0x2A82] == 0) {
                F(self, s32, 0x9998) = i;
                break;
            }
        }
    }
    F(self, s32, 0x998C) = page;
    if (flagA != 0) {
        F(self, s32, 0x9990) = -1;
    } else if (F(self, u8, 0x999E) != 0) {
        F(self, s32, 0x998C) = 0;
        F(self, s32, 0x9990) = F(self, s32, 0x9998) * 0x12;
    } else if (flagB != 0) {
        F(self, s32, 0x9990) = -1;
        for (i = 0; i < F(self, s32, 0x9998) * 0x12; i++) {
            switch (F(self, s32, 0x9988)) {
            case 0:
                if (GetShelfSlotEntry(F(self, s32, 0x99E0), F(self, u32, 0x9984), i) != 0) F(self, s32, 0x9990) = i;
                break;
            case 1:
                if (GetItemStatus(F(self, s32, 0x99E0), F(self, u32, 0x9984), i) != 0 &&
                    GetItemStatus(F(self, s32, 0x99E0), F(self, u32, 0x9984), i) != 3) F(self, s32, 0x9990) = i;
                break;
            case 2:
                if (IsCreationHeaderValid(target_021c5d28 + (i << 8)) != 0) F(self, s32, 0x9990) = i;
                break;
            }
            if (F(self, s32, 0x9990) != -1) break;
        }
        {
            s32 s = F(self, s32, 0x9990);
            if (s >= 0 && s < F(self, s32, 0x9998) * 0x12) {
                F(self, s32, 0x998C) = (s32)_s32_div_f(s, 0x12);
            }
        }
    }
    if (F(self, s32, 0x998C) == -1) {
        F(self, s32, 0x998C) = (s32)_s32_div_f(F(self, s32, 0x9990), 0x12);
    }
    F(self, s32, 0x8938) = F(gShelfHandlers, s32, 0x70);
    F(self, s32, 0x893C) = F(gShelfHandlers, s32, 0x74);
    PlaceDisplayObjectAt(self + 0x90E4, self + 0x89B4 + F(self, s32, 0x998C) * 0x170);
    F(self, s16, 0x999C) = GetShelfSlotEntry(F(self, s32, 0x99E0), F(self, u32, 0x9984), 0x5A);
    SetControlVisibility(self + 0x9534, F(self, u8, 0x999E));
    F(self, s16, 0x9548) = -0x20;
    F(self, s16, 0x954A) = 0x22;
    ClearMotion(self + 0x9558);
    PushShownMotionKeyframe(self + 0x9558, 0, -1, 0, 0, 1);
    PushShownMotionKeyframe(self + 0x9558, 0x20, -1, 0, 0, 1);
    PushShownMotionKeyframe(self + 0x9558, 0x40, -1, 0x40, 0, 1);
    F(self, s32, 0x95E8) = F(gShelfHandlers, s32, 0x18);
    F(self, s32, 0x95EC) = F(gShelfHandlers, s32, 0x1C);
    F(self, u8, 0x9560) &= ~2;
    PlaceDisplayObject(self + 0x8804, (s16)(-F(self, s32, 0x998C) * 0xD8), -2);

    u8 *tmp = 0;
    if (F(self, s32, 0x9988) == 2 && F(self, u8, 0x99A0) != 0) {
        tmp = OperatorNew(0x5B00);
        for (i = 0; i < 0x5B; i++) {
            LoadCreationHeaderFrom(gSaveManager, tmp + (i << 8), F(self, u32, 0x9984), 0, i, F(self, s32, 0x99E0));
        }
    }
    SetControlVisibility(self + 0x8524, 0);
    for (s32 n = 0; n < 0x5A; n++) {
        u8 *rec = self + n * 0x174;
        u8 *o = self + 0xE8 + n * 0x174;
        SetControlVisibility(o, 0);
        s32 q = (s32)_s32_div_f(n, 0x12);
        s32 r = (s32)(_s32_div_f(n, 0x12) >> 32);
        s16 b = GetShelfSlotY(self, r, q);
        F(rec, s16, 0xFC) = GetShelfSlotX(self, r, q);
        F(rec, s16, 0xFE) = b;
        ClearMotion(o + 0x24);
        SetMotionOffset(o, 0, 0);
        F(rec, u8, 0x1A4) = (u8)n;
        F(o, u8, 0x20) &= ~0x80;
        F(rec, u8 *, 0xF0) = self + 0x8804;
        F(o, u8, 0x172) &= ~0x20;
        F(o, u16, 0x164) &= ~0xC00;
        if (n >= F(self, s32, 0x9998) * 0x12) continue;
        if (F(self, s32, 0x9988) != 2) {
            u8 *e = gSaveWorkBuffer;
            if (LoadCreationHeaderFrom(gSaveManager, e, F(self, u32, 0x9984), F(self, s32, 0x9988), n, F(self, s32, 0x99E0)) == 0) continue;
            if (F(self, s32, 0x9990) == n) SetControlVisibility(self + 0x8524, 1);
            SetControlVisibility(o, 1);
            F(o, u8, 0x172) &= ~1;
            F(rec, u32, 0x144) = F(gNoCallback, u32, 0);
            F(rec, u32, 0x148) = F(gNoCallback, u32, 4);
            if (F(self, s32, 0x9988) == 1) {
                if (GetItemStatus(F(self, s32, 0x99E0), F(self, u32, 0x9984), n) != 3) {
                    u32 v = GetItemStatus(F(self, s32, 0x99E0), F(self, u32, 0x9984), n) == 1 ? 1 : 0;
                    F(o, u8, 0x172) = (u8)(((F(o, u8, 0x172) & ~8) | ((v << 31) >> 28)) & ~6);
                } else {
                    F(o, u8, 0x172) = (u8)((F(o, u8, 0x172) & ~8 & ~6) | 0x20);
                    F(o, u8, 0x20) |= 0x80;
                }
            } else {
                F(o, u8, 0x172) &= ~8;
                SET_KIND(o, RESULT_KIND(F(self, s32, 0x99E0), e));
            }
            SetShelfMediaLook(o, e, F(self, u32, 0x9984));
            if (F(self, u8, 0x99A0) != 0) {
                for (s32 k = 0; k < 0x5B; k++) {
                    if (IsSameCreation(e, target_021c5d28 + (k << 8)) != 0) F(o, u8, 0x172) |= 1;
                    if (F(self, u8, 0x99A1) != 0 && F(e, u8, 0xA5) == 3) F(o, u8, 0x172) |= 1;
                }
            }
        } else {
            u8 *e = target_021c5d28 + (n << 8);
            if (IsCreationHeaderValid(e) == 0) continue;
            if (F(self, s32, 0x9990) == n) SetControlVisibility(self + 0x8524, 1);
            SetControlVisibility(o, 1);
            F(o, u8, 0x172) &= ~1;
            SetShelfMediaLook(o, e, F(self, u32, 0x9984));
            SET_KIND(o, RESULT_KIND(F(self, s32, 0x99E0), e));
            F(rec, u32, 0x144) = F(gNoCallback, u32, 0);
            F(rec, u32, 0x148) = F(gNoCallback, u32, 4);
            if (F(self, u8, 0x99A0) != 0) {
                for (s32 k = 0; k < 0x5B; k++) {
                    if (IsCreationHeaderValid(tmp + (k << 8)) != 0 && IsSameCreation(e, tmp + (k << 8)) != 0) F(o, u8, 0x172) |= 1;
                    if (F(self, u8, 0x99A1) != 0 && F(e, u8, 0xA5) == 3) F(o, u8, 0x172) |= 1;
                }
            }
        }
    }
    if (tmp != 0) OperatorDelete_02002878(tmp);
    if (F(self, u8, 0x999E) != 0) {
        u8 *o = self + 0xE8 + F(self, s32, 0x9998) * 0x12 * 0x174;
        F(o, u8, 0x20) |= 0x80;
        F(o, s32, 0x5C) = F(gShelfHandlers, s32, 0x60);
        F(o, s32, 0x60) = F(gShelfHandlers, s32, 0x64);
        F(o, u8, 0xBC) = (u8)(F(self, s32, 0x9998) * 0x12);
        SetControlVisibility(o, 0);
        F(o, s32, 8) = 0;
        F(o, u8, 0x172) &= ~0x20;
        u8 *e = F(gSaveManagerHigh, u8 *, 0xB2C);
        if (e != 0) {
            SetControlVisibility(o, 1);
            F(o, u8, 0x20) &= ~0x80;
            SetShelfMediaLook(o, e, F(self, u32, 0x9984));
            SET_KIND(o, RESULT_KIND(F(self, s32, 0x99E0), e));
        }
        SetControlVisibility(self + 0x96A4, 0);
        ClearGameSlotTables(F(self, s32, 0x99E0), F(self, u32, 0x9984), 0x5A, F(self, s32, 0x9998));
    } else {
        SetControlVisibility(self + 0xE8 + F(self, s32, 0x9998) * 0x12 * 0x174, 0);
        if (((F(self, u8, 0x8544) >> 3) & 1) == 0) F(self, s32, 0x9990) = -1;
    }
    FillTilemapRange(target_021a0af8, 0);
    if (F(self, u32, 0x9984) == 0 && F(self, s32, 0x9988) == 1 && F(self, s32, 0xE4) != 0) {
        for (u32 row = 0; row < 0x12; row++) {
            for (u32 c = F(self, s32, 0x9998) * 0x1B + 2; c < (u32)(F(self, s32, 0x9998) * 0x1B + 5); c++) {
                SetTilemapCell(F(self, s32, 0xE4), c & 0x1F, (c >> 5) * 0x12 + row, 0);
            }
        }
    }
    ScrollShelfBackground(self);
    UpdateShelfPageArrows(self);
    UpdateShelfPageTabs(self);
    SetEntryAnimation(self + 0x90E4, 0, F(self, s32, 0x99A4));
    SetControlVisibility(self + 0x8524, 0);
    MoveShelfSlotCursor(self, F(self, s32, 0x9990));
    if (((F(self, u8, 0x8544) >> 3) & 1) == 0) {
        switch (F(self, u32, 0x9984)) {
        case 0: ClearGame(gSaveWorkBuffer); break;
        case 1: InitBlankRecord(gSaveWorkBuffer); break;
        case 2: ClearComic(gSaveWorkBuffer); break;
        }
    }
}
