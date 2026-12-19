/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define fclose target_020a84b0
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 fclose();

void main_0205ac24_usa_m2c(void *arg0) {
    s32 temp_r0;

    temp_r0 = *M2C_FIELD(arg0, s32 **, 0);
    switch (temp_r0) {
    case 0:
        return;
    case 1:
        if (M2C_FIELD(arg0, s32 *, 8) != 0) {
            fclose();
        }
        M2C_FIELD(arg0, s32 *, 8) = 0;
        return;
    }
}

