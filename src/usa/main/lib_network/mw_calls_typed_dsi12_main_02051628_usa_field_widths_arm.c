/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsPlatformUtil_msleep target_020506bc
#define ghttpStartup target_02059fc8
#define InitStaticObjectsWithAtExit target_020a78f4
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_02050520();
 target_0205052c();
 target_02050538();
 gsPlatformUtil_msleep();
 ghttpStartup();
 InitStaticObjectsWithAtExit();
 DestructAndReturnSelf_020a8cb0();
extern s32 target_02051608();
s32 target_020504d8();
void target_02051614();

void main_02051628_usa_field_widths(void) {
    M2C_UNK *temp_r0;

    temp_r0 = target_02051608();
    if (VOL_FIELD(temp_r0, s32 *, 0xC) != 0) {
        do {
            gsPlatformUtil_msleep(0x64);
        } while (VOL_FIELD(temp_r0, s32 *, 0xC) != 0);
    }
    if (target_020504d8(temp_r0) == 1) {
        if (VOL_FIELD(temp_r0, s32 *, 4) == 0) {
            target_02050520((u8 *)temp_r0 + 0x10);
            InitStaticObjectsWithAtExit(target_02051614);
            VOL_FIELD(temp_r0, s32 *, 4) = 1;
        }
        target_0205052c((u8 *)temp_r0 + 0x10);
        target_02050538((u8 *)temp_r0 + 0x10);
        if (VOL_FIELD(temp_r0, s32 *, 0xC) != 0) {
            do {
                gsPlatformUtil_msleep(0x64);
            } while (VOL_FIELD(temp_r0, s32 *, 0xC) != 0);
        }
        DestructAndReturnSelf_020a8cb0((u8 *)temp_r0 + 0x28, 0, 0xA0);
        ghttpStartup();
        VOL_FIELD(temp_r0, s32 *, 8) = 1;
        return;
    }
    if (VOL_FIELD(temp_r0, s32 *, 4) == 0) {
        do {
            gsPlatformUtil_msleep(0x64);
        } while (VOL_FIELD(temp_r0, s32 *, 4) == 0);
    }
    target_0205052c((u8 *)temp_r0 + 0x10);
    target_02050538((u8 *)temp_r0 + 0x10);
    if (VOL_FIELD(temp_r0, s32 *, 8) != 0) {
        return;
    }
    do {
        gsPlatformUtil_msleep(0x64);
    } while (VOL_FIELD(temp_r0, s32 *, 8) == 0);
}
