/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField00 target_0204f800
#define GetArrayElement target_0204f808
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_02053db0();
s32 GetField00();
void * GetArrayElement();

void main_02053e38_usa_refined(void) {
    M2C_UNK (*temp_r2)(M2C_UNK, s32);
    M2C_UNK (*temp_r2_2)(M2C_UNK, s32);
    void *temp_r0_3;
    s32 var_r5;
    s32 temp_r0_2;
    M2C_UNK *temp_r0;

    temp_r0 = target_02053db0();
    temp_r2 = M2C_FIELD(temp_r0, M2C_UNK (**)(M2C_UNK, s32), 0x24);
    if (temp_r2 != NULL) {
        temp_r2(3, M2C_FIELD(temp_r0, s32 *, 0x2C));
    }
    temp_r0_2 = GetField00(M2C_FIELD(temp_r0, s32 *, 8));
    var_r5 = 0;
    if (temp_r0_2 <= 0) {
        return;
    }
    do {
        temp_r0_3 = GetArrayElement(M2C_FIELD(temp_r0, s32 *, 8), var_r5);
        temp_r2_2 = M2C_FIELD(temp_r0_3, M2C_UNK (**)(M2C_UNK, s32), 0x34);
        if (temp_r2_2 != NULL) {
            temp_r2_2(3, M2C_FIELD(temp_r0_3, s32 *, 0x38));
        }
        var_r5 += 1;
    } while (var_r5 < temp_r0_2);
}

