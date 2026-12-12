/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateIfStateActive ov000_021e1024_usa_context
#define LoadMenuTilePanels target_021e1a88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadMenuTilePanels();

void UpdateIfStateActive(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x97FC);
    if ((temp_r1 != 0) && (temp_r1 != 0xF)) {
        LoadMenuTilePanels(arg0);
    }
}

