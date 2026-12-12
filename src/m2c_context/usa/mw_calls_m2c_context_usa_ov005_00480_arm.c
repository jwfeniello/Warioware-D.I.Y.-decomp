/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTransferWidgetPriorities ov005_021f3c80_usa_context
#define SetTransferWidgetPriorities target_021f3acc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetTransferWidgetPriorities();
 target_021f478c();
extern M2C_UNK target_020c94f4;

void InitTransferWidgetPriorities(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 3;
    SetTransferWidgetPriorities(arg0, 0);
    M2C_FIELD(arg0, s8 *, 0x25DC) = 1;
    target_021f478c(arg0, 1, 1);
}

