/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyConnectionSlotData main_0201f248_usa_return_path
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void MemCopyWrapper();

void CopyConnectionSlotData(void *arg0, s8 arg1, u32 arg2, void *arg3, void *arg4) {
    s32 temp_r2;
    u32 var_r3;
    u32 var_r3_2;
    u8 temp_r1;
    u8 temp_r1_2;
    void *temp_r0;
    void *temp_r0_2;

    if (arg2 >= 0x10U) {
        MemCopyWrapper(0x1C87);
    }
    temp_r2 = (arg2 * 0x23) + (s32) (arg0 + 0x17CA);
    M2C_FIELD(temp_r2, s8 *, 0x20) = arg1;
    if (arg1 != 0) {
        M2C_FIELD(temp_r2, s8 *, 0x21) = 1;
    } else {
        M2C_FIELD(temp_r2, s8 *, 0x22) = 1;
    }
    if (arg1 != 0) {
        M2C_FIELD(temp_r2, s8 *, 1) = (s8) arg2;
        if (arg3 != NULL) {
            var_r3 = 0;
            do {
                temp_r1 = *(u8 *)((u8 *)arg3 + var_r3);
                temp_r0 = temp_r2 + var_r3;
                var_r3 += 1;
                M2C_FIELD(temp_r0, u8 *, 2) = temp_r1;
            } while (var_r3 < 0x18U);
        }
        if (arg4 == NULL) {
            return;
        }
        var_r3_2 = 0;
        do {
            temp_r1_2 = *(u8 *)((u8 *)arg4 + var_r3_2);
            temp_r0_2 = temp_r2 + var_r3_2;
            var_r3_2 += 1;
            M2C_FIELD(temp_r0_2, u8 *, 0x1A) = temp_r1_2;
        } while (var_r3_2 < 6U);
    } else {
        return;
    }
}
