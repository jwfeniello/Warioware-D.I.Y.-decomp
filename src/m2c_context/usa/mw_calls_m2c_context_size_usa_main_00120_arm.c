/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCardReadIfClosed main_020033c8_usa_context
#define gCardNand target_020c94a8
#define CloseCardRead target_02003314
#define StartCardRead target_02003378
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CloseCardRead();
extern M2C_UNK gCardNand;
extern s32 StartCardRead();

s32 OpenCardReadIfClosed(s32 arg0) {
    s32 var_r0;

    if (M2C_FIELD(&gCardNand, s32 *, 0x3C) == 0) {
        if (StartCardRead((u32) arg0) == 0) {
            M2C_FIELD(&gCardNand, s32 *, 0x28) = 0x83;
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
        return var_r0;
    }
    CloseCardRead();
    M2C_FIELD(&gCardNand, s32 *, 0x28) = 0x82;
    return 0;
}

