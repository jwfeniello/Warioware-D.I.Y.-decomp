/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetTouchMotion main_0203e2dc_usa_Function
#define GetTouchHistoryEntry target_02005950
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern u8 target_020c97d8[];
s16 *GetTouchHistoryEntry(u8 *table, s32 idx);
void UpdateAnimationTimer(u8 *p);
void StartWidgetMotionDefault(u8 *p, s32 time, s32 a, s32 x, s32 y, s32 mode);
}

class Actor {
public:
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
    u8 body[0x16c];
};

struct Obj {
    u8 pad[0x1e];
    u8 pal;
    u8 pad1f[2];
    u8 f21_0 : 6;
    u8 visible : 1;
    u8 f21_7 : 1;
    u8 pad22[2];
    u8 anim[0x14];
    s16 x;
    s16 y;
    u8 pad3c[0xbc - 0x3c];
    u8 idx;
};

struct Scene {
    u8 pad[0x89b4];
    Actor actors[8];
    u8 pad9534[0x9990 - 0x9534];
    s32 cur;
    u8 pad9994[0x999f - 0x9994];
    u8 enabled;
    u8 pad99a0[8];
    s32 delay;
    s32 changed;
    Actor *active;
};

extern "C" void UpdateWidgetTouchMotion(Scene *self, Obj *obj)
{
    if (self->enabled == 0) {
        return;
    }
    if (obj->visible == 0) {
        return;
    }
    if (self->cur != obj->idx) {
        return;
    }
    if (self->delay <= 2) {
        self->delay++;
        return;
    }
    Actor *prev = self->active;
    if (self->actors[7].IsActive()) {
        self->active = &self->actors[7];
    } else if (self->actors[6].IsActive()) {
        self->active = &self->actors[6];
    } else if (self->actors[0].IsActive()) {
        self->active = &self->actors[0];
    } else if (self->actors[1].IsActive()) {
        self->active = &self->actors[1];
    } else if (self->actors[2].IsActive()) {
        self->active = &self->actors[2];
    } else if (self->actors[3].IsActive()) {
        self->active = &self->actors[3];
    } else if (self->actors[4].IsActive()) {
        self->active = &self->actors[4];
    } else {
        self->active = 0;
    }
    if (self->active != prev) {
        self->changed = 1;
    }
    s32 c = obj->pal;
    s32 x = GetTouchHistoryEntry(target_020c97d8, c)[0];
    s32 y = GetTouchHistoryEntry(target_020c97d8, c)[1];
    s32 cx = obj->x;
    s32 cy = obj->y;
    UpdateAnimationTimer(obj->anim);
    StartWidgetMotionDefault(obj->anim, 0, -1, cx, cy, 4);
    StartWidgetMotionDefault(obj->anim, 4, -1, x, y, 0);
}
