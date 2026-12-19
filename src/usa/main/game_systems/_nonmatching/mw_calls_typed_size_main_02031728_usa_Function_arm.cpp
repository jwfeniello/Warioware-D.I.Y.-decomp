/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompactObjectArtBlocks main_02031728_usa_Function
#define MIi_CpuCopyFast target_020955c4
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
u8 *AllocWithFlags(u32 size, u32 a);
void FreeHeapLocked(void *p);
void MIi_CpuCopyFast(void *src, void *dst, u32 size, u32 x);
}

/* Closes the gaps in a game's art blocks after a picture was deleted: the frames
 * of all arts of all objects are packed from block 0 on and their numbers
 * updated. */
extern "C" void CompactObjectArtBlocks(u8 *self, u32 a1, u32 a2, u32 a3) {
    u8 *buf = AllocWithFlags(0x8000, 0);
    u8 pos = 0;
    u32 last = a3;
    s32 i, j, k;
    for (i = 0; i < 0xf; i++) {
        for (j = 0; j < 4; j++) {
            u8 *row = self + i * 0x88 + j * 0x1c;
            for (k = 0; k < row[0xb11a]; k++) {
                u8 n = self[0xb104 + i * 0x88];
                u8 *slot = &row[k + 0xb11b];
                last = *slot;
                MIi_CpuCopyFast(self + 0x3104 + last * 0x80, buf + pos * 0x80,
                                (u32)(u16)((n + 1) * (n + 1)) << 7, last);
                *slot = pos;
                n = self[0xb104 + i * 0x88];
                pos = (u8)(pos + (u16)((n + 1) * (n + 1)));
            }
        }
    }
    MIi_CpuCopyFast(buf, self + 0x3104, 0x8000, last);
    FreeHeapLocked(buf);
}
