/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferRecordPairState ov005_021ee8b0_usa_m2c_sweep_sp2p4_aggregate_s
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_Call02020fe4_02026884 target_02026884
#define Transfer_Call02022360 target_020267d0
#define GetTransferRecordInPair target_021ed528
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK Transfer_Call02020fe4_02026884();
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022360();
void * GetTransferRecordInPair();

void GetTransferRecordPairState(void *arg0) {
    u32 sp4;
    u32 sp0;
    s32 temp_r5;
    s32 var_r0;
    u32 *var_r3;
    u32 temp_r1;
    void *temp_r0;

    if (Transfer_Call02022360(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        temp_r5 = GetTransferContext_020263b8();
        temp_r0 = GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
        sp0 = 0x111F4;
        temp_r1 = M2C_FIELD(temp_r0, u32 *, 0x14);
        sp4 = temp_r1;
        if (temp_r1 > 0x111F4U) {
            var_r3 = &sp0;
        } else {
            var_r3 = &sp4;
        }
        Transfer_Call02020fe4_02026884(temp_r5, M2C_FIELD(temp_r0, s32 *, 0x10), arg0 + 0x39FB4, *var_r3);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x4a0);
    }
}

