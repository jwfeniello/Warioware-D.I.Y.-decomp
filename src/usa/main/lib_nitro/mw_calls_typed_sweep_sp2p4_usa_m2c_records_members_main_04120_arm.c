/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadNvramWord0F main_0209c28c_usa_m2c_records_members_sweep_sp2p4_natural
#define RunWithHandlerAndGetResult target_0209b9ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
#define NULL 0

s32 RunWithHandlerAndGetResult();

s32 ReadNvramWord0F(u32 *arg0) {
    u16 sp0;
    s32 temp_r0;

    temp_r0 = RunWithHandlerAndGetResult(0xF, 6, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (arg0 != NULL) {
        *arg0 = (u32) sp0;
    }
    return temp_r0;
}

