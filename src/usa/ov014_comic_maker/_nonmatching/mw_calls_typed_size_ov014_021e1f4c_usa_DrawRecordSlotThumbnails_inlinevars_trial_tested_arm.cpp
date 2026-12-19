/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawComicPanelThumbnails ov014_021e1f4c_usa_DrawRecordSlotThumbnails_v11
#define SetEntryAnimation target_02011960
#define SetCanvasPixel target_01ff89bc
#define IsComicPanelLocked target_021e25fc
#define GetComicPanel target_02032274
#define gSaveWriteRecord target_021cb850
#define IsComicPanelUsed target_021e2330
#define GetSpriteTileNumber target_0200aa84
#define FillCanvas target_01ff8398
#define DrawScaledTileMask target_01ff8f88
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *gSaveWriteRecord;
int IsComicPanelLocked(u8 *, int), IsComicPanelUsed(u8 *, u8 *, int), GetSpriteTileNumber(u8 *);
u8 *GetComicPanel(u8 *, int);
void SetEntryAnimation(u8 *, int, int), FillCanvas(u8 *, int),
    DrawScaledTileMask(u8 *, u8 *, int, int, int), SetCanvasPixel(u8 *, int, int, int),
    QueueCanvasToVram(u8 *, int, int);
}

extern "C" void DrawComicPanelThumbnails(u8 *s) {
    for (int i = 0; i < 4; i++) {
        u8 *slot = s + 0x3e04 + i * 0x170;
        slot[32] &= ~128;
        if (IsComicPanelLocked(s, i)) {
            SetEntryAnimation(slot, 2, 0);
            slot[32] |= 128;
        } else {
            SetEntryAnimation(slot, 1, 0);
            u8 *other = s + 0x4f84 + i * 0x170;
            SetEntryAnimation(other, 1, 0);
            other[32] |= 128;
        }
        u8 **record = &gSaveWriteRecord;
        if (GetComicPanel(*record, i)) {
            if (IsComicPanelUsed(s, *record, i)) {
                u8 *front = s + 0x3e04 + i * 0x170;
                SetEntryAnimation(front, 0, 0);
                front[32] &= ~128;
                SetEntryAnimation((s + 0x4f84 + i * 0x170), 0, 0);
                (s + 0x4f84 + i * 0x170)[32] &= ~128;
                SetEntryAnimation(front, 0, 0);
                u8 *tile = s + 0x2528 + i * 40;
                FillCanvas(tile, 0);
                *(int *)(s + i * 40 + 0x2540) = 8;
                *(int *)(s + i * 40 + 0x2544) = 56;
                *(int *)(s + i * 40 + 0x2548) = 16;
                *(int *)(s + i * 40 + 0x254c) = 48;
                DrawScaledTileMask(tile, GetComicPanel(*record, i), 14, 1, 4);
                *(int *)(s + i * 40 + 0x2540) = 0;
                *(int *)(s + i * 40 + 0x2544) = 64;
                *(int *)(s + i * 40 + 0x2548) = 0;
                *(int *)(s + i * 40 + 0x254c) = 64;
                for (int x = 7; x <= 56; x++) {
                    SetCanvasPixel(tile, x, 15, 1);
                    SetCanvasPixel(tile, x, 48, 1);
                }
                for (int y = 15; y <= 48; y++) {
                    SetCanvasPixel(tile, 7, y, 1);
                    SetCanvasPixel(tile, 56, y, 1);
                }
                QueueCanvasToVram(tile, 24, GetSpriteTileNumber(slot + 200) << 7);
            } else
                SetEntryAnimation(slot, IsComicPanelLocked(s, i) ? 2 : 1, 0);
        }
    }
}
