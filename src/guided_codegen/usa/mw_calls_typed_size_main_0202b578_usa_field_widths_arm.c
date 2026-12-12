/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCardFileWithRetry main_0202b578_usa_field_widths
#define RetryCardOperation target_020076b4
#define FileReadAsync target_02098f04
#define FileRead target_02098f14
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define FS_SeekFile target_02098f24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_0219f920;
s32 RetryCardOperation(M2C_UNK *);
s32 FS_OpenFile(M2C_UNK *, s32);
s32 FileResetSeekState(M2C_UNK *);
s32 FS_SeekFile(void *, s32, s32);
void FileReadAsync(M2C_UNK *, s32 *, s32);
void FileRead(M2C_UNK *, s32, s32);

void ReadCardFileWithRetry(void *arg0, s32 *arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    if (FS_OpenFile(arg0 + 0x28B58, (s32) arg3) == 0) {
        return;
    }
    if (arg4 == 0) {
        RetryCardOperation(&target_0219f920);
        FS_SeekFile(arg0 + 0x28B58, 0x100, 0);
    }
    if (arg6 != 0) {
        RetryCardOperation(&target_0219f920);
        if (arg4 != 0) {
            FileReadAsync(arg0 + 0x28B58, arg1, (s32) arg5);
        } else {
            FileReadAsync(arg0 + 0x28B58, (u8 *)arg1 + 0x100, (s32) arg5 - 0x100);
        }
        M2C_FIELD(arg0, s32 *, 0x28B18) = 1;
        return;
    }
    RetryCardOperation(&target_0219f920);
    if ((u8) arg4 != 0) {
        FileRead(arg0 + 0x28B58, (s32) arg1, (s32) arg5);
    } else {
        FileRead(arg0 + 0x28B58, (s32) ((u8 *)arg1 + 0x100), (s32) arg5 - 0x100);
    }
    FileResetSeekState(arg0 + 0x28B58);
}
