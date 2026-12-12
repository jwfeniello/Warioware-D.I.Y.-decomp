/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteSaveRecordToCard main_0202c600_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define GetSaveRecordSize target_0202d410
#define gBackupDevice target_0219f920
#define GetSaveBlockOffset target_020285b4
#define StartCardLoadThread target_020074dc
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define DC_FlushRange target_02093e28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gBackupDevice;
s32 GetSaveBlockOffset(s32, u8);
s32 GetSaveRecordSize(u8);
void StartCardLoadThread(void *, s32, s32, s32);
void ComputeRecordChecksum(void *);
void ComputeSaveRecordChecksum(void *);
void DC_FlushRange(s32, s32);

void WriteSaveRecordToCard(void *arg0, u8 arg1, s32 arg2) {
    s32 temp_r7;
    void *temp_r8;

    if (M2C_FIELD(arg0, s32 *, 0x28B24) == -1) {
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 0) = 0x11;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 2) = 0x11;
    ComputeRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    ComputeSaveRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    temp_r8 = M2C_FIELD(arg0, void **, 0x28B2C);
    DC_FlushRange((s32) temp_r8, GetSaveRecordSize(arg1));
    temp_r7 = GetSaveBlockOffset((s32) arg1, (u8) M2C_FIELD(arg0, s32 *, 0x28B24));
    StartCardLoadThread(&gBackupDevice, temp_r7, (s32) temp_r8, GetSaveRecordSize(arg1));
    M2C_FIELD(((arg1 * 0xB6) + (s32) arg0 + (arg2 * 2)), s16 *, 0x6E0) = (s16) (M2C_FIELD(arg0, s32 *, 0x28B24) + 1);
}

