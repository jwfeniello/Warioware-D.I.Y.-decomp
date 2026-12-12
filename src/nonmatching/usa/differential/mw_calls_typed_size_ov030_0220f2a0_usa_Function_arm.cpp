/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define DC_InvalidateRange target_02093df0
#define ReadU16Value target_020a6360
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef void (*Callback)(u8 *);

extern "C" {
void DC_InvalidateRange(void *, u32);
void MemCopyAsm(const void *, void *, u32);
void target_020780d0(void *, void *, u32);
void target_02078160(void *, void *, u32, void *);
void target_020a627c(void *, void *, void *, u32);
u32 ReadU16Value(void *, void *, u32);
void MemFill32_0209561c(void *, u32, u32);
u16 target_0220f28c(u8);
extern u8 *target_02252734;
extern u8 target_0224bd08[];
}

#define G target_02252734
#define ENTRY(i) (*(u8 **)(msg + 0x10 + (i) * 4))
#define IDX(g) (*(u32 *)((g) + 0x1a8c))
#define CNT(g) (*(u32 *)((g) + 0x1a88))
#define SLOT(g) ((g) + 0x1348 + IDX(g) * 0x70)

extern "C" void ov030_0220f2a0_usa_Function(u8 *msg)
{
    u8 key[8];
    u32 i, j;
    DC_InvalidateRange(G + 0xf00, 0x400);
    if (*(u16 *)(msg + 2) == 0 && *(u16 *)(msg + 8) == 5) {
        for (i = 0; i < *(u16 *)(msg + 0xe); i++) {
            u8 *e = ENTRY(i);
            u8 *g;
            u8 *rec;
            s32 found;
            u32 crc, sum;
            if (*(u16 *)(e + 0x40) != 1 || *(u32 *)(e + 0x44) != 0x857)
                continue;
            g = G;
            found = 0;
            for (j = 0; j < CNT(g); j++) {
                if (*(u16 *)(g + 0x1a68 + j * 2) == *(u16 *)(e + 0x48)) {
                    found = 1;
                    break;
                }
            }
            if (found == 1)
                continue;
            g = G;
            MemCopyAsm(e + 0x50, SLOT(g), 0x70);
            MemCopyAsm(target_0224bd08, key, 4);
            MemCopyAsm(ENTRY(i) + 6, key + 4, 4);
            target_020780d0(G + 0x1c96, key, 8);
            g = G;
            target_02078160(g + 0x1c96, SLOT(g), 0x70, SLOT(g));
            g = G;
            rec = SLOT(g);
            target_020a627c(g + 0x1a96, g + 0x1a94, rec, 0x6e);
            sum = ReadU16Value(G + 0x1a96, rec, 0x6e);
            g = G;
            crc = *(u16 *)(g + IDX(g) * 0x70 + 0x13b6);
            if (sum != crc && crc != 0) {
                MemFill32_0209561c(SLOT(g), 0, 0x70);
                continue;
            }
            {
                u16 r = target_0220f28c((u8)*(u16 *)(ENTRY(i) + 2));
                *(u16 *)(g + 0x1a48 + IDX(g) * 2) = r;
            }
            g = G;
            *(u16 *)(g + 0x1a68 + IDX(g) * 2) = *(u16 *)(ENTRY(i) + 0x48);
            g = G;
            IDX(g) = (s32)(IDX(g) + 1) % 16;
            CNT(G)++;
            g = G;
            if ((s32)CNT(g) > 0x10)
                CNT(g) = 0x10;
        }
    }
    *(u32 *)(G + 0x1a90) = 2;
    {
        Callback cb = *(Callback *)(G + 0x1344);
        if (cb != 0)
            cb(msg);
    }
}
