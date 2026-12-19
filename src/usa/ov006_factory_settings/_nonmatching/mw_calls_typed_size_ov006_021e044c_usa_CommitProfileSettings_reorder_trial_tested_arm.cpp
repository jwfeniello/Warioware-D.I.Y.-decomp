/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveFactorySettings ov006_021e044c_usa_CommitProfileSettings_v0
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gSaveFlags target_021a5850
#define gSaveRecord2000 target_021a4d24
#define WriteSaveAndWait target_0202c25c
#define gSaveBrand target_021a2d4c
#define gSound target_020ca010
#define RequestSceneMode target_02002298
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[], gSaveBrand[], target_021a2d5f[], gSaveRecord2000[], gSaveManagerHigh[],
    gSound[];
extern unsigned gSaveFlags;
void WriteSaveAndWait(u8 *), RequestSceneMode(u8 *, int), ResetMenuSoundState(u8 *, int);
}

extern "C" void SaveFactorySettings(u8 *s) {
    int dirty = 0;
    {
        u8 *dst = gSaveManager + 59;
        if (dst)
            for (int i = 0; i < 19; i++) {
                u8 next = (s + i)[68448], old = *dst;
                *dst++ = next;
                if (old != next)
                    dirty = 1;
            }
    }
    {
        u8 *dst = gSaveManager + 40;
        if (dst)
            for (int i = 0; i < 19; i++) {
                u8 next = (s + i)[68467], old = *dst;
                *dst++ = next;
                if (old != next)
                    dirty = 1;
            }
    }
    u8 flag = s[0x11be0];
    if (flag != ((*(unsigned *)(gSaveRecord2000 + 0xb2c) & 1) != 0)) {
        gSaveFlags = (gSaveFlags & ~1) | flag;
        dirty = 1;
    }
    gSaveManagerHigh[0xb08] = dirty;
    if (gSaveManagerHigh[0xb08])
        WriteSaveAndWait(gSaveManager);
}
