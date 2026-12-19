/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2SendAppReliable main_0206e100_usa_m2c_sweep_sp2p4_byte
#define gti2SendClientChallenge main_0206e174_usa_m2c_sweep_sp2p4_byte
#define gti2BufferWriteData target_0206b974
#define gti2BeginReliableMessage target_0206dfc4
#define gti2EndReliableMessage target_0206e0b8
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gti2BufferWriteData();
extern s32 gti2BeginReliableMessage();
extern s32 gti2EndReliableMessage();

s32 gti2SendAppReliable(void *arg0, s32 arg1, s32 arg2) {
    s32 sp0;

    if (gti2BeginReliableMessage(arg0, 0U, arg2 + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    gti2BufferWriteData(((void *)arg0) + 0x50, arg1, arg2);
    if (gti2EndReliableMessage(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 gti2SendClientChallenge(void *arg0, s32 arg1) {
    s32 sp0;

    if (gti2BeginReliableMessage(arg0, 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 0x27, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    gti2BufferWriteData(((void *)arg0) + 0x50, arg1, 0x20);
    if (gti2EndReliableMessage(arg0) != 0) {
        return 1;
    }
    return 0;
}

