typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_020c97d8[];
s16 *target_02005950(u8 *table, s32 idx);
void target_0200d814(u8 *p);
void target_0200d75c(u8 *p, s32 time, s32 a, s32 x, s32 y, s32 mode);
}

typedef s32 (*IsActiveFn)(u8 *obj);

#define CALL_ACTIVE(o) ((*(IsActiveFn *)(F(o, u8 *, 0) + 0x2c))(o))

extern "C" void main_0203e2dc_usa_Function(u8 *self, u8 *obj)
{
    if (self[0x999f] == 0) {
        return;
    }
    if ((obj[0x21] & 0x40) == 0) {
        return;
    }
    if (F(self, s32, 0x9990) != obj[0xbc]) {
        return;
    }
    if (F(self, s32, 0x99a8) <= 2) {
        F(self, s32, 0x99a8)++;
        return;
    }
    u8 *prev = F(self, u8 *, 0x99b0);
    if (CALL_ACTIVE(self + 0x93c4)) {
        F(self, u8 *, 0x99b0) = self + 0x93c4;
    } else if (CALL_ACTIVE(self + 0x9254)) {
        F(self, u8 *, 0x99b0) = self + 0x9254;
    } else if (CALL_ACTIVE(self + 0x89b4)) {
        F(self, u8 *, 0x99b0) = self + 0x89b4;
    } else if (CALL_ACTIVE(self + 0x8b24)) {
        F(self, u8 *, 0x99b0) = self + 0x8b24;
    } else if (CALL_ACTIVE(self + 0x8c94)) {
        F(self, u8 *, 0x99b0) = self + 0x8c94;
    } else if (CALL_ACTIVE(self + 0x8e04)) {
        F(self, u8 *, 0x99b0) = self + 0x8e04;
    } else if (CALL_ACTIVE(self + 0x8f74)) {
        F(self, u8 *, 0x99b0) = self + 0x8f74;
    } else {
        F(self, u8 *, 0x99b0) = 0;
    }
    if (F(self, u8 *, 0x99b0) != prev) {
        F(self, s32, 0x99ac) = 1;
    }
    s32 c = obj[0x1e];
    s32 x = target_02005950(target_020c97d8, c)[0];
    s32 y = target_02005950(target_020c97d8, c)[1];
    s32 cx = F(obj, s16, 0x38);
    s32 cy = F(obj, s16, 0x3a);
    target_0200d814(obj + 0x24);
    target_0200d75c(obj + 0x24, 0, -1, cx, cy, 4);
    target_0200d75c(obj + 0x24, 4, -1, x, y, 0);
}
