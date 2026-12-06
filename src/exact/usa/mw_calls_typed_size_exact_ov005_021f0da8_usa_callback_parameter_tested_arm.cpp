typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

union Point { struct { s32 x, y; }; s32 w[2]; };
struct Pos { s32 x, y; Pos(s32 x_, s32 y_) : x(x_), y(y_) {} };
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
typedef void (*Method)(void *, int);

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PT(base, o) (*(Point *)((u8 *)(base) + (o)))

extern "C" {
extern u8 target_020c94f4[];
extern u8 target_021a2760[];
extern u8 target_02204fa0[];
extern Callback target_02205238;
extern u8 target_02205fa0[];
extern u8 *target_021a2b90;
void target_01ff87cc(void *, int, int);
void target_0200aa2c(void *, int);
void target_0200c084(void *, void *);
void target_0200c250(void *, int, char *);
void *target_0200c3cc(void *, int);
void target_0200ea20(void *, int);
void target_0209561c(void *, int, int);
void target_021debec(char *, int, s32, int, int, int);
void target_021ef884(void *, int, int);
int target_021efa54(void *);
int target_021efb34(void *);
int target_021efb78(void *);
int target_021efbbc(void *);
void target_021efc30(void *, s32 *, s32 *);
s32 target_021efc68(void *);
int target_021f0774(void *);
s32 target_021f08d0(void *);
void target_021f1550(void *, int);
void target_021f15b0(void *);
void target_021f15f4(void *);
void target_021f46a4(void *);
void target_021fa5b0(void *, int);
void target_021fa784(void *, int);
void target_021fc004(void *, int, Pos);
void target_0220185c(void *, int, int, int);
void target_0220193c(void *);
void target_02201974(void *, void *, int, int, int, int);
void target_02201b00(void *, void *, Callback);
void target_02201bec(void *, int, int);
void target_022025a8(void *, int);
void target_02202a90(void *, int, int);
}

struct Btn { u8 raw[0x170]; };
#pragma always_inline on
static inline u8 *ButtonAt(u8 *self, int i) { return self + 0x11bcc + i * 0x170; }

extern "C" void ov005_021f0da8_usa_callback_parameter(u8 *self, int show, int reset, int skip) {
    if (skip != 0)
        return;
    int both = 0;
    if (show != 0 && reset != 0)
        both = 1;
    int none = 0;
    if (show == 0 && reset == 0)
        none = 1;
    if (show != 0) {
        target_02201bec(self, 1, 1);
        target_021fc004(self, 1, Pos(PT(target_02205fa0, 0x2b0).x, PT(target_02205fa0, 0x2b0).y - 0x70));
        target_0220193c(self);
        PT(self, 0x28dcc) = PT(target_02204fa0, 0x2d8);
        target_0220185c(self, 0xf, 1, 0);
        PT(self, 0x28de4) = PT(target_02204fa0, 0x810);
        target_0220185c(self, 0x12, 1, 0);
        target_0220185c(self, 0xf, 1, 1);
        if (reset != 0) {
            I32(self, 0x25f0) = 0;
            target_02202a90(self, 0, 1);
            u8 *g = target_021a2b90 + 0xf64;
            target_0209561c(g + 0x7c54, 0, 0x64);
            target_0209561c(g + 0xe948, 0, 0x1e);
            target_0209561c(g + 0x14b64, 0, 0x60);
            target_0209561c(g + 0x7cb8, 0, 0x64);
            target_0209561c(g + 0xe966, 0, 0x1e);
            target_0209561c(g + 0x14bc4, 0, 0x60);
        }
        target_021f1550(self, 1);
        target_021fa5b0(self, 1);
        target_021fa784(self, 0xe);
        I32(target_020c94f4, 0xc8) = -0x20;
        I32(target_020c94f4, 0xc4) = 0;
    }
    if (none != 0) {
        I32(target_020c94f4, 0xc8) = 0;
        I32(target_020c94f4, 0xd0) = 0;
    }
    if (both != 0 || none != 0)
        target_021ef884(self, show, reset);
    target_0200ea20(self + 0x6bec, none);
    target_0200ea20(self + 0x6cc4, none);
    target_0200ea20(self + 0x6d9c, none);
    target_021f46a4(self);
    if (show != 0) {
        target_022025a8(self, 8);
        target_0200ea20(self + 0x11af4, 1);
        target_0200ea20(ButtonAt(self, 0), 1);
        target_0200ea20(&((Btn *)ButtonAt(self, 0))[1], 1);
        target_0200ea20(self + 0x1810c, target_021f0774(self));
        *(s16 *)(self + 0x18120) = 0xdd;
        *(s16 *)(self + 0x18122) = 0x98;
        target_0200aa2c(self + 0x181d4, 0x61);
        Method *vt = *(Method **)(self + 0x28c14);
        u8 *strings = target_021a2760;
        vt[1](self + 0x28c00, 0);
        char text2[64];
        char text[64];
        int id = -1;
        if (target_021a2b90[0x1041] != 0) {
            id = 0x700ab;
        } else if (target_021efa54(self) != 0) {
            id = 0x700ab;
        } else if (target_021efb78(self) != 0) {
            id = 0x700aa;
        } else if (target_021efbbc(self) != 0) {
            id = 0x700ac;
            target_021debec(text, 0x40, target_021efc68(self), 2, 0, 0);
            target_0200c250(self + 0x28cc8, 0, text);
        } else if (target_021efb34(self) != 0) {
            s32 first = 0;
            s32 second = 0;
            id = 0x700ad;
            target_021efc30(self, &first, &second);
            target_021debec(text, 0x40, first, 2, 0, 0);
            target_021debec(text2, 0x40, second, 2, 0, 0);
            target_0200c250(self + 0x28cc8, 0, text);
            target_0200c250(self + 0x28cc8, 1, text2);
        }
        if (id >= 0) {
            target_0200c084(self + 0x28cc8, target_0200c3cc(strings, id));
            target_02201974(self, *(void **)(self + 0x28ccc), 0x80, 0x3c, 0x10, 1);
        }
        int id2;
        if (I32(target_021a2b90, 0x1bc4) <= 0) {
            id2 = 0x700a6;
        } else {
            id2 = 0x700a5;
            target_021debec(text, 0x40, target_021f08d0(self), 2, 0, 1);
            target_0200c250(self + 0x28cc8, 0, text);
        }
        if (id2 >= 0) {
            int x = 0x80;
            int w = 0x10;
            if (target_021f0774(self) != 0) {
                x = 0xbd;
                x += 2;
                w = 0x20;
            }
            target_0200c084(self + 0x28cc8, target_0200c3cc(strings, id2));
            target_02201974(self, *(void **)(self + 0x28ccc), x, 0x72, w, 1);
        }
        target_01ff87cc(self + 0x28bd8, 0x16, 0x20);
    }
    target_021f15b0(self);
    if (show != 0) {
        s32 state = I32(self, 0x25f0);
        int sel = 0;
        if (state == 0) {
        } else if (state == 1) {
            sel = 1;
        }
        target_02201b00(self, ButtonAt(self, sel), target_02205238);
        target_021f15f4(self);
    }
}
