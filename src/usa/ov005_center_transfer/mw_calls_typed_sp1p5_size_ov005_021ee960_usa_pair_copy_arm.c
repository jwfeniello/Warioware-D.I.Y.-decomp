/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferRecordPayloadLoad ov005_021ee960_usa_pair_copy
#define GetTransferRecordInPair target_021ed528
#define GetTransferRecordPayloadBuffer target_02202954
#define StartTransferPayloadLoad target_022034c8
#define StartTransferPayloadLoadAlt target_02203508
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_02205fa0;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 GetTransferRecordInPair();
extern s32 GetTransferRecordPayloadBuffer();
extern s32 StartTransferPayloadLoad();
extern s32 StartTransferPayloadLoadAlt();

void StartTransferRecordPayloadLoad(void *arg0) {
    s32 sp0;
    s32 temp_r1;
    void *temp_r4;

    temp_r4 = GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
    sp0 = 0;
    temp_r1 = GetTransferRecordPayloadBuffer((s32) arg0, (void **) target_021a2b80, &sp0);
    if (M2C_FIELD(temp_r4, s32 *, 0x14) == sp0) {
        StartTransferPayloadLoadAlt((u32 *) arg0, temp_r1, sp0, 0);
    } else {
        StartTransferPayloadLoad((u32 *) arg0, temp_r1, sp0, 0);
    }
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(M2C_FIELD(arg0, s32 *, 0x2588)) = *(const Pair *)&(M2C_FIELD(&target_02205fa0, s32 *, 0x498)); }
}
