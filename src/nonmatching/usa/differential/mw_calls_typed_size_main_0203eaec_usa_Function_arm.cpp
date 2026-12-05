typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_020c975c[];
void target_0200fba4(u8 *self);
void target_0203e838(u8 *self, u8 *button);
void target_0203e670(u8 *self, u8 *button);
void target_0203e504(u8 *self, u8 *button);
void target_0203fd00(u8 *self);
void target_0203fe00(u8 *self);
}

typedef s32 (*IsActiveFn)(u8 *obj);

#define CALL_ACTIVE(o) ((*(IsActiveFn *)(F(o, u8 *, 0) + 0x2c))(o))

extern "C" void main_0203eaec_usa_Function(u8 *self)
{
    target_0200fba4(self);
    if ((self[0x21] & 4) == 0) {
        u32 flags = target_020c975c[0x78] != 0 ? F(target_020c975c, u32, 8) : 0;
        s32 dir = 0;
        if (flags & 0x11) {
            dir++;
        }
        if (flags & 0x820) {
            dir--;
        }
        if (dir == 1) {
            target_0203e838(self, self + 0x93c4);
        } else if (dir == -1) {
            target_0203e670(self, self + 0x9254);
        }
    }
    s32 t = F(self, s32, 0x99ac);
    if (t != 0) {
        t++;
        F(self, s32, 0x99ac) = t;
        if (t == 0x1e) {
            if (CALL_ACTIVE(self + 0x93c4)) {
                target_0203e838(self, self + 0x93c4);
            } else if (CALL_ACTIVE(self + 0x9254)) {
                target_0203e670(self, self + 0x9254);
            } else if (CALL_ACTIVE(self + 0x89b4)) {
                target_0203e504(self, self + 0x89b4);
            } else if (CALL_ACTIVE(self + 0x8b24)) {
                target_0203e504(self, self + 0x8b24);
            } else if (CALL_ACTIVE(self + 0x8c94)) {
                target_0203e504(self, self + 0x8c94);
            } else if (CALL_ACTIVE(self + 0x8e04)) {
                target_0203e504(self, self + 0x8e04);
            } else if (CALL_ACTIVE(self + 0x8f74)) {
                target_0203e504(self, self + 0x8f74);
            } else {
                F(self, s32, 0x99ac) = -1;
            }
            F(self, s32, 0x99ac)++;
        }
    }
    target_0203fd00(self);
    target_0203fe00(self);
}
