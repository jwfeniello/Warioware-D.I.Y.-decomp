typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern const s16 target_020ba9c0[];
extern s32 target_022089dc[];
void target_021ea514(s32 *p, s32 lo, s32 hi);
void target_0200e560(u8 *p, s16 x, s16 y);
u32 target_0202d690(u8 *p, int a, int b);
int target_021e389c(u32 v, int a, int b);
void target_01ffc2e4(u8 *p, s32 v);
void target_01ffd0e0(u8 *p, s32 v);
void target_01ffdcbc(u8 *p, s32 a, s32 b, int c);
}

#define W(off) (*(s32 *)(o + (off)))
#define H(off) (*(s16 *)(o + (off)))
#define SIN(i) target_020ba9c0[(i) * 2]
#define COS(i) target_020ba9c0[(i) * 2 + 1]
#define PLACE()                                                                   \
    target_0200e560(o + 0xf5b8, (s16)(W(0x2b840) / 4096), (s16)(W(0x2b844) / 4096))

extern "C" void ov019_021ea204_usa_AdvanceEditorMotionPathPreview(u8 *o)
{
    switch (W(0x2b730)) {
    case 0x27: {
        int i = (u16)(W(0x2b81c) * 0x2000 + 0xc000) >> 4;
        W(0x2b840) += (COS(i) * 0x1800) / 4096;
        W(0x2b844) += (SIN(i) * 0x1800) / 4096;
        target_021ea514((s32 *)(o + 0x2b844), -0x60000, 0x60000);
        PLACE();
        break;
    }
    case 0x28: {
        u8 *row = o + 0x2b7a0 + W(0x2b7ec) * 12;
        s32 speed = target_022089dc[W(0x2b820)];
        if (target_021e389c(target_0202d690(row, 0x24, 2), 0, 2) == 2) {
            if (H(0xf5f0) >= (0x60 - H(0xf5cc)) * 2)
                return;
        }
        W(0x2b840) += (speed * COS(W(0x2b81c) >> 4)) / 4096;
        W(0x2b844) += (speed * SIN(W(0x2b81c) >> 4)) / 4096;
        target_021ea514((s32 *)(o + 0x2b844), -0x60000, 0x60000);
        PLACE();
        break;
    }
    case 0x34:
        target_01ffc2e4(o + 0x2b99c, W(0x2b768));
        target_01ffd0e0(o + 0x2b99c, W(0x2b768));
        target_01ffdcbc(o + 0x2b99c, W(0x2b768), W(0x2b7f4), 0);
        break;
    case 0x37: {
        s32 speed = target_022089dc[W(0x2b820)];
        W(0x2b840) += (speed * COS(W(0x2b81c) >> 4)) / 4096;
        W(0x2b844) += (speed * SIN(W(0x2b81c) >> 4)) / 4096;
        if (W(0x2b840) > 0x70000)
            W(0x2b840) = 0x70000;
        PLACE();
        break;
    }
    }
}
