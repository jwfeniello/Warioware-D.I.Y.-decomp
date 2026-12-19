/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_CheckResvCommand ov030_0221e518_usa_Function
#define gpIsBuddy target_0205dd50
#define DWCi_GetFriendListIndex target_02219704
#define DWCi_GetAIDFromProfileID target_022209f4
#define DWCi_IsFriendByIdxList target_02220984
#define qr2_send_statechanged target_02071188
#define DWCi_CancelReservation target_0221eff0
#define DWCi_HandleMatchCommandError target_0221ea68
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" {
int DWCi_GetAIDFromProfileID(int, int);
u8 *target_02221b20(void);
int gpIsBuddy(int, int);
int DWCi_GetFriendListIndex(int);
int DWCi_IsFriendByIdxList(int);
void qr2_send_statechanged(int);
void DWCi_CancelReservation(int);
int DWCi_HandleMatchCommandError(void);
extern u8 target_02252a1c[];
}

extern "C" int DWCi_CheckResvCommand(int id, int a, int b, int mode, int force) {
    if (DWCi_GetAIDFromProfileID(id, 0) != 0xff)
        return 0xff;
    int result;
    u8 *g;
    u8 *h;
    switch (target_02221b20()[0x15]) {
    case 1:
        if (gpIsBuddy(*(int *)target_02221b20(), id) == 0 || DWCi_GetFriendListIndex(id) == -1) {
            result = 0xff;
            break;
        }
        if (DWCi_IsFriendByIdxList(id) == 0) {
            result = 3;
            break;
        }
        // fall through
    case 0: {
        if (mode == target_02221b20()[0x15] && target_02221b20()[0x1a9] == 0) {
            g = target_02221b20();
            h = target_02221b20();
            if (g[0x14] != h[0x16]) {
                if (target_02221b20()[0x17] == 0)
                    goto proceed;
                g = target_02221b20();
                h = target_02221b20();
                if (I32(g, 0x20) != I32(h, 0x200))
                    goto proceed;
            }
        }
        result = 3;
        if (target_02221b20()[0x15] == 0 &&
            I32(I32(target_02221b20(), 0x10), 0xb4) == 0 &&
            target_02221b20()[0x17] != 0) {
            g = target_02221b20();
            h = target_02221b20();
            if (I32(g, 0x20) == I32(h, 0x200))
                qr2_send_statechanged(I32(target_02221b20(), 0x10));
        }
        break;
    proceed:
        if ((I32(target_02221b20(), 0x1a0) != 3 && I32(target_02221b20(), 0x1a0) != 4) ||
            (I32(target_02221b20(), 0x1c) == 0 && U16(target_02221b20(), 0x1a) == 0) ||
            (a == 0 && b == 0)) {
            result = 4;
            break;
        }
        if (I32(target_02221b20(), 0x204) == 0) {
            result = 2;
            break;
        }
        if (id == I32(target_02221b20(), 0x204)) {
            if (force != 0 ||
                (I32(target_02221b20(), 0x200) < id && id != I32(target_02221b20(), 0x208)))
                result = 2;
            else
                result = 0xff;
            break;
        }
        if (force == 0 &&
            (I32(target_02221b20(), 0x200) >= id || I32(target_02221b20(), 0x208) != 0)) {
            result = 3;
            break;
        }
        DWCi_CancelReservation(I32(target_02221b20(), 0x204));
        if (DWCi_HandleMatchCommandError() != 0)
            return 0xff;
        result = 2;
        break;
    }
    case 2:
        if (gpIsBuddy(*(int *)target_02221b20(), id) == 0 || DWCi_GetFriendListIndex(id) == -1) {
            result = 0xff;
            break;
        }
        if (mode != 3) {
            result = 3;
            break;
        }
        g = target_02221b20();
        h = target_02221b20();
        if (g[0x14] == h[0x16]) {
            result = 3;
            break;
        }
        if (target_02252a1c[0x1c] == 1 && target_02252a1c[0x1d] == 1) {
            result = 0x13;
            break;
        }
        if (I32(target_02221b20(), 0x1a0) == 10 &&
            (I32(target_02221b20(), 0x1c) != 0 || U16(target_02221b20(), 0x1a) != 0) &&
            (a != 0 || b != 0))
            result = 2;
        else
            result = 4;
        break;
    }
    return result;
}
