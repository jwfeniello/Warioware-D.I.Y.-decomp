/* WarioWare D.I.Y., ARM946E-S. */
typedef int s32;
typedef unsigned char u8;

extern "C" s32 target_02030ad8(s32, s32);
extern "C" s32 target_022063dc(void *);
extern "C" s32 target_02206698(void *);
extern "C" s32 target_021cb850;
extern "C" void target_0200ee2c(void *, s32);
extern "C" void target_0200ef78(void *, void *);
extern "C" void target_02011960(void *, s32, s32);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};

struct Widget_21fccf0 {
    u8 data[0x170];
};

struct Scene_21fccf0 {
    u8 pad_0[0x2dd4];
    u8 active : 1;
    u8 pad_2dd5[0x2f18 - 0x2dd5];
    Widget_21fccf0 widgets[20];
    u8 pad_4bd8[0x148b8 - 0x4bd8];
    Widget_21fccf0 entries[6];
    Object_0200ea20 member_15158;
    u8 pad_15159[0x2b76c - 0x15159];
    s32 selected;
};

extern "C" void ov019_021fccf0_usa_field_method_members_raw(Scene_21fccf0 *self)
{
    s32 ctx;
    s32 notFound;
    s32 found;
    s32 left;
    s32 right;
    s32 last;
    s32 i;

    self->active = 1;
    s32 &g = target_021cb850;
    ctx = g;
    notFound = target_02030ad8(ctx, self->selected) == 0;
    found = notFound == 0;
    target_0200ee2c(&self->widgets[0], found);
    target_0200ee2c(&self->widgets[3], found && target_02206698(self) == 0);
    target_0200ee2c(&self->widgets[4], 0);
    target_0200ee2c(&self->widgets[5], notFound && target_02206698(self) == 0);
    target_0200ee2c(&self->widgets[6], 0);
    target_0200ee2c(&self->widgets[16], found && target_02206698(self) == 0);

    left = 0;
    if (self->selected >= 1 && (target_02030ad8(ctx, self->selected) != 0 || target_02030ad8(ctx, self->selected - 1) != 0)) {
        left = 1;
    }
    right = 0;
    if (self->selected <= 4 && (target_02030ad8(ctx, self->selected) != 0 || target_02030ad8(ctx, self->selected + 1) != 0)) {
        right = 1;
    }
    last = 0;
    if (self->selected <= 4 && target_02030ad8(ctx, self->selected) != 0 && target_02030ad8(ctx, self->selected + 1) == 0) {
        last = 1;
    }
    target_0200ee2c(&self->widgets[17], target_022063dc(self) == 0 && left);
    target_0200ee2c(&self->widgets[18], target_022063dc(self) == 0 && right);
    target_0200ee2c(&self->widgets[19], target_022063dc(self) == 0 && last);
    target_02011960(&self->widgets[16], 0, 0);

    if (target_02206698(self) != 0) {
        target_0200ee2c(&self->widgets[0], 0);
        if (target_02030ad8(g, self->selected) == 0) {
            self->member_15158.method_0200ea20(0);
            for (i = 0; i < 6; i++) {
                if (target_02030ad8(g, i) != 0) {
                    self->selected = i;
                    target_0200ee2c(&self->widgets[4], 1);
                    self->member_15158.method_0200ea20(1);
                    target_0200ef78(&self->member_15158, &self->entries[self->selected]);
                    target_0200ee2c(&self->widgets[0], 1);
                    break;
                }
            }
        } else {
            target_0200ee2c(&self->widgets[4], 1);
            target_0200ee2c(&self->widgets[0], 1);
        }
    }
    target_02011960(&self->member_15158, 0, 0);
}
