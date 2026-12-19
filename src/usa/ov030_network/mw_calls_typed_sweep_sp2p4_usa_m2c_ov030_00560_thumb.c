/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define atermset_GetFirstElement ov030_02226c20_usa_m2c_sweep_sp2p4_byte
#define atermset_GetElementData target_02226bd1
/* NAMES END */
#include "wwdiy/dwc_core.h"

void atermset_GetElementData();

/* The first element of a command: they begin at 8, and the big-endian
 * length at 0 says where they end. */
void atermset_GetFirstElement(u16 *command, void *type, void *data) {
    u32 position;
    u16 length;
    u32 elements;

    elements = (u32) command + 8;
    position = elements;
    length = *command;
    atermset_GetElementData(&position, elements + (u16) ((u8) ((s32) length >> 8) | (0xFF00 & (length << 8))), type, data);
}
