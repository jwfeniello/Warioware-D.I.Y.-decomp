/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiAppendHeaderToBuffer main_02057190_usa_m2c
#define ghiAppendDataToBuffer target_02056f1c
#define strncpy target_020ab4f0
#define ghiAppendHeaderToBuffer_data_020c43ec target_020c43ec
#define ghiAppendHeaderToBuffer_data_020c43f0 target_020c43f0
#define gsXmlReadChildAsString target_02056744
#define GSISocketSelect target_02050204
#define gsirealloc target_02051214
#define ghiDoSend target_020577b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ghiAppendDataToBuffer();
 strncpy();
extern M2C_UNK ghiAppendHeaderToBuffer_data_020c43ec;
extern M2C_UNK ghiAppendHeaderToBuffer_data_020c43f0;
extern s32 gsXmlReadChildAsString();
s32 target_020501f4();
s32 GSISocketSelect();
s32 gsirealloc();
s32 ghiDoSend();

s32 main_02056804_usa_m2c(void *arg0, s32 arg1, s8 *arg2, s32 arg3) {
    s32 sp4;
    s32 sp0;
    s32 var_r1;
    s32 var_r2;

    sp4 = 0;
    sp0 = 0;
    if (gsXmlReadChildAsString(arg0, arg1, &sp4, &sp0) == 0) {
        *arg2 = 0;
        return 0;
    }
    var_r2 = sp0;
    if (arg3 < var_r2) {
        var_r2 = arg3;
    }
    strncpy(arg2, sp4, var_r2);
    var_r1 = arg3 - 1;
    if (var_r1 >= sp0) {
        var_r1 = sp0;
    }
    arg2[var_r1] = 0;
    return 1;
}

s32 main_02057324_usa_m2c(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 temp_r3;
    s32 var_r0;

loop_1:
    temp_r0 = GSISocketSelect(M2C_FIELD(arg0, s32 *, 0x4C), 0, &sp4, &sp0);
    if ((temp_r0 == -1) || ((temp_r0 == 1) && (sp0 != 0))) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 5;
        if (temp_r0 != -1) {
            var_r0 = 0;
        } else {
            var_r0 = target_020501f4(M2C_FIELD(arg0, s32 *, 0x4C));
        }
        M2C_FIELD(arg0, s32 *, 0x50) = var_r0;
        return 0;
    }
    if ((temp_r0 < 1) || (sp4 == 0)) {
        return 1;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x64);
    temp_r0_2 = ghiDoSend(arg0, M2C_FIELD(arg0, s32 *, 0x58) + temp_r3, M2C_FIELD(arg0, s32 *, 0x60) - temp_r3);
    if (temp_r0_2 == -1) {
        return 0;
    }
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x64) + temp_r0_2;
    M2C_FIELD(arg0, s32 *, 0x64) = temp_r1;
    if (temp_r1 >= (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
        return 1;
    }
    goto loop_1;
}

s32 main_020565e0_usa_m2c(void *arg0) {
    s32 temp_r0;
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 8) + 0x400;
    temp_r0 = gsirealloc(M2C_FIELD(arg0, s32 *, 0), temp_r4);
    if (temp_r0 == 0) {
        return 0;
    }
    if (temp_r0 != M2C_FIELD(arg0, s32 *, 0)) {
        M2C_FIELD(arg0, s32 *, 0) = temp_r0;
    }
    M2C_FIELD(arg0, s32 *, 8) = temp_r4;
    return 1;
}

s32 ghiAppendHeaderToBuffer(void *arg0, M2C_UNK *arg1, M2C_UNK *arg2) {
    if (ghiAppendDataToBuffer(arg0, arg1, 0) == 0) {
        return 0;
    }
    if (ghiAppendDataToBuffer(arg0, &ghiAppendHeaderToBuffer_data_020c43ec, 2) == 0) {
        return 0;
    }
    if (ghiAppendDataToBuffer(arg0, arg2, 0) == 0) {
        return 0;
    }
    if (ghiAppendDataToBuffer(arg0, &ghiAppendHeaderToBuffer_data_020c43f0, 2) != 0) {
        return 1;
    }
    return 0;
}

