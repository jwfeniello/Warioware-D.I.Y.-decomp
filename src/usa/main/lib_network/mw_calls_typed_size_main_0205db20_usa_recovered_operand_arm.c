/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpGetBuddyStatus main_0205db20_usa_recovered_operand
#define str_Invalid_index target_020c48dc
#define str_Invalid_status target_020c48cc
#define gpiFindBuddy target_020672cc
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s8 str_Invalid_status;
extern s8 str_Invalid_index;
s32 gpiFindBuddy(void **, s32);
s32 DestructAndReturnSelf_020a8cb0(void *, s32, s32);
void target_02069ec4(s8 *, s8 *, s32);
void target_0206a260(s8 **, s8 *);

s32 gpGetBuddyStatus(s32 **arg0, s32 arg1, s32 *arg2) {
    s32 *temp_r3;
    s32 temp_r0;
    s8 *temp_r1;
    s8 *temp_r1_2;
    void *temp_r0_2;

    if (arg0 == NULL || (temp_r3 = *arg0) == NULL) return 2; {
        
        {
            s32 field_value_10 = M2C_FIELD(temp_r3, s32 *, 0x108);
            if (field_value_10 != 0) {
                DestructAndReturnSelf_020a8cb0(arg2, 0, 0x214);
                return 0;
            }
            if (arg2 == NULL) {
                target_0206a260((s8 **) arg0, &str_Invalid_status);
                return 2;
            }
            s32 field_value_18 = M2C_FIELD(temp_r3, s32 *, 0x5D0);
            if ((arg1 < 0) || (arg1 >= (s32) field_value_18)) {
                target_0206a260((s8 **) arg0, &str_Invalid_index);
                return 2;
            }
            temp_r0 = gpiFindBuddy((void **) arg0, arg1);
            if (temp_r0 == 0) {
                target_0206a260((s8 **) arg0, &str_Invalid_index);
                return 2;
            }
            temp_r0_2 = M2C_FIELD(temp_r0, void **, 0xC);
            if ((temp_r0_2 != NULL) && (M2C_FIELD(temp_r0_2, s32 *, 4) == 0)) {
                M2C_FIELD(arg2, s32 *, 0) = M2C_FIELD(temp_r0, s32 *, 0);
                M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), s32 *, 4);
                M2C_FIELD(arg2, s8 *, 8) = 0;
                M2C_FIELD(arg2, s8 *, 0x108) = 0;
                M2C_FIELD(arg2, s32 *, 0x208) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), s32 *, 0x1C);
                M2C_FIELD(arg2, s32 *, 0x20C) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), u16 *, 0x20);
                M2C_FIELD(arg2, s32 *, 0x210) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), s32 *, 0x30);
            } else {
                M2C_FIELD(arg2, s32 *, 0) = M2C_FIELD(temp_r0, s32 *, 0);
                M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s32 *, 4);
                temp_r1 = M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s8 **, 8);
                if (temp_r1 == NULL) {
                    M2C_FIELD(arg2, s8 *, 8) = 0;
                } else {
                    target_02069ec4((s8 *) (((u8 *)(arg2) + 8)), temp_r1, 0x100);
                }
                temp_r1_2 = M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s8 **, 0xC);
                if (temp_r1_2 == NULL) {
                    M2C_FIELD(arg2, s8 *, 0x108) = 0;
                } else {
                    target_02069ec4((s8 *) (((u8 *)(arg2) + 0x108)), temp_r1_2, 0x100);
                }
                M2C_FIELD(arg2, s32 *, 0x208) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s32 *, 0x10);
                M2C_FIELD(arg2, s32 *, 0x20C) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), u16 *, 0x14);
                M2C_FIELD(arg2, s32 *, 0x210) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s32 *, 0x18);
            }
            return 0;
        }
    }
    return 2;
}
