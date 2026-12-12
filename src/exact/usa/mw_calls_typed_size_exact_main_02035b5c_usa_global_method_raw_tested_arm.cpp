/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneExtendedPalettes main_02035b5c_usa_global_method_raw
#define DC_FlushRange target_02093e28
#define GX_BeginLoadBGExtPltt target_02091f04
#define GX_LoadBGExtPltt target_02091fa4
#define GX_EndLoadBGExtPltt target_02092014
#define GXS_BeginLoadBGExtPltt target_02092154
#define GXS_LoadBGExtPltt target_0209216c
#define GXS_EndLoadBGExtPltt target_020921d0
#define GXS_BeginLoadOBJExtPltt target_02092210
#define GXS_LoadOBJExtPltt target_02092228
#define GXS_EndLoadOBJExtPltt target_0209228c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

// data_020c1ad8: the palette file the extended palettes start from.
extern "C" u8 target_020c1ad8[];
extern "C" void GX_BeginLoadBGExtPltt(void);
extern "C" void GX_LoadBGExtPltt(void *, u32, u32);
extern "C" void GX_EndLoadBGExtPltt(void);
extern "C" void GXS_BeginLoadBGExtPltt(void);
extern "C" void GXS_LoadBGExtPltt(void *, u32, u32);
extern "C" void GXS_EndLoadBGExtPltt(void);
extern "C" void GXS_BeginLoadOBJExtPltt(void);
extern "C" void GXS_LoadOBJExtPltt(void *, u32, u32);
extern "C" void GXS_EndLoadOBJExtPltt(void);
extern "C" void DC_FlushRange(void *, u32);

// The struct and method names below are part of the link names of the
// calls (C++ mangling), so they stay as generated.
// data_020c1acc: the resources LoadTwoResources (0x0200136c) loads.
struct Object_020c1acc {
    void method_0200136c();
};
extern "C" Object_020c1acc target_020c1acc;

// A palette buffer (PaletteBuffer in wwdiy/microgame_play.h);
// method_02007a58 (buffer, file, 0) loads the palette file into it.
struct Object_021a0a9c {
    void method_02007a58(void *, s32);
    u32 unk0;
    u16 *data;                     // 0x04 the colours
    u32 unk8;
};

// data_021a0a6c, the palette buffers (gPalettes): four plain palettes, then
// [4] the main BG extended palette, [5] the sub BG one and [6] the sub OBJ
// one, 16 rows of 16 colours each.
struct PaletteSet {
    u8 pad[0x30];
    Object_021a0a9c pal[3];
};
extern "C" PaletteSet target_021a0a6c;

#define EXT_PALETTE_BYTES 0x200
#define EXT_PALETTE_SLOT_3 0x6000  // VRAM offset of extended palette slot 3
#define GREY 0xf                   // colour 0 is mixed as mid grey

// Loads the scene's extended palettes: palette file data_020c1ad8 into all
// three, then rows 1-15 of each from row 0: in the main BG one colour i of
// row j is 5/8 of colour i plus 3/8 of colour j (colour 0 counts as grey),
// so each row is row 0 tinted towards one of its colours; the sub BG and
// sub OBJ ones repeat row 0. Then flushes them and sends them to main BG
// slot 3, sub BG slot 3 and the sub OBJ extended palette.
extern "C" void LoadSceneExtendedPalettes(void)
{
    s32 column;
    u16 blue;
    u32 row;
    u16 colour;
    u16 red;
    u16 green;

    target_020c1acc.method_0200136c();
    target_021a0a6c.pal[0].method_02007a58(target_020c1ad8, 0);
    target_021a0a6c.pal[1].method_02007a58(target_020c1ad8, 0);
    target_021a0a6c.pal[2].method_02007a58(target_020c1ad8, 0);
    column = 0;
    do {
        colour = target_021a0a6c.pal[0].data[column];
        red = column == 0 ? GREY : colour & 0x1f;
        green = column == 0 ? GREY : (colour >> 5) & 0x1f;
        blue = column == 0 ? GREY : (colour >> 10) & 0x1f;
        for (row = 1; row < 16; row++) {
            u16 tint = target_021a0a6c.pal[0].data[row];
            u16 tintRed = tint & 0x1f;
            u16 tintGreen = (tint >> 5) & 0x1f;
            u16 tintBlue = (tint >> 10) & 0x1f;
            u16 newRed = (red * 5 + tintRed * 3) / 8;
            u16 newGreen = (green * 5 + tintGreen * 3) / 8;
            u16 newBlue = (blue * 5 + tintBlue * 3) / 8;
            target_021a0a6c.pal[0].data[row * 16 + column] =
                (newRed & 0x1f) | (((newBlue & 0x1f) << 10) | ((newGreen & 0x1f) << 5));
            target_021a0a6c.pal[1].data[row * 16 + column] = colour;
            target_021a0a6c.pal[2].data[row * 16 + column] = colour;
        }
        column++;
    } while ((u32)column < 16);
    DC_FlushRange(target_021a0a6c.pal[0].data, EXT_PALETTE_BYTES);
    DC_FlushRange(target_021a0a6c.pal[1].data, EXT_PALETTE_BYTES);
    DC_FlushRange(target_021a0a6c.pal[2].data, EXT_PALETTE_BYTES);
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt(target_021a0a6c.pal[0].data, EXT_PALETTE_SLOT_3, EXT_PALETTE_BYTES);
    GX_EndLoadBGExtPltt();
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt(target_021a0a6c.pal[1].data, EXT_PALETTE_SLOT_3, EXT_PALETTE_BYTES);
    GXS_EndLoadBGExtPltt();
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(target_021a0a6c.pal[2].data, 0, EXT_PALETTE_BYTES);
    GXS_EndLoadOBJExtPltt();
}
