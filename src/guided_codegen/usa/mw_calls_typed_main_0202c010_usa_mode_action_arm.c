/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelPendingSaveOperation main_0202c010_usa_mode_action
#define WaitForDeviceWorkerThunk target_0200754c
#define FS_CancelFile target_02098ebc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 WaitForDeviceWorkerThunk();
 FS_CancelFile();
extern M2C_UNK target_0219f920;

void CancelPendingSaveOperation(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x28B18);
switch(temp_r1){case 1:FS_CancelFile(arg0 + 0x28B58);return;case 2:WaitForDeviceWorkerThunk(&target_0219f920);return;case 3:break;}}
