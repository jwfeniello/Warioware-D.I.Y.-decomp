typedef unsigned char u8;
typedef short s16;
typedef int s32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
s32 target_0200eed4(u8 *p);
s32 target_0200eeec(u8 *p);
s32 target_0204037c(u8 *self, u8 *obj);
void target_02005ba4(u8 *p, s32 v);
void target_0203ff2c(u8 *self, s32 idx);
}

extern "C" void main_0203ed08_usa_Function(u8 *self, u8 *obj)
{
    s32 x = 0;
    s32 y = 0;
    s32 old = F(self, s32, 0x9994);
    if (F(obj, u8 *, 8) != 0) {
        x = target_0200eed4(F(obj, u8 *, 8));
        y = target_0200eeec(F(obj, u8 *, 8));
    }
    F(obj, s16, 0x14) = -x;
    F(obj, s16, 0x16) = -y;
    s32 sel = target_0204037c(self, obj);
    F(self, s32, 0x9994) = sel;
    if (sel != old) {
        target_02005ba4(self + 0xc0, 0xea);
    }
    target_0203ff2c(self, F(self, s32, 0x9994));
}
