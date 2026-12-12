/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyBufferRange itcm_01ff87e8_usa_context
#define QueueCanvasToVramDmaCopy target_01ff87fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 QueueCanvasToVramDmaCopy();

void CopyBufferRange(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    QueueCanvasToVramDmaCopy(arg0, arg1, arg2, arg3, M2C_FIELD(arg0, s32 *, 8));
}

