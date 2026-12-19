/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2ConnectionThink main_0206c470_usa_m2c
#define ArrayFree target_0204f7b8
#define gsifree target_0205122c
#define TableMapSafe target_0204fea4
#define gti2AcceptConnection target_0206c1f4
#define gti2RejectConnection target_0206c250
#define gti2CloseConnection target_0206c4d8
#define gti2CheckTimeout target_0206c2f0
#define gti2SendRetries target_0206c394
#define gti2CheckPendingAck target_0206c400
#define gti2CheckKeepAlive target_0206c43c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ArrayFree();
 TableMapSafe();
 gsifree();
 gti2AcceptConnection();
 gti2RejectConnection();
 gti2CloseConnection();
 target_0206c918();
 target_0206eb80();
extern s32 gti2CheckTimeout();
extern s32 gti2SendRetries();
extern s32 gti2CheckPendingAck();
extern s32 gti2CheckKeepAlive();
extern s32 target_021cd1d4;
void target_0206c928();

void main_0206c680_usa_m2c(void) {
    gti2AcceptConnection();
}

void main_0206c918_usa_m2c(void *arg0) {
    gti2CloseConnection(arg0, 1);
}

void main_0206c938_usa_m2c(void *arg0) {
    if (target_021cd1d4 == 1) {
        return;
    }
    target_021cd1d4 = 1;
    TableMapSafe(M2C_FIELD(arg0, s32 *, 0xC), target_0206c928, 0);
    target_021cd1d4 = 0;
}

void main_0206c68c_usa_m2c(void) {
    gti2RejectConnection();
}

void main_0206c674_usa_m2c(void) {
    target_0206eb80();
}

void main_0206c928_usa_m2c(void **arg0) {
    target_0206c918(*arg0);
}

s32 gti2ConnectionThink(void *arg0, s32 arg1) {
    if (gti2CheckTimeout() == 0) {
        return 0;
    }
    if (gti2CheckKeepAlive(arg0, arg1) == 0) {
        return 0;
    }
    if (gti2SendRetries(arg0, arg1) == 0) {
        return 0;
    }
    if (gti2CheckPendingAck(arg0, arg1) != 0) {
        return 1;
    }
    return 0;
}

void main_0206c584_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x38) != 0) {
        gsifree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x44) != 0) {
        gsifree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x50) != 0) {
        gsifree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x5C) != 0) {
        ArrayFree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x60) != 0) {
        ArrayFree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x98) != 0) {
        ArrayFree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x9C) != 0) {
        ArrayFree();
    }
    gsifree(arg0);
}

