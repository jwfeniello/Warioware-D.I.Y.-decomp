/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TeamOpString main_0206b4ac_usa_m2c_sweep_sp2p4_frame_44
#define PlayerOpInt main_0206b508_usa_m2c_sweep_sp2p4_frame_44
#define OS_SPrintf target_02092cbc
#define GetTeamIndex target_0206b25c
#define GetPlayerIndex target_0206b28c
#define ServerOpInt target_0206b2bc
#define ServerOpString target_0206b394
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK OS_SPrintf();
extern M2C_UNK target_020c5ae8;
extern M2C_UNK target_020c5af0;
extern s32 GetTeamIndex();
extern s32 GetPlayerIndex();
extern s32 ServerOpInt();
extern s32 ServerOpString();

void main_0206b3f0_usa_m2c_sweep_sp2p4_frame_44(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), M2C_UNK arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;

    OS_SPrintf(&frame.sp4, &target_020c5ae8, arg1, GetTeamIndex(arg0, arg4));
    ServerOpInt(arg0, &frame.sp4, arg2, arg3, arg4);
}

void TeamOpString(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), s32 *arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;

    OS_SPrintf(&frame.sp4, &target_020c5ae8, arg1, GetTeamIndex(arg0, arg4));
    ServerOpString(arg0, &frame.sp4, arg2, arg3, arg4);
}

void PlayerOpInt(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), M2C_UNK arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;

    OS_SPrintf(&frame.sp4, &target_020c5af0, arg1, GetPlayerIndex(arg0, arg4));
    ServerOpInt(arg0, &frame.sp4, arg2, arg3, arg4);
}

void main_0206b5c4_usa_m2c_sweep_sp2p4_frame_44(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), s32 *arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;

    OS_SPrintf(&frame.sp4, &target_020c5af0, arg1, GetPlayerIndex(arg0, arg4));
    ServerOpString(arg0, &frame.sp4, arg2, arg3, arg4);
}

