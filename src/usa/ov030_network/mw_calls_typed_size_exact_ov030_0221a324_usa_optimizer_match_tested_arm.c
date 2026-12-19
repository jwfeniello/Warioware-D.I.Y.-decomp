/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GetUserData target_02218530
#define gpAuthBuddyRequest target_0205d9e0
#define gpDenyBuddyRequest target_0205da30
#define OS_SNPrintf target_02092cfc
#define DWC_SetGsProfileId target_02245758
#define DWC_LoginIdToUserName target_0224578c
#define memcmp target_020a8d1c
#define strcmp target_020ab570
#define DWC_GetGsProfileId target_02245634
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK gpAuthBuddyRequest();
M2C_UNK gpDenyBuddyRequest();
M2C_UNK OS_SNPrintf();
M2C_UNK target_02244f70();
M2C_UNK target_02244fa0();
M2C_UNK DWC_SetGsProfileId();
M2C_UNK DWC_LoginIdToUserName();
extern M2C_UNK target_02250840;
extern M2C_UNK target_02252a08;
s32 memcmp();
unsigned short strcmp();
s32 target_02219f1c();
s32 target_02244e10();
s32 target_02244edc();
s32 DWC_GetGsProfileId();
void * DWCi_GetUserData();

#pragma optimize_for_size off
void ov030_0221a324_usa_optimizer_match(M2C_UNK arg0, void *arg1) {
    struct { u8 bytes[23]; } sp11;
    struct { u8 bytes[5]; } spC;
    s32 temp_r8;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    u32 temp_r1_2;
    void *temp_r1;

    var_r6 = 0;
    if (M2C_FIELD(arg1, s32 *, 0) != 0) {
        return;
    }
    var_r5 = 0;
    if ((s32) M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x14) > 0) {
        var_r7 = 0;
        do {
            if (target_02244edc(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) == 1) {
                DWC_LoginIdToUserName(DWCi_GetUserData(), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, &sp11);
                if (strcmp(&sp11, arg1 + 0x8E) == 0) {
                    gpAuthBuddyRequest(arg0, M2C_FIELD(arg1, s32 *, 4));
                    DWC_SetGsProfileId(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, M2C_FIELD(arg1, s32 *, 4));
                    target_02244f70(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    if (target_02244e10(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) != 0) {
                        target_02244fa0(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    }
                    var_r6 = 1;
                }
            } else if ((target_02244edc(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) == 3) || (target_02244edc(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) == 2)) {
                temp_r1_2 = M2C_FIELD(DWCi_GetUserData(), u32 *, 0x24);
                OS_SNPrintf(&spC, 5, &target_02250840, (u8) (temp_r1_2 >> 0x18), (s32) (u8) (temp_r1_2 >> 0x10), (s32) (u8) (temp_r1_2 >> 8), (s32) (u8) temp_r1_2);
                s32 field_value_33;
                field_value_33 = M2C_FIELD(arg1, s32 *, 4);
                temp_r8 = field_value_33;
                if ((temp_r8 == DWC_GetGsProfileId(DWCi_GetUserData(), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7)) && (memcmp(&spC, arg1 + 0x97, 4) == 0)) {
                    gpAuthBuddyRequest(arg0, temp_r8);
                    target_02244f70(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    if (target_02244e10(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) != 0) {
                        target_02244fa0(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    }
                    var_r6 = 1;
                }
            }
            var_r7 += 0xC;
            var_r5 += 1;
        } while (var_r5 < (s32) M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x14));
    }
    if (var_r6 != 0) {
        target_02219f1c(M2C_FIELD(arg1, s32 *, 4));
        return;
    }
    gpDenyBuddyRequest(arg0, M2C_FIELD(arg1, s32 *, 4));
}
