/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferForwardRecordPairCommand ov005_021ef388_usa_pair_copy
#define GetTransferContext_020263b8 target_020263b8
#define ForwardConnectionCommand target_02026894
#define GetTransferRecordInPair target_021ed528
#define UpdateTransferRecordValue target_021ef72c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_02203928;
extern M2C_UNK target_02203b5c;
extern M2C_UNK target_02205fa0;
extern s32 GetTransferContext_020263b8();
extern s32 ForwardConnectionCommand();
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 GetTransferRecordInPair();
extern s32 UpdateTransferRecordValue();

void TransferForwardRecordPairCommand(void *arg0) {
    s32 *temp_r5;
    s8 *temp_r0;

    temp_r5 = GetTransferContext_020263b8();
    temp_r0 = GetTransferRecordInPair((s32) arg0, target_021a2b80, target_021a2bd0);
    *temp_r0 = 1;
    ForwardConnectionCommand((s32) temp_r5, (s32) &target_02203b5c, (s32) (temp_r0 + 4), 1, &target_02203928, 1, UpdateTransferRecordValue, arg0);
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(M2C_FIELD(arg0, s32 *, 0x2588)) = *(const Pair *)&(M2C_FIELD(&target_02205fa0, s32 *, 0x330)); }
}
