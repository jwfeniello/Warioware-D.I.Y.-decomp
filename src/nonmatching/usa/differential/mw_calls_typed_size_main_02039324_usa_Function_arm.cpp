typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_021a0b48[];
void target_01ff87cc(void *, int, int);
void target_0200ee98(void *);
void target_0200d814(void *);
void target_0200d75c(void *, int, int, int, int, int);
void target_0200906c(void *, int, int, int, int, void *, int, int);
void target_02009770(void *, int, int, int, int, int);
}

typedef void (*Method)(void *, int);

extern "C" void main_02039324_usa_Function(u8 *obj, int value) {
    U8(obj, 0x23e4) = 2;
    (*(Method *)(PTR(obj, 0x23b4) + 4))(obj + 0x23a0, 1);
    target_01ff87cc(obj + 0x233c, 0x26, 0x200);
    if (value == 0) {
        if (I32(obj, 0x23d4) == 0)
            I32(obj, 0x23d4) = I32(obj, 0x23c8);
        I32(obj, 0x23c8) = value;
        I32(obj, 0x23cc) = value;
        return;
    }
    I32(obj, 0x23dc) = 2;
    I32(obj, 0x23e0) = 1;
    target_0200ee98(obj + 0xe14);
    int cur = S16(obj, 0xe2a);
    if (cur == 0x20) {
        I32(obj, 0x23c8) = value;
        I32(obj, 0x23cc) = value;
        target_0200d814(obj + 0xe38);
        int flag;
        if (U8(obj, 0x23e5) && I32(obj, 0x23cc) == I32(obj, 0x23d0))
            flag = 1;
        else
            flag = 0;
        target_0200906c(target_021a0b48, 0, 0x14, 0x20, 4, obj + 0x238c, 0, flag << 2);
        target_02009770(target_021a0b48, 4, 0x15, 0xd010, 0x1b, 3);
        return;
    }
    u16 a = (u16)((0x20 - cur) / 4);
    u16 b = (u16)(a + 4);
    I32(obj, 0x23d4) = value;
    S16(obj, 0xe28) = 2;
    S16(obj, 0xe2a) = 0;
    if (a < 1)
        a = 1;
    S16(obj, 0xe4e) = cur;
    target_0200d814(obj + 0xe38);
    target_0200d75c(obj + 0xe38, 0, -1, 0, cur, 1);
    target_0200d75c(obj + 0xe38, a, -1, 0, 0x1f, 0);
    target_0200d75c(obj + 0xe38, b, -1, 0, 0x20, 0);
}
