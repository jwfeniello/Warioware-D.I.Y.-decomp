/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragEditorAreaSelection ov019_021f0858_usa_Function
#define gTouchInput target_020c97d8
#define GetTouchHistoryEntry target_02005950
#define gKeyInput target_020c975c
#define GetTouchYInEditorControl target_021f0b50
#define GetTouchXOnDisplayObject target_0200e268
#define GetTouchYOnDisplayObject target_0200e290
#define SnapEditorRegionToGrid target_021fd3ac
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Obj {
    u8 pad0[0x10];
    s16 baseY;
    u8 pad12[0x1e - 0x12];
    u8 index;
    u8 pad1f[2];
    u8 bits0 : 6;
    u8 visible : 1;
    u8 bits7 : 1;
    u8 pad22[0x54 - 0x22];
    s16 offsetX;
    s16 offsetY;
};

struct Rec {
    u8 pad0[0x58];
    s32 x;
    s32 y;
    u8 pad60[0x84 - 0x60];
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u8 pad94[0x2a14 - 0x94];
};

struct Sub {
    Rec recs[16];
};

struct Self {
    u8 pad0[0x2b730];
    s32 mode;
    u8 pad2b734[0x2b768 - 0x2b734];
    s32 current;
    u8 pad2b76c[0x2b7f4 - 0x2b76c];
    s32 value;
    u8 pad2b7f8[0x2b82c - 0x2b7f8];
    u8 enabled;
    u8 pad2b82d;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    s16 baseLeft;
    s16 baseTop;
    s16 baseRight;
    s16 baseBottom;
    u8 attached;
    u8 pad2b83f[0x2b99c - 0x2b83f];
    Sub sub;
};

#define G_FLAGS() (gKeyInput[0x78] ? *(u32 *)gKeyInput : 0u)

extern "C" {
extern u8 gKeyInput[];
extern u8 gTouchInput[];
s32 GetTouchXOnDisplayObject(Obj *obj);
s32 GetTouchYOnDisplayObject(Obj *obj);
u16 *GetTouchHistoryEntry(void *table, s32 index);
s32 GetTouchYInEditorControl(Obj *obj, s32 index);
void SnapEditorRegionToGrid(Self *self);
void SetMicrogameObjectPosAndUpdateOthers(Sub *p, s32 idx, s32 x, s32 y);
void SubmitMicrogameObjectPosition(Sub *p, s32 idx, s32 v, s32 z);
void ResetEditorIdleTimer(Self *self);

/* Every frame while an area question's stage is touched: stretches the new
 * area to the stylus or, when the touch began on the area, moves it and the
 * previewed object along. With L or R held it keeps to the 8-pixel grid. */
void DragEditorAreaSelection(Self *self, Obj *obj)
{
    if (!obj->visible || self->enabled == 0)
        return;
    if (self->attached == 0) {
        self->right = GetTouchXOnDisplayObject(obj) + 0x60;
        self->bottom = GetTouchYOnDisplayObject(obj) + 0x40;
        if (G_FLAGS() & 0x300)
            SnapEditorRegionToGrid(self);
    } else {
        s32 a, b;
        s32 idx = obj->index;
        a = obj->offsetX;
        b = obj->baseY;
        self->left = self->baseLeft + (s16)(*GetTouchHistoryEntry(gTouchInput, idx) - b) - a;
        a = obj->offsetX;
        b = obj->baseY;
        self->right = self->baseRight + (s16)(*GetTouchHistoryEntry(gTouchInput, idx) - b) - a;
        a = obj->offsetY;
        self->top = self->baseTop + GetTouchYInEditorControl(obj, idx) - a;
        a = obj->offsetY;
        self->bottom = self->baseBottom + GetTouchYInEditorControl(obj, idx) - a;
        if (G_FLAGS() & 0x300) {
            s32 x = self->left;
            s32 y = self->top;
            s32 d = (s16)((x + 4) & ~7) - x;
            self->left = x + d;
            self->right = self->right + d;
            s32 e = (s16)((y + 4) & ~7) - y;
            self->top = self->top + e;
            self->bottom = self->bottom + e;
        }
        switch (self->mode) {
        case 9:
        case 0x2d: {
            u16 *p = GetTouchHistoryEntry(gTouchInput, idx);
            u16 *q = GetTouchHistoryEntry(gTouchInput, idx + 1);
            s32 dy = (s32)((u32)(p[1] - q[1]) << 16);
            s32 y = self->sub.recs[self->current].y;
            p = GetTouchHistoryEntry(gTouchInput, idx);
            q = GetTouchHistoryEntry(gTouchInput, idx + 1);
            s32 dx = (s32)((u32)(p[0] - q[0]) << 16);
            SetMicrogameObjectPosAndUpdateOthers(&self->sub, self->current,
                self->sub.recs[self->current].x + (dx >> 4), y + (dy >> 4));
            SubmitMicrogameObjectPosition(&self->sub, self->current, self->value, 0);
            break;
        }
        case 0x33:
            self->sub.recs[self->current].left = self->left;
            self->sub.recs[self->current].top = self->top;
            self->sub.recs[self->current].right = self->right;
            self->sub.recs[self->current].bottom = self->bottom;
            break;
        }
    }
    ResetEditorIdleTimer(self);
}
}
