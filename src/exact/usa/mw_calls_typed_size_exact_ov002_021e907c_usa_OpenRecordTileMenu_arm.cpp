/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordTileMenu ov002_021e907c_usa_OpenRecordTileMenu
#define SetControlVisibility target_0200ea20
#define SeekControlAnimationToEnd target_0200e360
#define SetEntryAnimation target_02011960
#define GetItemStatus target_0202a48c
#define SetMenuPanelControlsVisibility target_021e751c
#define SetMenuSecondaryActionButtons target_021e9fe4
#define RefreshMenuEntryAndChildren target_021ea6d4
#define IsMenuUnlockFlagSet target_021e9774
#define GetSaveRecordTableEntry target_0202a41c
#define UpdateSelectedEntryActions target_021e9494
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
#define RestartControlAnimation target_0200f274
#define gNoCallback target_020bfc00
#define gSaveManager target_021a2d24
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Pair8 {
    u32 a;
    u32 b;
};

extern "C" {
void SetMenuPanelControlsVisibility(u8 *self);
void SetMenuSecondaryActionButtons(u8 *self, int a, int b, Pair8 p);
void RefreshMenuEntryAndChildren(u8 *self, u8 *p);
void SetControlVisibility(u8 *p, int v);
int IsMenuUnlockFlagSet(u8 *self, int idx);
void SetEntryAnimation(u8 *p, int v, int w);
int GetSaveRecordTableEntry(u8 *save, int a, int idx);
void UpdateSelectedEntryActions(u8 *self, int arg);
void SeekControlAnimationToEnd(u8 *p);
int IsTutorialScriptDone(u8 *p);
void *GetMessageString(u8 *p, u32 id);
void SetMenuMessageTextExpanded(u8 *p, void *r);
int GetItemStatus(u8 *save, int a, int idx);
void RestartControlAnimation(u8 *p, int v);

extern Pair8 gNoCallback;
struct SaveData {
    u8 pad0[0x2a82];
    u8 tiles[22];
    u8 pad2a98[0x2ab6 - 0x2a98];
    u16 x2ab6;
    u8 pad2ab8[4];
    u16 x2abc;
};
extern SaveData gSaveManager;
extern u8 target_021cc990[];
extern u8 gMessageBank[];
extern u8 target_021ef7c0[];
}

struct Vec { s32 v[2]; };
struct Bits { u8 lo : 3; u8 f : 1; u8 hi : 4; };
#define SAVE (*save)
#define CFG target_021ef7c0
#define B(off) (*(u8 *)(self + (off)))
#define W(off) (*(s32 *)(self + (off)))
struct Tile { u8 d[0x170]; };
#define TILE(i) ((u8 *)&((Tile *)(self + 0xb044))[i])
#define TILEFLAG(i) ((u8 *)&((Tile *)(self + 0xd5a4))[i])
#define STATE W(0x2dc4c)

extern "C" void OpenRecordTileMenu(u8 *self, int arg)
{
    int i;
    SaveData *save = &gSaveManager;

    u8 any;

    SetMenuPanelControlsVisibility(self);
    SetMenuSecondaryActionButtons(self, 1, 7, gNoCallback);
    RefreshMenuEntryAndChildren(self, self + 0x1062c);
    SetControlVisibility(self + 0xaf6c, 1);
    any = 0;

    for (i = 0; i < 22; i++) {
        u8 v = SAVE.tiles[i];
        int forced;
        (self + i)[0x2dc54] = v >= 1;
        forced = v == 2;
        if (forced)
            forced = IsMenuUnlockFlagSet(self, i) == 0;
        SetEntryAnimation(TILE(i), forced ? 1 : v, 0);
        SetControlVisibility(TILEFLAG(i), v == 1);
    }

    for (i = 9; i <= 13; i++) {
        u8 *p = self + i + 0x2dc54;
        int j;
        (self + i)[0x2dc54] = 0;

        for (j = 0; j < 18; j++) {
            if (GetSaveRecordTableEntry((u8 *)&SAVE, 0, j + (i - 9) * 18) != 0) {
                *p = 1;
                any = 1;
                break;
            }
        }
        SetEntryAnimation(TILE(i), *p ? 2 : 1, 0);
        SetControlVisibility(TILEFLAG(i), 0);
    }

    for (i = 14; i <= 17; i++) {
        (self + i)[0x2dc54] = any;
        SetEntryAnimation(TILE(i), any ? 2 : 1, 0);
        SetControlVisibility(TILEFLAG(i), 0);
    }

    for (i = 18; i <= 21; i++) {
        if (((Bits *)(self + i * 0x170 + 0xb064))->f == 0)
            SetControlVisibility(TILEFLAG(i), 0);
    }

    UpdateSelectedEntryActions(self, arg);
    SeekControlAnimationToEnd(self + 0xcfe4);
    SeekControlAnimationToEnd(self + 0x10c2c);
    SeekControlAnimationToEnd(self + 0x10d9c);
    SeekControlAnimationToEnd(self + 0x10f0c);

    if (IsTutorialScriptDone(target_021cc990)) {
        void *r = GetMessageString(gMessageBank, 0x50034);
        SetMenuMessageTextExpanded(self + 0x23e8, r);
    }

    STATE = 0;
    if (SAVE.tiles[5] == 0) {
        int ok = 1;
        for (i = 0; i < 90; i++) {
            if (GetItemStatus((u8 *)&SAVE, 0, i) == 0 || GetItemStatus((u8 *)&SAVE, 0, i) == 3) {
                ok = 0;
                break;
            }
        }
        if (ok)
            STATE = 5;
    } else if (SAVE.tiles[6] == 0) {
        if (SAVE.x2ab6 >= *(s32 *)(CFG + 4))
            STATE = 6;
    } else if (((Bits *)(self + 0x2dc53))->f == 0 && ((Bits *)(self + 0x2dc53))->f == 0) {

        if (SAVE.x2abc >= *(s32 *)(CFG + 0))
            STATE = 0x12;
    }

    if (STATE != 0) {
        RestartControlAnimation(self + 0x38, 0x10);
        Vec t;
        t.v[0] = *(s32 *)(CFG + 0xd8);
        t.v[1] = *(s32 *)(CFG + 0xdc) - 0x70;
        *(Vec *)(self + 0xec) = t;
        B(0x58) |= 0x80;
    }
}
