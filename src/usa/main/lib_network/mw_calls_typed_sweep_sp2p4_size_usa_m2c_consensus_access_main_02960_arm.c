/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
#define str_fields target_020c77c4
#define str_recordids target_020c77d4
#define str_ownerids target_020c77e4
#define gsXmlWriteIntElement target_020560a0
#define str_string target_020c77cc
#define gsXmlWriteStringElement target_02055f18
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c77c0;
extern s32 str_fields;
extern s32 str_string;
extern s32 str_recordids;
extern s32 target_020c77e0;
extern s32 str_ownerids;
s32 target_02055e04();
s32 target_02055e84();
s32 gsXmlWriteStringElement();
s32 gsXmlWriteIntElement();
void gsifree();

void main_02077458_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r6;

    target_02055e04(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_fields);
    var_r6 = 0;
    if (arg2 > 0) {
        do {
            gsXmlWriteStringElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_string, *(s32 *)((u8 *)arg1 + (var_r6 * 4)));
            var_r6 += 1;
        } while (var_r6 < arg2);
    }
    target_02055e84(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_fields);
}

void main_020774cc_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r6;

    target_02055e04(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_recordids);
    var_r6 = 0;
    if (arg2 > 0) {
        do {
            gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77e0, *(s32 *)((u8 *)arg1 + (var_r6 * 4)));
            var_r6 += 1;
        } while (var_r6 < arg2);
    }
    target_02055e84(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_recordids);
}

void main_02077540_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r6;

    target_02055e04(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_ownerids);
    var_r6 = 0;
    if (arg2 > 0) {
        do {
            gsXmlWriteIntElement(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77e0, *(s32 *)((u8 *)arg1 + (var_r6 * 4)));
            var_r6 += 1;
        } while (var_r6 < arg2);
    }
    target_02055e84(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &str_ownerids);
}

/* Older version, not used by the build: the current source of this function is src/sweep/usa/mw_calls_typed_sweep_sp2p4_size_usa_m2c_consensus_abi_main_02960_arm.c. */
void main_02077b48_usa_m2c_consensus_access_sweep_sp2p4_calls_s(s32 arg0, s32 arg1, s32 *arg2) {
    s32 var_r5;
    s32 var_r6;
    void *temp_r0;
    void *temp_r1;
    void *temp_r1_2;

    if (arg2 == NULL) {
        return;
    }
    var_r5 = 0;
    if (arg1 > 0) {
        do {
            var_r6 = 0;
            if (arg0 > 0) {
                do {
                    temp_r1 = arg2[var_r5] + (var_r6 * 0x10);
                    if (M2C_FIELD(temp_r1, s32 *, 4) == 8) {
                        temp_r0 = M2C_FIELD(temp_r1, void **, 8);
                        if (temp_r0 != NULL) {
                            gsifree(temp_r0);
                        }
                    }
                    temp_r1_2 = arg2[var_r5] + (var_r6 * 0x10);
                    if (M2C_FIELD(temp_r1_2, s32 *, 4) == 5) {
                        gsifree(M2C_FIELD(temp_r1_2, void **, 8));
                    }
                    var_r6 += 1;
                } while (var_r6 < arg0);
            }
            gsifree((void *) arg2[var_r5]);
            var_r5 += 1;
        } while (var_r5 < arg1);
    }
    gsifree(arg2);
}

