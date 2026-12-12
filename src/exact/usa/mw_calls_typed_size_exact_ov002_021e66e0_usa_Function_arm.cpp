/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuDisplayStateAndZoom ov002_021e66e0_usa_Function
#define ApplyDisplaySettings target_02003e9c
#define StartMenuZoom target_021eb2c8
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" {
void ApplyDisplaySettings(void *);
void StartMenuZoom(void *, int, u32, int);
struct Global020c94f4 {
    u32 pad000[1];
    u32 f004;
    u32 pad008[2];
    u32 f010;
    u32 pad014[8];
    u32 f034;
    u32 pad038[4];
    u32 f048;
    u32 f04c;
    u32 pad050[4];
    u32 f060;
    u32 pad064[2];
    u32 f06c;
    u32 f070;
    u32 pad074[6];
    u32 f08c;
    u32 f090;
    u32 pad094[6];
    u32 f0ac;
    u32 f0b0;
    u32 pad0b4[4];
    u32 f0c4;
    u32 f0c8;
    u32 f0cc;
    u32 f0d0;
    u32 pad0d4[25];
    u32 f138;
    u32 pad13c[4];
    u32 f14c;
    u32 pad150[2];
    u32 f158;
    u32 pad15c[6];
    u32 f174;
    u32 pad178[6];
    u32 f190;
    u32 pad194[1];
    u32 f198;
    u32 pad19c[18];
    u32 f1e4;
    u32 f1e8;
    u32 pad1ec[2];
    u32 f1f4;
    u32 f1f8;
    u32 pad1fc[4];
    u32 f20c;
    u32 pad210[1];
    u32 f214;
    u32 pad218[9];
    u32 f23c;
};
extern Global020c94f4 gScreens;
}

extern "C" void SetMenuDisplayStateAndZoom(void *self, int state, int a, int b)
{
    Global020c94f4 *g = &gScreens;
    if (a) {
        switch (state) {
        case 0:
            g->f14c = 2; g->f174 = 2; g->f138 |= 1; g->f158 = 1; g->f190 = 2; g->f198 = 1;
            g->f1e4 = 0; g->f1e8 = 0; g->f1f4 = 0; g->f1f8 = 0; g->f23c = 0;
            break;
        case 1:
            g->f14c = 1; g->f138 = (g->f138 & ~0xa) | 1; g->f158 = 5; g->f190 = 1; g->f198 = 2;
            g->f1e4 = 0; g->f1e8 = 0; g->f23c = 0;
            break;
        case 2: case 3:
            g->f14c = 1; g->f20c = 0; g->f214 = 0xff; g->f1e4 = 0; g->f1e8 = 0; g->f23c = 0;
            *(u16 *)((u8 *)self + 0x18098) = 0xff;
            break;
        case 4: case 5:
            g->f14c = 1; g->f23c = 0;
            break;
        case 6:
            g->f14c = 0; g->f20c = 0; g->f214 = 0xff; g->f1e4 = 0; g->f1e8 = 0; g->f23c = 0;
            break;
        case 7:
            g->f14c = 1; g->f23c = 0;
            break;
        }
    }
    if (b) {
        switch (state) {
        case 0: case 1:
            g->f004 = 2; g->f010 = (g->f010 & ~4) | 1;
            break;
        case 2: case 3: {
            g->f004 = 2; g->f010 = (g->f010 & ~1) | 0xc; g->f06c = 2; g->f070 = 1; g->f048 = 5; g->f060 = 3;
            g->f08c = 0; g->f090 = 0; g->f0ac = 0; g->f0b0 = 0; g->f0c4 = 0; g->f0c8 = 0; g->f0cc = 0; g->f0d0 = 0;
            u32 v = *(u32 *)((u8 *)self + 0x2dc7c);
            if (v != 0x1000) StartMenuZoom(self, 0x1000, v, state);
            break;
        }
        case 4:
            g->f004 = 0; g->f010 |= 0xd; g->f034 = 1; g->f048 = 3; g->f0cc = 0; g->f0d0 = 0;
            break;
        case 5:
            g->f004 = 0; g->f070 = 0; g->f010 |= 0xd; g->f04c = 1; g->f048 = 1; g->f060 = 3;
            /* fallthrough */
        case 6:
            g->f004 = 0;
            break;
        case 7:
            g->f004 = 0; g->f010 |= 0xd; g->f06c = 1; g->f070 = 2; g->f034 = 2; g->f04c = 1; g->f048 = 1; g->f060 = 4;
            g->f0c4 = 0; g->f0c8 = 0xc0; g->f0cc = 0; g->f0d0 = 0x18;
            break;
        }
    }
    ApplyDisplaySettings(g);
}

