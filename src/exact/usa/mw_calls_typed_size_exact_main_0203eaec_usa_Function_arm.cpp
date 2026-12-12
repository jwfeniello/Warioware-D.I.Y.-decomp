/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateKeyboardPageScroll main_0203eaec_usa_Function
#define UpdateKeyboardDragSprite target_0203e504
#define NextPage target_0203e838
#define UpdateSliderControlDrag target_0203e670
#define SetBgScrollFromWidgetC4 target_0200fba4
#define CopyTilemapRowAtPosition target_0203fd00
#define UpdateKeyboardPageArrows target_0203fe00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

struct Button {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual s32 IsActive();
    u8 pad[0x170 - 4];
};

struct Input {
    u8 pad0[8];
    u32 flags;
    u8 pad1[0x78 - 0xc];
    u8 valid;
};

struct Self {
    u8 pad0[0x21];
    u8 b0 : 2;
    u8 locked : 1;
    u8 b3 : 5;
    u8 pad1[0x89b4 - 0x22];
    Button buttons[8];
    u8 pad2[0x99ac - (0x89b4 + 8 * 0x170)];
    s32 timer;
};

extern "C" {
extern Input target_020c975c;
void SetBgScrollFromWidgetC4(Self *self);
void NextPage(Self *self, Button *button);
void UpdateSliderControlDrag(Self *self, Button *button);
void UpdateKeyboardDragSprite(Self *self, Button *button);
void CopyTilemapRowAtPosition(Self *self);
void UpdateKeyboardPageArrows(Self *self);
}

#define CALL_ACTIVE(o) ((o)->IsActive())

extern "C" void UpdateKeyboardPageScroll(Self *self)
{
    SetBgScrollFromWidgetC4(self);
    if (!self->locked) {
        u32 flags = target_020c975c.valid != 0 ? target_020c975c.flags : 0;
        s32 dir = 0;
        if (flags & 0x11) {
            dir++;
        }
        if (flags & 0x820) {
            dir--;
        }
        if (dir == 1) {
            NextPage(self, &self->buttons[7]);
        } else if (dir == -1) {
            UpdateSliderControlDrag(self, &self->buttons[6]);
        }
    }
    if (self->timer != 0) {
        if (++self->timer == 0x1e) {
            if (CALL_ACTIVE(&self->buttons[7])) {
                NextPage(self, &self->buttons[7]);
            } else if (CALL_ACTIVE(&self->buttons[6])) {
                UpdateSliderControlDrag(self, &self->buttons[6]);
            } else if (CALL_ACTIVE(&self->buttons[0])) {
                UpdateKeyboardDragSprite(self, &self->buttons[0]);
            } else if (CALL_ACTIVE(&self->buttons[1])) {
                UpdateKeyboardDragSprite(self, &self->buttons[1]);
            } else if (CALL_ACTIVE(&self->buttons[2])) {
                UpdateKeyboardDragSprite(self, &self->buttons[2]);
            } else if (CALL_ACTIVE(&self->buttons[3])) {
                UpdateKeyboardDragSprite(self, &self->buttons[3]);
            } else if (CALL_ACTIVE(&self->buttons[4])) {
                UpdateKeyboardDragSprite(self, &self->buttons[4]);
            } else {
                self->timer = -1;
            }
            self->timer++;
        }
    }
    CopyTilemapRowAtPosition(self);
    UpdateKeyboardPageArrows(self);
}
