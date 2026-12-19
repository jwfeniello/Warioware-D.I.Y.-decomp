/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define DWC_AC_Destroy target_0220c66c
#define DWCi_SETTINGlGetMemMap target_0223cddc
#define DWCi_ANIMElEnd target_02229564
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_GXlInvisible target_02243524
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_0225577c;
s32 DWC_AC_Destroy(void);
s32 target_02214f1c(void);
void * DWCi_SETTINGlGetMemMap(void);
void MemCopyAsm(void *, u32, u32);
void DWCi_ANIMElEnd(void);
void DWCi_ChangeScene(M2C_UNK *);
void DWCi_SetParam_(s32, s32);
void target_02234d50(void);
void target_0223a7b4(void);
void DWCi_FNTlDeleteBgLcd(s32);
void DWCi_GXlInvisible(s32, s32);

void ov030_0223a648_usa_m2c_consensus_sweep_sp2p4_byte(void) {
    void *temp_r4;

    temp_r4 = DWCi_SETTINGlGetMemMap();
    if ((M2C_FIELD(&target_0225577c, s32 *, 4) != 0) && (DWC_AC_Destroy() == 0)) {
        return;
    }
    MemCopyAsm((void *) target_02214f1c(), (u32) (((void *)temp_r4) + 0xF0), 0xEU);
    MemCopyAsm((void *) target_02214f1c(), (u32) (((void *)temp_r4) + 0x1F0), 0xEU);
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_GXlInvisible(0, 0x15);
    if (M2C_FIELD(&target_0225577c, u8 *, 0) == 0) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene((s32 *) target_02234d50);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene((s32 *) target_0223a7b4);
}

