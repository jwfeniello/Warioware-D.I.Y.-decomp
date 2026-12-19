/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SetBuddyFriendData target_02244f24
#define DWC_SetGsProfileId target_02245758
#define DWCi_DeleteFriendFromList target_02219cb4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK DWCi_SetBuddyFriendData();
M2C_UNK target_02244fa0();
M2C_UNK DWC_SetGsProfileId();
extern M2C_UNK target_02252a08;
extern s32 DWCi_DeleteFriendFromList();
s32 target_022196bc();
s32 target_02244e10();
s32 target_02244e40();
s32 target_02244edc();

s32 ov030_02219dd0_usa_recovered_locals(s32 arg0, s32 arg1, s32 arg2) {
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    s32 var_r9;
    s32 var_r11;
    s32 var_r10;
    M2C_UNK *var_r4;

    var_r11 = arg1;
    sp0 = arg0;
    sp4 = arg2;
    spC = -1;
    var_r6 = 0;
    if (var_r11 > 0) {
        var_r9 = 0;
        sp8 = sp0;
        var_r8 = sp0;
        do {
            var_r5 = target_022196bc(var_r6);
            if (var_r5 != 0) {
                var_r7 = var_r6 + 1;
                if (var_r5 == sp4) {
                    spC = var_r6;
                }
                if (var_r7 < var_r11) {
                    var_r10 = (var_r7 * 0xC) + sp0;
                    var_r4 = &target_02252a08;
                    do {
                        if (var_r5 == target_022196bc(var_r7)) {
                            if ((target_02244edc(sp8) == 2) && (target_02244edc(var_r10) == 3)) {
                                DWC_SetGsProfileId(var_r8, var_r5);
                            }
                            if (target_02244e40(var_r10) != 0) {
                                DWCi_SetBuddyFriendData(var_r8);
                                if (target_02244e10(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r9) != 0) {
                                    target_02244fa0(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r9, 1);
                                }
                            }
                            DWCi_DeleteFriendFromList(sp0, var_r7, var_r6);
                            M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s8 *, 0x1D) = 1;
                        }
                        var_r10 += 0xC;
                        var_r7 += 1;
                    } while (var_r7 < var_r11);
                }
            }
            var_r6 += 1;
            sp8 += 0xC;
            var_r8 += 0xC;
            var_r9 += 0xC;
        } while (var_r6 < var_r11);
    }
    return spC;
}
