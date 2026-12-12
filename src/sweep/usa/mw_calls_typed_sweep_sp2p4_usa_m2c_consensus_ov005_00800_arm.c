/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferRecordData ov005_02202a90_usa_m2c_consensus_sweep_sp2p4_natural
#define gSaveManager target_021a2d24
#define NormalizeTransferMode target_0220247c
#define LoadTransferRecordArchive target_0202b44c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021c5d28;
extern s32 gSaveManager;
s32 NormalizeTransferMode(s32);
void LoadTransferRecordArchive(M2C_UNK *, s32);
void MemCopyAsm(void *, u32, u32);

void LoadTransferRecordData(void *arg0, s32 arg1, s32 arg2) {
    LoadTransferRecordArchive(&gSaveManager, NormalizeTransferMode(arg1));
    if (arg2 == 0) {
        return;
    }
    MemCopyAsm(&target_021c5d28, (arg1 * 0x5B00) + M2C_FIELD(arg0, s32 *, 0x39FA4), 0x5B00U);
}

