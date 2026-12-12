/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordSlotEntry ov008_021e3244_usa_field_method_indexed_raw
#define SetEntryAnimation target_02011960
#define IsValidArchiveHeader target_0202da58
#define SetControlVisibility target_0200ea20
#define GetSpriteTileNumber target_0200aa84
#define IsRecordSongPatternUsed target_02032090
#define GetRecordSlotData target_02032274
#define DrawGlyphToImageBuffer target_02039a64
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 GetSpriteTileNumber(void *);
extern "C" s32 IsValidArchiveHeader(void *);
extern "C" s32 IsRecordSongPatternUsed(void *, int);
extern "C" u8 *GetRecordSlotData(void *, int);
extern "C" s32 DrawGlyphToImageBuffer(void *, void *, void *, int);
extern "C" s32 target_021a2bec;
extern "C" s32 target_021a2c34;
extern "C" void SetControlVisibility(void *, int);
extern "C" void SetEntryAnimation(void *, int, int);

struct Item {
    u8 pad0[0xc8];
    u8 sub[0x164 - 0xc8];
    u16 lo : 12;
    u16 state : 4;
    u8 pad166[0x170 - 0x166];
};
struct Rec {
    u8 data[0x114];
};
struct Bank {
    u8 pad0[0x107];
    Rec recs[24];
};
struct Object_01ff87cc {
    u8 pad0[4];
    u8 *pixels;
    u8 pad8[0x28 - 8];
    void method_01ff87cc(s32, s32);
};

#define BANK(a) ((a) + 0x24c8 + (target_021a2bec << 16))

extern "C" void DrawRecordSlotEntry(u8 *arg0)
{
    switch (target_021a2c34) {
    case 1: {
        SetControlVisibility(arg0 + 0x2eb84, IsValidArchiveHeader(BANK(arg0)));
        if (IsValidArchiveHeader(BANK(arg0)) == 0)
            return;
        int count = (arg0 + (target_021a2bec << 16))[0x25ca];
        int i = 0;
        do {
            SetEntryAnimation((Item *)(arg0 + 0x2a684) + i, 0, 0);
            Item *it;
            if (IsRecordSongPatternUsed(BANK(arg0), i) != 0) {
                it = (Item *)(arg0 + 0x2a684) + (i + 0x18);
                SetEntryAnimation(it, 0, 0);
                DrawGlyphToImageBuffer(arg0, &((Bank *)BANK(arg0))->recs[i], it->sub, 0);
            } else {
                it = (Item *)(arg0 + 0x2a684) + (i + 0x18);
                SetEntryAnimation(it, 1, 0);
            }
            it->state = 2;
            i++;
        } while (i < 0x18);
        for (i = 0; i < count; i++) {
            SetEntryAnimation((Item *)(arg0 + 0x2a684) + i, 0, 1);
            ((Item *)(arg0 + 0x2a684))[i + 0x18].state = 0;
        }
        break;
    }
    case 2: {
        SetControlVisibility(arg0 + 0x2f7dc, IsValidArchiveHeader(BANK(arg0)));
        int i = 0;
        do {
            u8 *dst = *(u8 **)(arg0 + i * 0x28 + 0x22554);
            u32 src = (u32)GetRecordSlotData(BANK(arg0), i);
            int y = 0;
            do {
                int x = 0;
                do {
                    u8 c = (u8)((*(u8 *)(src + (((y << 1) & 7) + (((x << 1) & ~7) + ((y << 1) & ~7) * 0x18))) << ((x << 1) & 7)) & 0x80) ? 1 : 0xe;
                    int m = x % 32;
                    int o = m / 8 * 32 + m % 8 / 2 + x / 32 * 0x800 / 2 + y / 8 * 0x100 / 2 + y % 8 * 4;
                    u8 d = dst[o];
                    if (x & 1)
                        dst[o] = (d & 0xf) + c * 16;
                    else
                        dst[o] = (d & 0xf0) + c;
                    x++;
                } while (x < 0x60);
                y++;
            } while (y < 0x40);
            ((Object_01ff87cc *)(arg0 + 0x22550 + i * 0x28))->method_01ff87cc(0x28, GetSpriteTileNumber(((Item *)(arg0 + 0x2ec5c))[i + 4].sub) << 7);
            i++;
        } while (i < 4);
        break;
    }
    }
}
