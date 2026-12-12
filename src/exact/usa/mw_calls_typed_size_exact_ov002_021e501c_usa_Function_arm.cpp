/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitRecordMenuScene ov002_021e501c_usa_Function
#define SetControlVisibility target_0200ea20
#define LoadMenuScreenBackgrounds target_021e69a8
#define RefreshMenuEntryAndChildren target_021ea6d4
#define DynamicCast target_020b6384
#define CallSceneManagerFunc0202c1a4 target_020402b8
#define SetMenuDisplayStateAndZoom target_021e66e0
#define InitializeMenuSlotDisplay target_021e5b10
#define SetMenuEntryAnimationState target_021eb1ec
#define SetMenuPanelControlsVisibility target_021e751c
#define SelectMenuCategory target_021e7d4c
#define SelectSingleMenuOption target_021e7f88
#define ClearBuffer100 target_0202d760
#define CommitSaveWithWorkerSync target_0202c25c
#define ConfigureRecordMenuActions target_021e97e8
#define OpenRecordTileMenu target_021e907c
#define RefreshMenuEntryDisplay target_021e812c
#define SetSceneTransitionMode target_021e8fe4
#define ShowControlWithParams target_02012198
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
/* NAMES END */
#pragma always_inline on
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" {
void *DynamicCast(void *, void *, void *, int);
void CallSceneManagerFunc0202c1a4(void *);
void SetMenuDisplayStateAndZoom(void *, int, int, int);
void LoadMenuScreenBackgrounds(void *, int, int, int);
void SetControlVisibility(void *, int);
void InitializeMenuSlotDisplay(void *);
void SetMenuEntryAnimationState(void *, int, int);
void SetMenuPanelControlsVisibility(void *);
void SelectMenuCategory(void *, int, int);
void SelectSingleMenuOption(void *, int, int);
void RefreshMenuEntryAndChildren(void *, void *);
void ClearBuffer100(void *);
void CommitSaveWithWorkerSync(void *);
void ConfigureRecordMenuActions(void *, int, int);
void OpenRecordTileMenu(void *, int);
void RefreshMenuEntryDisplay(void *, int, int, int);
void SetSceneTransitionMode(void *, int);
void ShowControlWithParams(void *, int, int, int, int);
extern u8 target_020c0544[], target_020c0570[];
extern int target_021a2be0;
extern u8 target_021a5d24[];
extern int target_021a2c60;
extern int target_020c0b64;
extern u8 gSaveManagerHigh[];
extern u8 gSaveManager[];
extern u8 target_021ef7c0[];
}
struct Obj { void Release() { if (this) ClearBuffer100(this); } };
struct Pos { int x, y; };
#define B(o) ((u8 *)self + (o))
struct Self { u8 pad[0x1062c]; u8 sub[0x2dc44 - 0x1062c]; int state; u8 pad2[8]; u16 h50; };
#define STATE (self->state)

extern "C" void InitRecordMenuScene(Self *self, void *arg)
{
    u8 *obj = (u8 *)arg;
    if (obj) obj = (u8 *)DynamicCast(obj, target_020c0544, target_020c0570, -1);
    CallSceneManagerFunc0202c1a4(B(0x18128));
    if (!obj) return;
    u32 flags = *(u32 *)(obj + 0xc8);
    int a = (flags & 0x20) ? 1 : 0;
    int b = (flags & 0x10) ? 1 : 0;
    SetMenuDisplayStateAndZoom(self, STATE, a, b);
    LoadMenuScreenBackgrounds(self, STATE, a, b);
    if (a) {
        switch (STATE) {
        case 1:
            SetControlVisibility(B(0x17cb8), 0);
            break;
        case 2:
        case 3:
            InitializeMenuSlotDisplay(self);
            SetMenuEntryAnimationState(self, 1, 0);
            break;
        }
    }
    if (b) {
        SetMenuPanelControlsVisibility(self);
        switch (STATE) {
        case 1:
            SetControlVisibility(B(0x10274), 1);
            break;
        case 2:
            SelectMenuCategory(self, target_021a2be0, 1);
            SetControlVisibility(self->sub, 1);
            RefreshMenuEntryAndChildren(self, B(0x1062c));
            ((Obj *)target_021a5d24)->Release();
            if (target_021a2c60 == 0 && target_020c0b64 == 4 && gSaveManagerHigh[0xb08] != 0)
                CommitSaveWithWorkerSync(gSaveManager);
            break;
        case 3:
            SelectSingleMenuOption(self, target_021a2be0, 1);
            SetControlVisibility(self->sub, 1);
            RefreshMenuEntryAndChildren(self, B(0x1062c));
            ((Obj *)target_021a5d24)->Release();
            break;
        case 4:
            LoadMenuScreenBackgrounds(self, *(volatile int *)&STATE, a == 0, b == 0);
            ConfigureRecordMenuActions(self, 1, 1);
            break;
        case 7:
            OpenRecordTileMenu(self, 0);
            break;
        case 5:
            RefreshMenuEntryDisplay(self, 0, 0, 0);
            break;
        case 6:
            SetSceneTransitionMode(self, 0);
            break;
        }
    }
    target_020c0b64 = STATE;
    ShowControlWithParams(obj, 1, ((Self *)self)->h50, 1, 1);
    Pos pos = *(Pos *)(target_021ef7c0 + 0xf0);
    pos.y -= 0x70;
    *(Pos *)(obj + 0xb4) = pos;
}
