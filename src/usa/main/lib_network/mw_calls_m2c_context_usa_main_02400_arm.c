/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiDoSocketInit main_0205be6c_usa_context
#define ghiParseURL target_0205bcec
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0205065c();
 target_020574bc();
 target_02057f68();
extern s32 ghiParseURL();

void ghiDoSocketInit(void *arg0) {
    s32 temp_r1;

    target_020574bc(arg0, 0, 0);
    target_0205065c();
    if (ghiParseURL(arg0) == 0) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 3;
        return;
    }
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x28);
    if ((temp_r1 == 1) && (M2C_FIELD(arg0, s32 *, 0x194) == 0)) {
        target_02057f68(M2C_FIELD(arg0, s32 *, 4), 1);
    } else if ((temp_r1 != 1) && (M2C_FIELD(arg0, s32 *, 0x194) != 0)) {
        target_02057f68(M2C_FIELD(arg0, s32 *, 4), 0);
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 1;
    target_020574bc(arg0, 0, 0);
}

