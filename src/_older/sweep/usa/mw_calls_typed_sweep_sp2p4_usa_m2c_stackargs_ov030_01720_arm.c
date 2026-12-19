/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_NdGetFileListNumAsync ov030_02249d9c_usa_m2c_stackargs_sweep_sp2p4_natural
#define str_Y291bnQ target_0224f114
#define gNdCountBuffer target_022567fc
#define nd_setupHttp target_02249994
#define nd_runHttp target_02249d3c
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 str_Y291bnQ;
extern s32 gNdCountBuffer;
s32 nd_setupHttp(s32 **, s32 *, s32 *, s32 *, s32, M2C_UNK *);
s32 nd_runHttp(s32 *, s32);

s32 DWCi_NdGetFileListNumAsync(s32 arg0) {
    s32 *outgoing_4;
    s32 outgoing_0;
    s32 *spC;
    s32 sp8;

    outgoing_0 = 0x80;
    outgoing_4 = 0;
    if (nd_setupHttp(&spC, &sp8, &str_Y291bnQ, &gNdCountBuffer, outgoing_0, outgoing_4) == 0) {
        return 0;
    }
    M2C_FIELD(spC, s32 *, 4) = 1;
    M2C_FIELD(spC, s32 *, 0x10) = arg0;
    if (nd_runHttp(spC, sp8) != 0) {
        return 1;
    }
    return 0;
}

