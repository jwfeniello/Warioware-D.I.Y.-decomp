typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" u8 target_020c1ad8[];
extern "C" void target_02091f04(void);
extern "C" void target_02091fa4(void *, u32, u32);
extern "C" void target_02092014(void);
extern "C" void target_02092154(void);
extern "C" void target_0209216c(void *, u32, u32);
extern "C" void target_020921d0(void);
extern "C" void target_02092210(void);
extern "C" void target_02092228(void *, u32, u32);
extern "C" void target_0209228c(void);
extern "C" void target_02093e28(void *, u32);

struct Object_020c1acc {
    void method_0200136c();
};
extern "C" Object_020c1acc target_020c1acc;

struct Object_021a0a9c {
    void method_02007a58(void *, s32);
    u32 unk0;
    u16 *data;
    u32 unk8;
};

struct PaletteSet {
    u8 pad[0x30];
    Object_021a0a9c pal[3];
};
extern "C" PaletteSet target_021a0a6c;

extern "C" void main_02035b5c_usa_global_method_raw(void)
{
    s32 i;
    u16 b;
    u32 j;
    u16 c;
    u16 r;
    u16 g;

    target_020c1acc.method_0200136c();
    target_021a0a6c.pal[0].method_02007a58(target_020c1ad8, 0);
    target_021a0a6c.pal[1].method_02007a58(target_020c1ad8, 0);
    target_021a0a6c.pal[2].method_02007a58(target_020c1ad8, 0);
    i = 0;
    do {
        c = target_021a0a6c.pal[0].data[i];
        r = i == 0 ? 0xf : c & 0x1f;
        g = i == 0 ? 0xf : (c >> 5) & 0x1f;
        b = i == 0 ? 0xf : (c >> 10) & 0x1f;
        for (j = 1; j < 16; j++) {
            u16 d = target_021a0a6c.pal[0].data[j];
            u16 dr = d & 0x1f;
            u16 dg = (d >> 5) & 0x1f;
            u16 db = (d >> 10) & 0x1f;
            u16 nr = (r * 5 + dr * 3) / 8;
            u16 ng = (g * 5 + dg * 3) / 8;
            u16 nb = (b * 5 + db * 3) / 8;
            target_021a0a6c.pal[0].data[j * 16 + i] = (nr & 0x1f) | (((nb & 0x1f) << 10) | ((ng & 0x1f) << 5));
            target_021a0a6c.pal[1].data[j * 16 + i] = c;
            target_021a0a6c.pal[2].data[j * 16 + i] = c;
        }
        i++;
    } while ((u32)i < 16);
    target_02093e28(target_021a0a6c.pal[0].data, 0x200);
    target_02093e28(target_021a0a6c.pal[1].data, 0x200);
    target_02093e28(target_021a0a6c.pal[2].data, 0x200);
    target_02091f04();
    target_02091fa4(target_021a0a6c.pal[0].data, 0x6000, 0x200);
    target_02092014();
    target_02092154();
    target_0209216c(target_021a0a6c.pal[1].data, 0x6000, 0x200);
    target_020921d0();
    target_02092210();
    target_02092228(target_021a0a6c.pal[2].data, 0, 0x200);
    target_0209228c();
}
