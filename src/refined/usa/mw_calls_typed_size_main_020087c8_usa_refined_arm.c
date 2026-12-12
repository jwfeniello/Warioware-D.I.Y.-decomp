/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UploadSpriteTilesToVram main_020087c8_usa_refined
#define QueueDmaCopy target_02002918
#define gDmaQueue target_020c88a4
#define GetGraphicsTileBase target_02008ac0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK QueueDmaCopy();
extern M2C_UNK gDmaQueue;
s32 GetGraphicsTileBase();

void UploadSpriteTilesToVram(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4) {
    u32 var_r4 = arg4;

    if (arg3 != 0) {
        if (arg0 & 0x10) {
            if (arg0 & 4) {
                QueueDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x28), arg3, 0x20, var_r4);
                var_r4 = NULL;
            }
            if (arg0 & 8) {
                QueueDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x24), arg3, 0x20, var_r4);
                var_r4 = NULL;
            }
        }
        if (arg0 & 0x20) {
            if (arg0 & 4) {
                QueueDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x18), arg3, 0x20, var_r4);
                var_r4 = NULL;
            }
            if (arg0 & 8) {
                QueueDmaCopy(&gDmaQueue, arg1, arg2 + GetGraphicsTileBase(arg0 & ~0x14), arg3, 0x20, var_r4);
            }
        }
    }
}

