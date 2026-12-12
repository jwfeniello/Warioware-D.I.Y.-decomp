/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithStoredByte_021e7b54 ov004_021e7b54_usa_context
#define CallWithStoredByte_021e7a94 ov004_021e7a94_usa_context
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ActivateButtonAndPlaySound();

void CallWithStoredByte_021e7b54(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound((s32) arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B72), 0, 0);
}

void CallWithStoredByte_021e7a94(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound((s32) arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B72), 0, 0);
}

