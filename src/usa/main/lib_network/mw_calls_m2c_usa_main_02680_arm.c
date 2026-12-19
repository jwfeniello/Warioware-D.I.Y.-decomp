/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2HandleAppUnreliable main_0206cc10_usa_m2c
#define gti2HandleAccept main_0206cfd0_usa_m2c
#define gti2IncomingBufferMessageCompare main_0206d1cc_usa_m2c
#define gti2HandlePing main_0206d798_usa_m2c
#define gti2ConnectionCommunicationError target_0206cad4
#define gti2SNDiff target_0206ca30
#define gti2UShortFromBuffer target_0206c9fc
#define gti2HandleESN target_0206cb14
#define ArrayLength target_0204f800
#define gti2ConnectedCallback target_0206bb64
#define gti2ReceivedCallback target_0206bc0c
#define gti2ReceiveFilterCallback target_0206be98
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gti2SNDiff();
 target_0206e704();
extern s32 gti2UShortFromBuffer();
extern s32 gti2ConnectionCommunicationError();
extern s32 gti2HandleESN();
s32 ArrayLength();
s32 gti2ConnectedCallback();
s32 gti2ReceivedCallback();
s32 gti2ReceiveFilterCallback();

s32 gti2HandleAppUnreliable(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    if ((temp_r0 != 5) && (temp_r0 != 6)) {
        return 1;
    }
    if (ArrayLength(M2C_FIELD(arg0, s32 *, 0x9C)) != 0) {
        if (gti2ReceiveFilterCallback(arg0, 0, arg1, arg2, 0) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    if (gti2ReceivedCallback(arg0, arg1, arg2, 0) != 0) {
        return 1;
    }
    return 0;
}

s32 gti2HandleAccept(void *arg0) {
    s32 var_r0;

    if (M2C_FIELD(arg0, s32 *, 0xC) != 1) {
        if ((s32) gti2ConnectionCommunicationError() != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = 5;
    if (gti2ConnectedCallback(arg0, 0, 0, 0) != 0) {
        return 1;
    }
    return 0;
}

void gti2IncomingBufferMessageCompare(void *arg0, void *arg1) {
    gti2SNDiff(M2C_FIELD(arg0, u16 *, 0xC), M2C_FIELD(arg1, u16 *, 0xC));
}

s32 main_0206d670_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;

    if (arg2 != 2) {
        if ((s32) gti2ConnectionCommunicationError() != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    if (gti2HandleESN(arg0, gti2UShortFromBuffer(arg1, 0)) != 0) {
        return 1;
    }
    return 0;
}

void gti2HandlePing(void) {
    target_0206e704();
}

