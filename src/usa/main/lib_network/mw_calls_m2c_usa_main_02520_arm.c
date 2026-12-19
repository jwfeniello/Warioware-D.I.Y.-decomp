/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiRemoveProfileByID main_0206712c_usa_m2c
#define gpiRemoveProfile main_02067160_usa_m2c
#define TableRemove target_0204fdb0
#define gpiSendGetInfo target_020648a0
#define gpiAddOperation target_020655d0
#define gpiGetProfile target_02066fe0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 TableRemove();
s32 gpiSendGetInfo();
s32 gpiAddOperation();
s32 gpiGetProfile();

void gpiRemoveProfileByID(void **arg0, s32 arg1) {
    void *sp0;
    void *temp_r4;

    temp_r4 = *arg0;
    if (gpiGetProfile(arg0, arg1, &sp0) == 0) {
        return;
    }
    TableRemove(M2C_FIELD(temp_r4, s32 *, 0x5C8), sp0);
}

s32 main_02066614_usa_m2c(void **arg0, void *arg1) {
    void *spC;
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = gpiAddOperation(arg0, 2, 0, &spC, 0, 0, 0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    var_r0 = gpiSendGetInfo(arg0, M2C_FIELD(arg1, s32 *, 0x10), M2C_FIELD(spC, s32 *, 0x18));
    if (var_r0 == 0) {
        M2C_FIELD(arg1, s32 *, 0) = 0x65;
        var_r0 = 0;
    }
    return var_r0;
}

void gpiRemoveProfile(void **arg0) {
    TableRemove(M2C_FIELD(*arg0, s32 *, 0x5C8));
}

