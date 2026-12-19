/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define str_contents target_022521ac
#define str_Y29udGVudHM target_0224f12c
#define DWCi_Ndi_encodeBASE64 target_02248fcc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK (*target_022566b4)(s32 *);
extern M2C_UNK str_contents;
extern s32 *(*target_022566a0)(s32, M2C_UNK);
extern s32 target_02249968();
extern s32 target_02249994();
extern s32 target_02249d3c();
extern s32 str_Y29udGVudHM;
extern s32 target_022566b0;
s32 target_02245cd0();
s32 target_02248fb0();
s32 DWCi_Ndi_encodeBASE64();
s32 target_0224a708(void *);

s32 ov030_0224a0dc_usa_recovered_operand(M2C_UNK *arg0, s32 *arg1, u32 arg2, M2C_UNK *arg3) {
    s32 *spC;
    s32 sp8;
    s32 temp_r0;
    s32 var_r6;
    s32 *temp_r0_2;

    s32 required = M2C_FIELD(arg0, u32 *, 0xAC); if (arg2 < (u32) required) {
        target_022566b0 = 7;
        return 0;
    }
    temp_r0 = target_0224a708(arg0);
    if (temp_r0 > 0x20) {
        target_022566b0 = 7;
        return 0;
    }
    if (temp_r0 <= 0) {
        var_r6 = 0;
    } else {
        var_r6 = target_02248fb0();
    }
    temp_r0_2 = target_022566a0(var_r6 + 1, 4);
    if (temp_r0_2 == NULL) {
        target_022566b0 = 1;
        return 0;
    }
    if (target_02249994(&spC, &sp8, &str_Y29udGVudHM, arg1, (s32) M2C_FIELD(arg0, u32 *, 0xAC), arg3) == 0) {
        target_022566b4(temp_r0_2);
        return 0;
    }
    if ((var_r6 <= 0) || (*((u8 *)temp_r0_2 + DWCi_Ndi_encodeBASE64(temp_r0_2, arg0, temp_r0)) = 0, (target_02245cd0(sp8, &str_contents, temp_r0_2) != 0))) {
        M2C_FIELD(spC, s32 *, 4) = 3;
        M2C_FIELD(spC, s32 **, 0x10) = temp_r0_2;
        M2C_FIELD(spC, u32 *, 0x14) = (u32) M2C_FIELD(arg0, u32 *, 0xAC);
        if (target_02249d3c(spC, sp8) != 0) {
            return 1;
        }
        target_022566b4(temp_r0_2);
        return 0;
    }
    target_02249968(spC, sp8);
    target_022566b4(temp_r0_2);
    target_022566b0 = 1;
    return 0;
}
