/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MIC_StartAutoSampling main_0209b210_usa_family
#define WaitWhileBusy_0209b550 target_0209b550_a1002
#define MicGetResultCallback target_0209b540_a1001
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 WaitWhileBusy_0209b550();
extern M2C_UNK target_021d66ac_a1003;
extern s32 target_0209b0e4_a1000();
void MicGetResultCallback();

s32 MIC_StartAutoSampling(s32 arg0) {
    s32 temp_r0;

    temp_r0 = target_0209b0e4_a1000(arg0, MicGetResultCallback, 0);
    M2C_FIELD(&target_021d66ac_a1003, s32 *, 0x10) = temp_r0;
    if (temp_r0 == 0) {
        WaitWhileBusy_0209b550();
    }
    return M2C_FIELD(&target_021d66ac_a1003, s32 *, 0x10);
}
