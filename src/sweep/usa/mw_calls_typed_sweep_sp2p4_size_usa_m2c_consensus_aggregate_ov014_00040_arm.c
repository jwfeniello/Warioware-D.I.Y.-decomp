/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearRecordSlotAndChangeMode ov014_021e15e4_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define gNoCallback target_020bfc00
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditTarget target_021a2c94
#define ClearRecordSlotIfUnused target_021e2378
#define RequestSceneMode target_02002298
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_0219f010;
extern s32 target_021a2c10;
extern s32 target_021a2c28;
extern s32 gGraphicsEditFrame;
extern s32 gGraphicsEditTarget;
s32 ClearRecordSlotIfUnused(void *, s32);
void RequestSceneMode(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);

void ClearRecordSlotAndChangeMode(void *arg0) {
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    if (target_021a2c10 == 0) {
        RequestSceneMode(M2C_FIELD(arg0, void **, 0x10), 0xB);
        gGraphicsEditTarget = 2;
        gGraphicsEditFrame = target_021a2c28;
        ClearRecordSlotIfUnused(arg0, target_021a2c28);
        return;
    }
    ShowControlWithParams(arg0 + 0x69C4, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x6a78) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

