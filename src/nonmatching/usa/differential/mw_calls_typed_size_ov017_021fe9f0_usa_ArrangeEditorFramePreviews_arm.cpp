typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8 *target_021cb850;
extern s32 target_021a2ba4;
extern u32 target_020bfc00[];
extern u32 target_02205524[];
extern s32 target_022010b8[];
int target_02030fec(u8 *ctx, int a);
int target_02031408(u8 *ctx, int a);
int target_02031458(u8 *ctx, int a, int b);
int target_020310a4(u8 *ctx, int a, int b);
int target_020b3f68(int a, int b);
void target_0200ea20(u8 *obj, int visible);
void target_0200aa2c(u8 *obj, s16 v);
void target_0200d814(u8 *obj);
void target_0200d78c(u8 *obj, u16 frame, int a, int b, int c, int d, int e);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))

extern "C" void ov017_021fe9f0_usa_ArrangeEditorFramePreviews(u8 *self)
{
    int size, count, shown, i, j, frames;

    if (target_021a2ba4 == -1) {
        target_0200ea20(self + 0xc3b8, 0);
        return;
    }
    target_0200ea20(self + 0xc3b8, 1);
    size = target_02030fec(target_021cb850, target_021a2ba4);
    count = target_02031408(target_021cb850, target_021a2ba4);
    shown = 0;
    for (i = 0; i < 4; i++) {
        u8 *panel = self + 0xc490 + i * 0xd8;
        u8 *label = self + 0xcdb0 + i * 0x170;
        u8 *widget = self + 0xd370 + i * 0x170;
        u8 *icons = self + 0xd930 + i * 0x5c0;
        int x, y;

        target_0200ea20(panel, 0);
        FLD(widget, 0xa4, u32) = target_020bfc00[0];
        FLD(widget, 0xa8, u32) = target_020bfc00[1];
        frames = target_02031458(target_021cb850, target_021a2ba4, i);
        if (frames == 0) continue;

        target_0200aa2c(icons + 0xc8, 0x8a);
        for (j = 1; j < 4; j++)
            target_0200aa2c(icons + j * 0x170 + 0xc8, (s16)(j + 0x86 + (j < frames ? 0 : 8)));
        target_0200ea20(panel, 1);
        x = count < 2 ? 0 : (shown % 2) * 0x51 - 0x28;
        y = count < 3 ? 0 : (shown / 2) * 0x45 - 0x22;
        FLD(panel, 0x14, s16) = (s16)(x + 0x64);
        FLD(panel, 0x16, s16) = (s16)(y + 0x5e);
        target_0200aa2c(label + 0xc8, (s16)(size + 0x52));
        widget[0xbc] = (u8)i;
        FLD(widget, 0xc, s32) = 0;
        target_0200d814(widget + 0x24);
        widget[0x2c] |= 2;
        FLD(widget, 0x30, s32) = target_020b3f68(
            0x1000000, target_022010b8[target_020310a4(target_021cb850, target_021a2ba4, i)]);
        target_0200d78c(widget + 0x24, 0, -1, 0, 0, 0, 1);
        for (j = 0; j < frames; j++) target_0200d78c(widget + 0x24, (u16)(j + 1), -1, 0, 0, 0, 9);
        FLD(widget, 0x58, u8 *) = self != 0 ? self + 0x38 : 0;
        FLD(widget, 0xa4, u32) = target_02205524[0x338 / 4];
        FLD(widget, 0xa8, u32) = target_02205524[0x33c / 4] - 0x70;
        shown++;
    }
}
