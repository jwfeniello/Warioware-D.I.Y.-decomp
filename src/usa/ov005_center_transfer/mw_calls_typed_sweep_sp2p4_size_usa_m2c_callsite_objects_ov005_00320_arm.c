/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTransferBufferEntry ov005_021ee9ec_usa_m2c_callsite_objects_sweep_sp2p4_both_s
#define gNoCallback target_020bfc00
#define ValidateTransferArchive target_022013c0
#define GetTransferBuffer_02202904 target_02202904_a4
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern s32 target_021a2b80;
extern s32 target_021a2bb8;
extern s32 target_021a2bd0;
extern s8 *target_021a2b90;
s32 ValidateTransferArchive();
void *  GetTransferBuffer_02202904(void *, void **, s32 *, s32);
void MemCopyAsm();

void CopyTransferBufferEntry(void *arg0) {
    s32 temp_r3;
    void *temp_r5;

    temp_r3 = target_021a2bb8 + (target_021a2b80 << 9);
    temp_r5 = temp_r3 + (target_021a2bd0 << 8);
    MemCopyAsm(temp_r5, (u32) GetTransferBuffer_02202904(arg0, (void **) target_021a2b80, NULL, temp_r3), 0x100U);
    if (M2C_FIELD(arg0, s32 *, 0x4B1B8) == 0) {
        *target_021a2b90 = 1;
    } else if (ValidateTransferArchive(arg0, target_021a2b80) == 0) {
        *target_021a2b90 = 1;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

