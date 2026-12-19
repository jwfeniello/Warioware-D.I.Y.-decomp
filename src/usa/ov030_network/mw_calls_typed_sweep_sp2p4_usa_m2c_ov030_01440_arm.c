/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define _DWCi_MOVPrepare ov030_02241000_usa_m2c_sweep_sp2p4_natural
#define dwc_moveid_JudgeConnectableChild ov030_022419a8_usa_m2c_sweep_sp2p4_natural
#define MemCopyAsm target_020956d8
#define DWCi_MOV_MBP_GetChildInfo target_0223fbb8
#define DWCi_MOV_MBP_GetPlayerNo target_0223fbec
#define WM_GetNextTgid target_0209ede8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyAsm();
 target_02240528();
extern void *target_022557cc;
s32 DWCi_MOV_MBP_GetChildInfo();
s32 DWCi_MOV_MBP_GetPlayerNo();
u16 WM_GetNextTgid();

void _DWCi_MOVPrepare(void) {
    target_02240528(M2C_FIELD(target_022557cc, s32 *, 0xAC8));
    M2C_FIELD(target_022557cc, s8 *, 0xA90) = 1;
    M2C_FIELD(target_022557cc, u16 *, 0x648) = WM_GetNextTgid();
    MemCopyAsm(M2C_FIELD(target_022557cc, s32 *, 0xAA4), target_022557cc + 0xA50, 0x40);
    M2C_FIELD(target_022557cc, s8 *, 0xA93) = 0;
    M2C_FIELD(target_022557cc, s32 *, 0x204) = 0;
    M2C_FIELD(target_022557cc, u16 *, 0x648) = (u16) (M2C_FIELD(target_022557cc, u16 *, 0x648) + 1);
}

s32 dwc_moveid_JudgeConnectableChild(s32 arg0) {
    s32 temp_r0;

    temp_r0 = DWCi_MOV_MBP_GetPlayerNo(arg0 + 0xA);
    if (temp_r0 == 0) {
        return 0;
    }
    M2C_FIELD((target_022557cc + ((temp_r0 - 1) * 4)), s32 *, 0xAA0) = DWCi_MOV_MBP_GetChildInfo();
    return 1;
}

