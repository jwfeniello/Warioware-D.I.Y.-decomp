/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteSaveRecordGroupToCard main_0202c52c_usa_related_routine
#define GetSaveRecordSize target_0202d410
#define StartCardLoadThread target_020074dc
#define FillEmptyGroupSlots target_020289f0
#define DC_FlushRange target_02093e28
#define GetSaveBlockOffset target_020285b4
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK StartCardLoadThread();
M2C_UNK FillEmptyGroupSlots();
M2C_UNK DC_FlushRange();
extern M2C_UNK target_0219f920;
s32 GetSaveBlockOffset();
s32 GetSaveRecordSize();
void ComputeRecordChecksum();
void ComputeSaveRecordChecksum();

void WriteSaveRecordGroupToCard(void *arg0, u8 arg1) {
    s32 temp_r6;
    void *temp_r7;

    if (M2C_FIELD(arg0, s32 *, 0x28B24) == -1) {
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 0) = 0x11;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 2) = 0x11;
    ComputeRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    ComputeSaveRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    temp_r7 = M2C_FIELD(arg0, void **, 0x28B2C);
    DC_FlushRange((s32) temp_r7, GetSaveRecordSize(arg1));
    temp_r6 = GetSaveBlockOffset(arg1, (u8) M2C_FIELD(arg0, s32 *, 0x28B24));
    StartCardLoadThread(&target_0219f920, temp_r6, (s32) temp_r7, GetSaveRecordSize(arg1));
    M2C_FIELD(((arg1 * 4) + (s32) arg0 + (M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x28B30) * 2)), s16 *, 0x6D4) = (s16) (M2C_FIELD(arg0, s32 *, 0x28B24) + 1);
    FillEmptyGroupSlots(arg0, arg1, M2C_FIELD(arg0, s32 *, 0x28B24));
}
