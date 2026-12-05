typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS8(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define F16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" s32 target_021ec084(void *);
extern "C" u16 *target_02005950(void *, s32);
extern "C" s32 target_021e6d90(void *, s32);
extern "C" void target_02005bbc(void *, s32);
extern "C" void target_02005ba4(void *, s32);
extern "C" s32 target_020b3f68(s32, s32);
extern "C" void target_021de4e0(s32 *, s32, s32);
extern "C" void target_021e973c(void *);
extern "C" void target_021eb550(void *, s32);
extern "C" void target_021ea7ec(void *);
extern "C" void target_021eac94(void *);
extern "C" void target_021e8754(void *, void *);
extern "C" u8 target_020c97d8[];
extern "C" s32 target_021a2c48;
extern "C" u8 *target_021a2c50;
extern "C" s32 target_021a2bac;

#define SLOT(i, c) (target_021a2c50 + target_021a2bac * 0x114 + ((i) << 5) + (c))

extern "C" void ov018_021e8490_usa_Function(u8 *a, u8 *b)
{
    s32 t[4];
#define v0 t[0]
#define v4 t[1]
#define v8 t[2]
#define vc t[3]
    s32 id, diff, r;
    s32 hit, i, key;

    if (target_021ec084(a) != 0)
        return;
    if ((F8(a, 0x4b8d) >> 6) & 1)
        return;
    id = F8(b, 0x1e);
    diff = FS16(b, 0x10);
    diff = (s16)(*target_02005950(target_020c97d8, id) - diff);
    r = target_021e6d90(b, id);
    if (FS16(a, 0x26c2) == 1) {
        target_02005bbc(a + 0x23484, 0x56);
        v8 = target_020b3f68(diff + 0x60, 0xc);
        target_021de4e0(&v8, 0, 0xf);
        vc = F32(a, 0x2b74c) + v8;
        target_021de4e0(&vc, 0, 0x1f);
        hit = 0;
        if (target_021a2c48 != 4) {
            v4 = target_020b3f68(0x4a - r, 6);
            target_021de4e0(&v4, 0, 0x18);
            key = v4;
            target_021de4e0(&vc, 0, 0x1f);
            if (key == *(s8 *)(SLOT(target_021a2c48, vc) + 7)) {
                target_02005ba4(a + 0x2347c, 0x57);
                if (F8(a, 0x2b770) == 0) {
                    target_021e973c(a);
                    F8(a, 0x2b770) = 1;
                }
                *(s8 *)(SLOT(target_021a2c48, vc) + 7) = -1;
            }
        } else {
            v0 = target_020b3f68(0x4e - r, 0xb);
            target_021de4e0(&v0, 0, 0xd);
            key = v0;
            for (i = 0; i < 4; i++) {
                if (key != -1 && key == *(s8 *)(SLOT(i, vc) + 0x87)) {
                    if (F8(a, 0x2b770) == 0) {
                        target_021e973c(a);
                        F8(a, 0x2b770) = 1;
                    }
                    hit = 1;
                    *(s8 *)(SLOT(i, vc) + 0x87) = -1;
                }
            }
            if (hit) {
                target_02005ba4(a + 0x2347c, 0x57);
                target_021eb550(a, vc);
            }
        }
        target_021ea7ec(a);
        target_021eac94(a);
    }
    target_021e8754(a, b);
}
