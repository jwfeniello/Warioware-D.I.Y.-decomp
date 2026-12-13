/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTutorialFile main_02034c58_usa_m2c_consensus_sweep_sp2p4_byte
#define PushScriptCallFrame main_02034fbc_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTutorialCommand target_02034ca8
#define LoadTutorialFile target_02034a4c
#define gKeyInput target_020c975c
#define LoadScriptMessageBank target_02034acc
#define PopScriptCallStack target_0203502c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gKeyInput;
s32 * CopyTutorialCommand(s32 *, s32 *);
void LoadTutorialFile(void *);
void LoadScriptMessageBank(void *);
void PopScriptCallStack(void *);

void StartTutorialFile(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xD0) = arg1;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    LoadTutorialFile(arg0);
    CopyTutorialCommand(((void *)arg0) + 8, (s32 *) ((M2C_FIELD(arg0, s32 *, 0xD4) * 0x44) + M2C_FIELD(arg0, s32 *, 4)));
    LoadScriptMessageBank(arg0);
    M2C_FIELD(&gKeyInput, s8 *, 0x78) = 0;
}

void PushScriptCallFrame(void *arg0, s32 arg1) {
    s32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0xCC);
    if (temp_r2 < 8) {
        M2C_FIELD((arg0 + (temp_r2 * 8)), s32 *, 0x8C) = (s32) M2C_FIELD(arg0, s32 *, 0xD0);
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0xCC) * 8)), s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
        M2C_FIELD(arg0, s32 *, 0xCC) = (s32) (M2C_FIELD(arg0, s32 *, 0xCC) + 1);
        M2C_FIELD(arg0, s32 *, 0xD0) = arg1;
        M2C_FIELD(arg0, s32 *, 0xD4) = 0;
        LoadTutorialFile(arg0);
        CopyTutorialCommand(((void *)arg0) + 8, (s32 *) ((M2C_FIELD(arg0, s32 *, 0xD4) * 0x44) + M2C_FIELD(arg0, s32 *, 4)));
        return;
    }
    PopScriptCallStack(arg0);
}

