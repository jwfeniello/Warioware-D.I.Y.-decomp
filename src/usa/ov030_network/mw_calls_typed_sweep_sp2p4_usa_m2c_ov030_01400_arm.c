/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_WH_StateInStartParentMP ov030_0224008c_usa_m2c_sweep_sp2p4_natural
#define OS_GetTick target_02094654
#define DWCi_MOV_WH_ChangeSysState target_0223fcd0
#define DWCi_MOV_WH_SetError target_0223fd4c
#define DWCi_BACKUPlRead target_02214570
#define Parent_InitDataShare target_022419e4
#define WM_StartMP target_0209f8ac
#define TailCall_0209fee0 target_020a0828
#define DWCi_SETTINGlGetMemMap target_0223cddc
#define DWCi_MOV_WH_StateOutStartParentMP target_02240124
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OS_GetTick();
 DWCi_BACKUPlRead();
 target_0223effc();
 DWCi_MOV_WH_ChangeSysState();
 DWCi_MOV_WH_SetError();
 Parent_InitDataShare();
extern M2C_UNK (*target_022557c4)(M2C_UNK, M2C_UNK *, u16, u16);
extern void *target_022557cc;
s32 WM_StartMP();
s32 TailCall_0209fee0();
s32 DWCi_SETTINGlGetMemMap();
void DWCi_MOV_WH_StateOutStartParentMP();

s32 DWCi_MOV_WH_StateInStartParentMP(void) {
    if ((u32) (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) - 4) <= 2U) {
        return 1;
    }
    DWCi_MOV_WH_ChangeSysState(4);
    if (WM_StartMP(DWCi_MOV_WH_StateOutStartParentMP, M2C_FIELD(&target_022557c4, void **, 4) + 0x1060, (u16) M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x12A4), M2C_FIELD(&target_022557c4, void **, 4) + 0xF80, (s32) (u16) M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x12A0), 1) == 2) {
        return 1;
    }
    DWCi_MOV_WH_SetError();
    return 0;
}

s32 ov030_0224038c_usa_m2c_sweep_sp2p4_natural(void) {
    if (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) != 6) {
        return 0;
    }
    DWCi_MOV_WH_ChangeSysState(3);
    if (TailCall_0209fee0(M2C_FIELD(&target_022557c4, void **, 4) + 0x1E00) == 2) {
        return 1;
    }
    DWCi_MOV_WH_SetError();
    return 0;
}

void ov030_02240e34_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    target_022557cc = arg0;
    target_0223effc(((void *)arg0) + 0xB00);
    M2C_FIELD(target_022557cc, s16 *, 0x648) = 0;
    M2C_FIELD(target_022557cc, s16 *, 0x64A) = 0;
    M2C_FIELD(target_022557cc, s8 *, 0xA90) = 1;
    M2C_FIELD(target_022557cc, s8 *, 0xA91) = 1;
    M2C_FIELD(target_022557cc, s32 *, 0xA9C) = 0;
    Parent_InitDataShare();
    M2C_FIELD(target_022557cc, s32 *, 0xAB4) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(target_022557cc, s32 *, 0xAB8) = (s32) M2C_FIELD(arg1, s32 *, 4);
    M2C_FIELD(target_022557cc, s32 *, 0xABC) = (s32) M2C_FIELD(arg1, s32 *, 8);
    M2C_FIELD(target_022557cc, s32 *, 0xAC0) = (s32) M2C_FIELD(arg1, s32 *, 0xC);
    M2C_FIELD(target_022557cc, s32 *, 0xAC4) = (s32) M2C_FIELD(arg1, s32 *, 0x10);
    M2C_FIELD(target_022557cc, s32 *, 0xAC8) = (s32) M2C_FIELD(arg1, s32 *, 0x14);
    M2C_FIELD(target_022557cc, u8 *, 0xA92) = (u8) M2C_FIELD(arg1, u8 *, 0x18);
    M2C_FIELD(target_022557cc, s8 *, 0xACC) = 2;
    OS_GetTick();
    DWCi_BACKUPlRead(target_022557cc + 0x64C);
    OS_GetTick();
    M2C_FIELD(target_022557cc, s32 *, 0xAA4) = DWCi_SETTINGlGetMemMap();
}

