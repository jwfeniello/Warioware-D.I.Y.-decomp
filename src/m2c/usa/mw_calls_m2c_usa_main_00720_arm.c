/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelModeAndConfigure main_02019fe8_usa_m2c
#define SetChannelSlotEntry target_0201ae58
#define ClearChannelRequests target_0201acb0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ClearChannelRequests();
 SetChannelSlotEntry();

void SetChannelModeAndConfigure(void *arg0, u8 arg1) {
    ClearChannelRequests();
    M2C_FIELD(arg0, u8 *, 4) = arg1;
    SetChannelSlotEntry(arg0, M2C_FIELD(arg0, u8 *, 4), 1, 0xFEFF, 0);
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        return;
    }
    SetChannelSlotEntry(arg0, 0U, 1, 0, 0);
}

