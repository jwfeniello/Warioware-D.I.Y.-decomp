/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TableFree target_0204fc98
#define sb_server_StringHash_02073ec0 target_02073ec0
#define SBServerListDisconnect target_02074e18
#define SBSendMessageToServer target_02076188
#define SBSendNatNegotiateCookieToServer target_020762b0
#define TableNew2 target_0204fc1c
#define TableCount target_0204fce4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 TableFree();
 target_02073094();
 sb_server_StringHash_02073ec0();
 SBServerListDisconnect();
 SBSendMessageToServer();
 SBSendNatNegotiateCookieToServer();
extern s8 *target_021cd8b0;
s32 TableNew2();
s32 TableCount();
s32 target_020501d8();
s32 target_02073634();
void target_02073624();
void target_02073648();

s32 main_020738d4_usa_m2c(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x15) & 2) == 2) {
        return 1;
    }
    return 0;
}

void main_020736bc_usa_m2c(void) {
    if (M2C_FIELD(&target_021cd8b0, s32 *, 4) == 0) {
        return;
    }
    if (TableCount() != 0) {
        return;
    }
    TableFree(M2C_FIELD(&target_021cd8b0, s32 *, 4));
    M2C_FIELD(&target_021cd8b0, s32 *, 4) = 0;
}

s32 main_02073658_usa_m2c(void) {
    if (M2C_FIELD(&target_021cd8b0, s32 *, 4) == 0) {
        M2C_FIELD(&target_021cd8b0, s32 *, 4) = TableNew2(8, 0x64, 2, target_02073624, target_02073634, target_02073648);
    }
    return M2C_FIELD(&target_021cd8b0, s32 *, 4);
}

void main_02073f3c_usa_m2c(s8 **arg0) {
    sb_server_StringHash_02073ec0(*arg0);
}

void main_020742ac_usa_m2c(s32 arg0) {
    SBServerListDisconnect(arg0 + 0x4C);
    target_02073094(arg0);
}

s32 main_02074050_usa_m2c(s32 arg0) {
    if (arg0 == M2C_FIELD(&target_021cd8b0, s32 *, 8)) {
        return 1;
    }
    return 0;
}

void main_0207424c_usa_m2c(s32 arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3) {
    SBSendNatNegotiateCookieToServer(arg0 + 0x4C, target_020501d8(arg1), (u16) ((u8) (arg2 >> 8) | ((arg2 << 8) & 0xFF00)), arg3);
}

void main_020741f4_usa_m2c(s32 arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3, s32 arg4) {
    SBSendMessageToServer(arg0 + 0x4C, target_020501d8(arg1), (u16) ((u8) (arg2 >> 8) | ((arg2 << 8) & 0xFF00)), arg3, arg4);
}

