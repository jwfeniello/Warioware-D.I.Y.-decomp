/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneEntrySlot main_0204f2e8_usa_m2c_context_sweep_sp2p4_byte
#define SetSceneEntrySlotPosition target_0204f5e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

extern s32 SetSceneEntrySlotPosition();

void ConfigureSceneEntrySlot(void *arg0, s32 arg1, u16 arg2, s32 arg3, u16 arg4) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 0x5B) {
        return;
    }
    SetSceneEntrySlotPosition((arg1 * 0x1C) + (s32) (((void *)arg0) + 0xC060), arg4, (s32) arg2, arg3);
}

