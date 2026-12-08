typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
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
int target_02030fec(u8 *ctx, int a);
int target_02031458(u8 *ctx, int a, int b);
u8 *target_02031498(u8 *ctx, int a, int b, int c);
void target_01ff81c4(Preview *p);
void target_01ff81fc(Preview *p);
void target_02035d60(Preview *p, int type);
void target_01ff8ab0(u8 *src, u8 *dst);
void target_01ff8bc4(Preview *p, u8 *data);
u8 *target_02002730(int a, int b);
void target_0200274c(u8 *p);
void target_020086d8(int a, u8 *data, u32 offset, u32 size);
void target_02011960(u8 *obj, int a, int b);
void target_0200aa2c(u8 *obj, s16 v);
int target_0200aa84(u8 *obj);
void target_0200ea20(u8 *obj, int visible);
void target_0200e560(u8 *obj, s16 x, s16 y);
void target_0200ef78(u8 *obj, u8 *target);
void target_021e30a0(u8 *obj, s16 x, s16 y);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define OBJ(base, i) (self + (base) + (i) * 0x170)
struct SelfFields {
    u8 pad0[0x1cd90];
    s32 d90;
    u8 pad1[0x1cdbc - 0x1cd94];
    s32 sel;
};
#define SEL (((s32 *)(self + 0x1c000))[0xdbc / 4])
#define D90 (((s32 *)(self + 0x1c000))[0xd90 / 4])

extern "C" void ov017_021f489c_usa_RefreshGraphicsFramePreviews(u8 *self, int upload)
{
    int type = target_02030fec(target_021cb850, target_021a2bcc);
    int n = target_02031458(target_021cb850, target_021a2bcc, SEL);
    Preview preview;
    int off;

    for (int i = 0; i < 4; i++) {
        u8 *o = OBJ(0x19598, i);
        target_0200aa2c(o + 0xc8, (s16)(i + 0x90));
        target_021e30a0(o, (s16)(-12 - (D90 + 1) * 8), -12);
        o = OBJ(0x1b240, i);
        target_0200aa2c(o + 0xc8, (s16)(i + 0x90));
        target_021e30a0(o, (s16)(-12 - (D90 + 1) * 8), -12);
        target_0200ea20(OBJ(0x1a100, i), 0);
        target_0200ea20(OBJ(0x1a6c0, i), 0);
        o = OBJ(0x1ac80, i);
        target_0200aa2c(o + 0xc8, (s16)(type + 0x7e));
    }
    for (int i = 0; i < n; i++) {
        u8 *o = OBJ(0x19598, i);
        target_0200aa2c(o + 0xc8, (s16)(i + 0x88));
        o = OBJ(0x1b240, i);
        target_0200aa2c(o + 0xc8, (s16)(i + 0x88));
        target_0200ea20(OBJ(0x1a100, i), 1);
        target_0200ea20(OBJ(0x1a6c0, i), 1);
        o = OBJ(0x1ac80, i);
        target_0200aa2c(o + 0xc8, (s16)(type + 0x76));
    }
    off = (type + 1) * 8;
    for (int i = 0; i < 4; i++) {
        u8 *o;
        target_0200ea20(OBJ(0x18458, i), 0);
        o = OBJ(0x18fd8, i);
        target_0200aa2c(o + 0xc8, (s16)(type + 0x7e));
        target_0200ea20(OBJ(0x18a18, i), 0);
        o = self + i * 0xd8;
        FLD(o, 0x19dba, u16) = (u16)off;
        FLD(o, 0x19dbc, u16) = (u16)off;
    }
    target_0200ea20(self + 0x19b58, 0);
    target_0200ea20(self + 0x1b800, 0);

    target_01ff81c4(&preview);
    target_02035d60(&preview, type);
    for (int i = 0; i < 4; i++) {
        s16 x = (s16)((i % 2) * 100 - 0x32);
        s16 y = (s16)((i / 2) * 0x46 - 0x23);
        target_0200e560(self + 0x180f8 + i * 0xd8, (s16)(x + 0x6a), (s16)(y + 0x64));
        target_0200e560(self + 0x19da0 + i * 0xd8, (s16)(x + 0x80), (s16)(y + 0x60));
        if (i < n) {
            u8 *o;
            u32 tile;
            target_0200ea20(OBJ(0x18458, i), 1);
            o = OBJ(0x18fd8, i);
            target_0200aa2c(o + 0xc8, (s16)(type + 0x76));
            o = OBJ(0x18a18, i);
            target_0200ea20(o, 1);
            if (SEL == target_021a2c8c && i == target_021a2c88) {
                target_0200ea20(self + 0x19b58, 1);
                target_0200e560(self + 0x19b58, (s16)(x + 0x5e - (D90 + 1) * 8), (s16)(y + 0x74));
                target_0200ea20(self + 0x1b800, 1);
                target_0200e560(self + 0x1b800, (s16)(x + 0x74 - (D90 + 1) * 8), (s16)(y + 0x70));
            }
            tile = (u16)target_0200aa84(o + 0xc8);
            if (target_021a2c8c == SEL && target_021a2c88 == i) {
                u8 *data = target_02002730(
                    FLD(self + target_021a2c88 * 256 + (((s32 *)(self + 0x1d000))[0xd40 / 4]) * 128, 0x1ce48, s32), 0);
                target_01ff8ab0(self + 0x1ce40 + target_021a2c88 * 256 + (((s32 *)(self + 0x1d000))[0xd40 / 4]) * 128, data);
                target_01ff8bc4(&preview, data);
                target_0200274c(data);
            } else {
                target_01ff8bc4(&preview, target_02031498(target_021cb850, target_021a2bcc, SEL, i));
            }
            target_020086d8(0x28, preview.data, tile << 7, preview.size);
            if (upload) target_020086d8(0x18, preview.data, tile << 7, preview.size);
        }
    }
    if (upload) {
        FLD(self, 0x1cdc0, s32) = 0;
        u8 *w = self + 0x178f0;
        target_0200ef78(w, self + 0x19da0);
        target_02011960(w, 1, type);
    }
    target_01ff81fc(&preview);
}
