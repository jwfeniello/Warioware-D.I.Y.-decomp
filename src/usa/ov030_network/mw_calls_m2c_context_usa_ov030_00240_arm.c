/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define dwc_main_DWCi_HandleGPError target_02217bc8
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 dwc_main_DWCi_HandleGPError();

void ov030_02217e30_usa_context(void *arg0, s32 arg1) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg1, s32 *, 4);
    if ((temp_r1 != 0x603) && (temp_r1 != 0x901) && (temp_r1 != 0xB01)) {
        dwc_main_DWCi_HandleGPError(3U);
    }
}

