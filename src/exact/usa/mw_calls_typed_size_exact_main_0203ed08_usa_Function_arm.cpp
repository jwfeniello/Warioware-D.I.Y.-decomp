typedef unsigned char u8;
typedef short s16;
typedef int s32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

struct Self {
    u8 pad0[0xc0];
    u8 sound[0x9994 - 0xc0];
    s32 sel;
};

extern "C" {
s32 target_0200eed4(u8 *p);
s32 target_0200eeec(u8 *p);
s32 target_0204037c(Self *self, u8 *obj);
void target_02005ba4(u8 *p, s32 v);
void target_0203ff2c(Self *self, s32 idx);
}

extern "C" void main_0203ed08_usa_Function(Self *self, u8 *obj)
{
    s32 old = self->sel;
    s32 x = 0;
    s32 y = 0;
    if (F(obj, u8 *, 8) != 0) {
        x = target_0200eed4(F(obj, u8 *, 8));
        y = target_0200eeec(F(obj, u8 *, 8));
    }
    F(obj, s16, 0x14) = -x;
    F(obj, s16, 0x16) = -y;
    self->sel = target_0204037c(self, obj);
    if (self->sel != old) {
        target_02005ba4(self->sound, 0xea);
    }
    target_0203ff2c(self, self->sel);
}
