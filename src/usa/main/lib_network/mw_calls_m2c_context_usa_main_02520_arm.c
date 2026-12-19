/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiCheckTimedOutPeerOperations target_0206620c
#define gpiProcessPeerInitiatingConnection target_02065864
#define gpiProcessPeerAcceptingConnection target_02065b74
#define gpiProcessPeerConnected target_02065e90
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gpiCheckTimedOutPeerOperations();
extern s32 gpiProcessPeerInitiatingConnection();
extern s32 gpiProcessPeerAcceptingConnection();
extern s32 gpiProcessPeerConnected();

s32 main_020662d4_usa_context(void **arg0, void *arg1) {
    s32 temp_r2;
    s32 var_r4;

    temp_r2 = M2C_FIELD(arg1, s32 *, 0);
    var_r4 = 0;
    if (temp_r2 == 0x64) {
        return 3;
    }
    if (temp_r2 != 0x69) {
        if (M2C_FIELD(arg1, s32 *, 4) != 0) {
            var_r4 = gpiProcessPeerInitiatingConnection(arg0, arg1);
        } else {
            var_r4 = gpiProcessPeerAcceptingConnection(arg0, arg1);
        }
    }
    if ((var_r4 == 0) && (M2C_FIELD(arg1, s32 *, 0) == 0x69)) {
        var_r4 = gpiProcessPeerConnected(arg0, arg1);
        gpiCheckTimedOutPeerOperations(arg0, arg1);
    }
    return var_r4;
}

