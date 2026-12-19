/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGraphicsCanvasBorder ov017_021f311c_usa_DrawGraphicsCanvasBorder_v0
#define MapTileLayerToBg target_020169b0
#define DrawTiledWindow target_0200910c
#define gGraphicsEditTarget target_021a2c94
#define gGraphicsEditFrame target_021a2c88
#define FillTilemapRange target_02008e20
#define gSubBg3 target_021a0b5c
#define LoadTileResourceAt target_02008fac
#define FillTileRect_02008ec0 target_02008ec0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a0b20[], gSubBg3[];
extern int gGraphicsEditTarget, gGraphicsEditFrame;
void FillTilemapRange(u8 *, unsigned short), MapTileLayerToBg(u8 *, int, int, int, int, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), DrawTiledWindow(u8 *, int, int, int, int, u8 *),
    FillTileRect_02008ec0(u8 *, int, int, int, int, int);
}

extern "C" void DrawGraphicsCanvasBorder(u8 *s) {
    FillTilemapRange(target_021a0b20, 0x1040);
    if (s[0x1cd9c] || gGraphicsEditTarget != 1) {
        if (s[0x1cd9c] && !s[0x1cd9d] && s[0x1cda7]) {
            for (int y = 0; y < 8; y++)
                for (int x = 0; x < 12; x++)
                    MapTileLayerToBg(s + 0x1ce04 + gGraphicsEditFrame * 12, x * 16 / 8 + 4,
                                     y * 16 / 8 + 4, 0, (x == 0 && y == 0) ? 1 : 0, 0, 0);
            DrawTiledWindow(target_021a0b20, 3, 3, 26, 18, s + 0x2ab0);
        } else {
            int w = *(int *)(s + 0x1dd54), h = *(int *)(s + 0x1dd58);
            int x = (256 - w) / 8 / 2, y = (192 - h) / 8 / 2;
            int cols = w / 8 + 2, rows = h / 8 + 2;
            x--;
            y--;
            MapTileLayerToBg(s + 0x1ce04 + gGraphicsEditFrame * 12, x + 1, y + 1, 0, 1, 0, 0);
            DrawTiledWindow(target_021a0b20, x, y, cols, rows, s + 0x2ab0);
            if (gGraphicsEditTarget == 4)
                FillTileRect_02008ec0(target_021a0b20, x + 1, y + 1, cols - 2, rows - 2, 0);
        }
    } else {
        if (!s[0x1cda9])
            FillTilemapRange(gSubBg3, 0);
        else {
            MapTileLayerToBg(s + 0x1ce34, 4, 4, 0, 1, 0, 0);
            LoadTileResourceAt(target_021a0b20, 0, s + 0x2a4c);
            DrawTiledWindow(target_021a0b20, 3, 3, 26, 18, s + 0x2ac4);
        }
    }
}
