/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRecordPreviewTiles main_02042790_usa_m2c_sweep_sp2p4_byte
#define CopyClampedBufferRange target_01ff8488
#define QueueCanvasToVram target_01ff87cc
#define IsCreationHeaderValid target_0202da58
#define GetGamePreview target_0203152c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyClampedBufferRange();
 QueueCanvasToVram();
s32 IsCreationHeaderValid();
s32 GetGamePreview();

void CopyRecordPreviewTiles(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        return;
    }
    if (IsCreationHeaderValid(arg1) == 0) {
        return;
    }
    CopyClampedBufferRange(((void *)arg0) + 0x110, 0, GetGamePreview(arg1), 0, 0xC00);
    QueueCanvasToVram(((void *)arg0) + 0x110, M2C_FIELD(arg0, s32 *, 0xD8), 0x5400);
}

