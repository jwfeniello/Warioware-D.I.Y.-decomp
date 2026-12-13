/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CanUseSelectedMenuEntry ov002_021ec65c_usa_linear_guards
#define gSaveWorkBuffer target_021a5d24
#define IsCreationFromThisSave target_0202878c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 IsCreationFromThisSave(void *, void *, s32);
/* data_021a5d24: gSaveManager + 0x3000, work buffer 0 (wwdiy/save.h),
 * holding the chosen creation (CreationHeader first). */
extern u8 gSaveWorkBuffer[];

/* Whether the creation in work buffer 0 may be used (probably: edited):
 * 0 without a buffer; 1 when IsCreationFromThisSave(the save the shelf
 * shows, Shelf.record at scene + 0x21B08, creation, 1) or when
 * the creation's byte 0xE8 (CreationHeader.importLock) is 0; else 0.
 * Integer address arithmetic as the matched code was written. */
s32 CanUseSelectedMenuEntry(void * scene) {
    u32 shelfSave;
    s32 fromThisSave;
    u8 locked;
    if (((u32)(((u32)gSaveWorkBuffer)) == (u32)(0))) {
        return 0;
    }
    shelfSave = *(u32 *)((((u32)scene) + 0x21b08));
    fromThisSave = IsCreationFromThisSave((void *)(shelfSave), (void *)(((u32)gSaveWorkBuffer)), 1);
    if (((u32)(fromThisSave) == (u32)(0))) {
        locked = *(u8 *)((((u32)gSaveWorkBuffer) + 0xe8));
        if (((u32)(locked) != (u32)(0))) {
            return 0;
        }
    }
    return 1;
}

