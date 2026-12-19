/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define available_SendPacket main_020512c0_usa_m2c
#define gsiMemoryCallbacksSet main_020511e0_usa_m2c
#define gLastSocketError target_021cca7c
#define nonport_sendto target_02050140
#define current_time target_02050664
#define gsCryptRSAPKCS1EncryptBuffer target_02051b48
#define available_SendPacket_bss_021ccb84 target_021ccb84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 nonport_sendto();
 target_02050544();
 current_time();
 gsCryptRSAPKCS1EncryptBuffer();
extern M2C_UNK gLastSocketError;
extern M2C_UNK target_021ccb78;
extern M2C_UNK target_021ccb7c;
extern M2C_UNK available_SendPacket_bss_021ccb84;
extern s32 target_02051608();

void available_SendPacket(void) {
    nonport_sendto(M2C_FIELD(&target_021ccb78, s32 *, 0), &available_SendPacket_bss_021ccb84, M2C_FIELD(&target_021ccb78, s32 *, 0x4C), 0, &target_021ccb7c, 8);
    M2C_FIELD(&target_021ccb78, u32 *, 0x50) = current_time();
}

void main_02051614_usa_m2c(void) {
    target_02050544(target_02051608() + 0x10);
}

void gsiMemoryCallbacksSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(&gLastSocketError, s32 *, 8) = arg0;
    M2C_FIELD(&gLastSocketError, s32 *, 0xC) = arg1;
    M2C_FIELD(&gLastSocketError, s32 *, 0x10) = arg2;
    M2C_FIELD(&gLastSocketError, s32 *, 0x14) = arg3;
}

void main_02051b3c_usa_m2c(void) {
    gsCryptRSAPKCS1EncryptBuffer();
}

