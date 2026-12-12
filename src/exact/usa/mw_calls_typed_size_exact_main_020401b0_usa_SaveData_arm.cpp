/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveData main_020401b0_usa_SaveData
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define MemCopy32 target_020955c4
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

struct Self { u8 pad[0x99e0]; u32 *buf; };

extern "C" {
extern u32 gSaveManager[];
extern u8 gSaveManagerHigh[];
void MemCopy32(const void *src, void *dst, u32 size);
}

extern "C" void SaveData(Self *self)
{
    u32 *src = self->buf;
    u32 *dst = gSaveManager;
    for (s32 i = 0; i < 0x3000 / sizeof(u32); i++) {
        if (*src++ != *dst++) gSaveManagerHigh[0xb08] = 1;
    }

    MemCopy32(self->buf, gSaveManager, 0x3000);
}
