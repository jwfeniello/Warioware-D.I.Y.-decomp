typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Preview {
    int type;
    u8 *data;
    u32 size;
    u8 pad[28];
};

extern "C" {
extern u8 *target_021cb850;
extern s32 target_021a2bcc;
extern s32 target_021a2c8c;
extern s32 target_021a2c88;
extern u8 target_021a2760[];
int target_02030fec(u8 *ctx, int a);
int target_02031458(u8 *ctx, int a, int b);
u8 *target_02031498(u8 *ctx, int a, int b, int c);
int target_02031018(u8 *ctx, int a, int b);
void target_01ff81c4(Preview *p);
void target_01ff81fc(Preview *p);
void target_02035d60(Preview *p, int type);
void target_01ff8ab0(u8 *src, u8 *dst);
void target_01ff8bc4(Preview *p, u8 *data);
u8 *target_02002730(int a, int b);
void target_0200274c(u8 *p);
void target_020086d8(int a, u8 *data, u32 offset, u32 size);
int target_0200c3cc(u8 *p, int a);
void target_02011960(u8 *obj, int a, int b);
void target_0200aa2c(u8 *obj, int v);
int target_0200aa84(u8 *obj);
void target_020376c4(u8 *obj, int res, int a);
void target_0200ef78(u8 *obj, u8 *target);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define BTN(i) (self + 0x14af0 + (i) * 0x170)
#define SEL FLD(self, 0x1cdbc, s32)

extern "C" void ov017_021f45f0_usa_RefreshGraphicsSelectionPreviews(u8 *self)
{
    int type = target_02030fec(target_021cb850, target_021a2bcc);
    Preview preview;
    int i, f;

    target_01ff81c4(&preview);
    target_02035d60(&preview, type);
    for (i = 0; i < 4; i++) {
        int count = target_02031458(target_021cb850, target_021a2bcc, i);
        u8 *btns = self + 0x14af0;
        u8 *button = btns + (i + 20) * 0x170;
        u8 *icon = btns + (i + 24) * 0x170;
        u8 *row = btns + (i * 4) * 0x170;
        if (SEL == -1 && count != 0) SEL = i;
        target_02011960(button, 0, type);
        for (f = 0; f < 4; f++) target_02011960(row + f * 0x170, 0, f < count ? 0 : 4);
        if (count != 0) {
            u32 tile;
            target_0200aa2c(icon + 0xc8, i + 0x99);
            button[0x20] &= ~0x80;
            tile = (u16)target_0200aa84(icon + 0xc8);
            if (target_021a2c8c == i && target_021a2c88 == 0) {
                u8 *data = target_02002730(
                    FLD(self, target_021a2c88 * 256 + FLD(self, 0x1dd40, s32) * 128 + 0x1ce48, s32), 0);
                target_01ff8ab0(self + 0x1ce40 + target_021a2c88 * 256 + FLD(self, 0x1dd40, s32) * 128, data);
                target_01ff8bc4(&preview, data);
                target_0200274c(data);
            } else {
                target_01ff8bc4(&preview, target_02031498(target_021cb850, target_021a2bcc, i, 0));
            }
            target_020086d8(0x18, preview.data, tile << 7, preview.size);
        } else {
            target_0200aa2c(icon + 0xc8, (short)(type + 0x193));
        }
        target_020376c4(btns + (i + 28) * 0x170,
                        count != 0 ? target_02031018(target_021cb850, target_021a2bcc, i)
                                   : target_0200c3cc(target_021a2760, 0x24),
                        1);
    }
    target_0200ef78(self + 0x178f0, BTN(SEL + 20));
    target_02011960(self + 0x178f0, 0, 0);
    target_01ff81fc(&preview);
}
