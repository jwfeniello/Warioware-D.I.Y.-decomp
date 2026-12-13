/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFlag4AndUpdate main_02044c94_usa_context
#define UpdateMessageScrollPosition target_02044bfc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 UpdateMessageScrollPosition();

void ClearFlag4AndUpdate(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x1400) = (u8) (M2C_FIELD(arg0, u8 *, 0x1400) & ~4);
    UpdateMessageScrollPosition(arg0);
}

