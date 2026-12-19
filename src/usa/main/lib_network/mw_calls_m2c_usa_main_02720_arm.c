/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2SendKeepAlive main_0206e43c_usa_m2c
#define gti2SendClose main_0206e3d8_usa_m2c
#define gti2SocketConnectionsThink main_0206f0d8_usa_m2c
#define gti2SendAccept main_0206e2f4_usa_m2c
#define gti2ConnectionFree main_0206e8b0_usa_m2c
#define gti2BeginReliableMessage target_0206dfc4
#define gti2EndReliableMessage target_0206e0b8
#define ArrayFree target_0204f7b8
#define TableFree target_0204fc98
#define gsimalloc target_020511fc
#define gsifree target_0205122c
#define gti2SendClosedOnSocket target_0206e734
#define PollDiscoveryPackets target_0206f480
#define TableMapSafe2 target_0204feec
#define current_time target_02050664
#define gti2SocketConnectionsThinkMap target_0206f080
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ArrayFree();
 TableFree();
 target_02050014();
 target_02050660();
 gsimalloc();
 gsifree();
 target_0206c584();
 gti2SendClosedOnSocket();
 PollDiscoveryPackets();
s32 TableMapSafe2();
s32 current_time();
s32 gti2BeginReliableMessage();
s32 gti2EndReliableMessage();
s32 gti2SocketConnectionsThinkMap();

s32 gti2SendKeepAlive(void *arg0) {
    s32 sp0;

    if (gti2BeginReliableMessage(arg0, 7, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 gti2SendClose(void *arg0) {
    s32 sp0;

    if (gti2BeginReliableMessage(arg0, 6, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 gti2SocketConnectionsThink(void *arg0) {
    s32 sp0;

    sp0 = current_time();
    if (TableMapSafe2(M2C_FIELD(arg0, s32 *, 0xC), gti2SocketConnectionsThinkMap, &sp0) == 0) {
        return 1;
    }
    return 0;
}

void main_0206eb88_usa_m2c(void) {
    gsimalloc(0xA0);
}

s32 gti2SendAccept(void *arg0) {
    s32 sp0;

    if (gti2BeginReliableMessage(arg0, 4, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(arg0) != 0) {
        return 1;
    }
    return 0;
}

void main_0206f7c0_usa_m2c(void) {
    PollDiscoveryPackets();
}

void gti2ConnectionFree(s32 *arg0) {
    target_0206c584(*arg0);
}

void main_0206e718_usa_m2c(void *arg0) {
    gti2SendClosedOnSocket(M2C_FIELD(arg0, void **, 8), M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, u16 *, 4));
}

void main_0206eb3c_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        M2C_FIELD(arg0, s32 *, 0x14) = 1;
        return;
    }
    target_02050014(M2C_FIELD(arg0, s32 *, 0));
    TableFree(M2C_FIELD(arg0, s32 *, 0xC));
    ArrayFree(M2C_FIELD(arg0, s32 *, 0x10));
    gsifree(arg0);
    target_02050660();
}

