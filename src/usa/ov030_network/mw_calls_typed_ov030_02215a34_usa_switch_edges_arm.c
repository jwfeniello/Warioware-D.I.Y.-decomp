/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GetLastErrorEx ov030_02215a34_usa_switch_edges
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK target_02252840;

s32 DWC_GetLastErrorEx(u32 *arg0, u32 *arg1) {
    if (arg0 != NULL) {
        *arg0 = M2C_FIELD(&target_02252840, u32 *, 4);
    }
    if (arg1 != NULL) {
        switch (M2C_FIELD(&target_02252840, u32 *, 0)) {
case 2: case 3: case 4: case 5: case 8: 
            *arg1 = 6;
            break;
        case 6: 
            *arg1 = 3;
            break;
        case 7: 
            *arg1 = 4;
            break;
        case 10: case 11: case 12: case 13: 
            *arg1 = 1;
            break;
        case 1: case 9: 
            *arg1 = 7;
            break;
        case 14: 
            *arg1 = 5;
            break;
        case 15: case 17: case 19: 
            *arg1 = 6;
            break;
        case 16: case 18: case 20: case 21: 
            *arg1 = 2;
            break;
        default: case 0: 
            *arg1 = 0;
            break;
        }
    }
    return (s32) M2C_FIELD(&target_02252840, u32 *, 0);
}
