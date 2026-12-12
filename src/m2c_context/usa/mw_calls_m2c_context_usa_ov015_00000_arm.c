/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSaveDataBufferSlot0_021e0dac ov015_021e0dac_usa_context
#define ReloadSaveDataAndResetScene ov015_021e0a34_usa_context
#define CopyFromSaveDataBuffer target_0202b2ec
#define HideTransferPromptControls target_020387d4
#define InitPromptAnimAndPosition target_021e0a70
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 CopyFromSaveDataBuffer();
 HideTransferPromptControls();
 InitPromptAnimAndPosition();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2d24;
extern s32 target_021b5d24;

void RestoreSaveDataBufferSlot0_021e0dac(s32 arg0) {
    HideTransferPromptControls((void *) arg0);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    CopyFromSaveDataBuffer(&target_021a2d24, &target_021b5d24, 0);
}

void ReloadSaveDataAndResetScene(void *arg0) {
    HideTransferPromptControls(arg0);
    InitPromptAnimAndPosition(arg0);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    CopyFromSaveDataBuffer(&target_021a2d24, &target_021b5d24, 0);
}

