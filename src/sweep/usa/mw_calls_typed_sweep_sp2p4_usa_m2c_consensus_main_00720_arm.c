/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocChannelBuffer main_0201abd4_usa_m2c_consensus_sweep_sp2p4_natural
#define gMpMgr target_021a2b34
#define AllocChannelBufferAligned target_0201e23c
#define MpAssertFailed target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 *gMpMgr;
s32 AllocChannelBufferAligned(void *, s32);
void MpAssertFailed(s32);

void AllocChannelBuffer(void *arg0, void *arg1) {
    s32 temp_r1;

    if (M2C_FIELD(arg1, s32 *, 4) != 0) {
        MpAssertFailed(0x907);
    }
    temp_r1 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_r1 == 0) {
        return;
    }
    M2C_FIELD(arg1, s32 *, 4) = AllocChannelBufferAligned(gMpMgr, temp_r1);
}

