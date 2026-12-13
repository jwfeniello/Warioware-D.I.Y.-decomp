/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferSecondaryStatusIdleOrDone ov005_021ff850_usa_field_widths
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

s32 IsTransferSecondaryStatusIdleOrDone(void *arg0) {
    s32 temp_r0;

    temp_r0 = VOL_FIELD(VOL_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C);
    switch(temp_r0){case 0:case 4:return 1; default:return 0;}
}
