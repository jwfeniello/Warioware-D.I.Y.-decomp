/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
#define gpiRemoveProfile target_02067160
#define gpiProfileMap target_0206723c
#define gpiFixBuddyIndices target_020607d0
#define gpiAppendIntToBuffer target_02060bcc
#define ArrayFree target_0204f7b8
#define str_Invalid_profile target_020c4b78
#define str_sesskey_020c4a08 target_020c4a08
#define str_final_020c4a2c target_020c4a2c
#define str_delbuddy target_020c4bb8
#define str_delprofileid target_020c4bc4
#define gpiGetProfile target_02066fe0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK ArrayFree();
M2C_UNK gsifree();
M2C_UNK gpiRemoveProfile();
M2C_UNK gpiProfileMap();
M2C_UNK target_0206a260();
extern M2C_UNK str_Invalid_profile;
extern s8 str_sesskey_020c4a08;
extern s8 str_final_020c4a2c;
extern s8 str_delbuddy;
extern s8 str_delprofileid;
s32 gpiFixBuddyIndices();
s32 gpiGetProfile();
s32 target_02067394();
void target_02060b9c();
void gpiAppendIntToBuffer();

s32 main_02060814_usa_m2c_abi_sweep_sp2p4_byte(s32 **arg0, s32 arg1, s32 arg2) {
    void *sp0;
    s32 *temp_r1;
    s32 *temp_r1_2;
    s32 *temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;

    temp_r4 = *arg0;
    if (gpiGetProfile(arg0, arg1, &sp0) == 0) {
        target_0206a260(arg0, &str_Invalid_profile);
        return 2;
    }
    if (arg2 == 1) {
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &str_delbuddy);
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &str_sesskey_020c4a08);
        gpiAppendIntToBuffer(arg0, ((void *)temp_r4) + 0x210, M2C_FIELD(temp_r4, s32 *, 0x198));
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &str_delprofileid);
        gpiAppendIntToBuffer(arg0, ((void *)temp_r4) + 0x210, M2C_FIELD(sp0, s32 *, 0));
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &str_final_020c4a2c);
    }
    temp_r1 = M2C_FIELD(sp0, s32 **, 8);
    if (temp_r1 != NULL) {
        temp_r5 = M2C_FIELD(temp_r1, s32 *, 0);
        gsifree(M2C_FIELD(temp_r1, s32 **, 8));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 8), s32 *, 8) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 8), s32 **, 0xC));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 8), s32 *, 0xC) = 0;
        gsifree(M2C_FIELD(sp0, s32 **, 8));
        M2C_FIELD(sp0, s32 **, 8) = NULL;
        if (target_02067394(sp0) != 0) {
            gpiRemoveProfile(arg0, sp0);
        }
        M2C_FIELD(temp_r4, s32 *, 0x5D0) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x5D0) - 1);
        gpiProfileMap(arg0, gpiFixBuddyIndices, temp_r5);
    }
    temp_r1_2 = M2C_FIELD(sp0, s32 **, 0xC);
    if (temp_r1_2 != NULL) {
        temp_r5_2 = M2C_FIELD(temp_r1_2, s32 *, 0);
        gsifree(M2C_FIELD(temp_r1_2, s32 **, 8));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 8) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 **, 0xC));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0xC) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 **, 0x10));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x10) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 **, 0x14));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x14) = 0;
        gsifree(M2C_FIELD(sp0, s32 **, 0xC));
        M2C_FIELD(sp0, s32 **, 0xC) = NULL;
        if (M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x38) != 0) {
            ArrayFree();
            M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x38) = 0;
        }
        if (target_02067394(sp0) != 0) {
            gpiRemoveProfile(arg0, sp0);
        }
        M2C_FIELD(temp_r4, s32 *, 0x5D0) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x5D0) - 1);
        gpiProfileMap(arg0, gpiFixBuddyIndices, temp_r5_2);
    }
    return 0;
}

