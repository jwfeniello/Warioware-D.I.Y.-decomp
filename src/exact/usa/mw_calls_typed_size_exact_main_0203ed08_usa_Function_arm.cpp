/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleControlTouchHit main_0203ed08_usa_Function
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define HitTestControlAtAbsolutePos target_0204037c
#define PlaySoundEffect target_02005ba4
#define PositionKeyboardKeyControl target_0203ff2c
/* NAMES END */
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
s32 GetAbsoluteX(u8 *p);
s32 GetAbsoluteY(u8 *p);
s32 HitTestControlAtAbsolutePos(Self *self, u8 *obj);
void PlaySoundEffect(u8 *p, s32 v);
void PositionKeyboardKeyControl(Self *self, s32 idx);
}

extern "C" void HandleControlTouchHit(Self *self, u8 *obj)
{
    s32 old = self->sel;
    s32 x = 0;
    s32 y = 0;
    if (F(obj, u8 *, 8) != 0) {
        x = GetAbsoluteX(F(obj, u8 *, 8));
        y = GetAbsoluteY(F(obj, u8 *, 8));
    }
    F(obj, s16, 0x14) = -x;
    F(obj, s16, 0x16) = -y;
    self->sel = HitTestControlAtAbsolutePos(self, obj);
    if (self->sel != old) {
        PlaySoundEffect(self->sound, 0xea);
    }
    PositionKeyboardKeyControl(self, self->sel);
}
