/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define _DWCi_MOVStartWaitChild ov030_0224157c_usa_m2c
#define DWCi_MOVStartAdmitChild ov030_02241080_usa_m2c
#define archive_cbReadRom ov030_02241f6c_usa_m2c
#define FS_NotifyArchiveAsyncEnd target_020989ec
#define ConfigureSoundChannelLocked target_020a0b2c
#define StartOwnerBroadcast target_0223f03c
#define DWCi_MOV_WH_Initialize target_02240930
#define _DWCi_MOVPrepare target_02241000
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 FS_NotifyArchiveAsyncEnd();
 ConfigureSoundChannelLocked();
 StartOwnerBroadcast();
 DWCi_MOV_WH_Initialize();
 _DWCi_MOVPrepare();
extern void *target_022557cc;

void _DWCi_MOVStartWaitChild(void) {
    StartOwnerBroadcast(M2C_FIELD(target_022557cc, s32 *, 0xAC8), M2C_FIELD(target_022557cc, u16 *, 0x648));
}

s32 DWCi_MOVStartAdmitChild(void) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(target_022557cc, u8 *, 0xA90);
    if ((temp_r0 != 1) && (temp_r0 != 0x1A) && (temp_r0 != 0x1D)) {
        return 0;
    }
    _DWCi_MOVPrepare();
    DWCi_MOV_WH_Initialize();
    M2C_FIELD(target_022557cc, u8 *, 0xA90) = 2U;
    return 1;
}

void archive_cbReadRom(M2C_UNK arg0) {
    FS_NotifyArchiveAsyncEnd(arg0, 0);
}

void ov030_022414c4_usa_m2c(void) {
    ConfigureSoundChannelLocked(1);
}

