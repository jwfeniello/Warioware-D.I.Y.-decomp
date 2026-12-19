/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define str_FREE_intwork target_0224f958
#define DWC_Http_Destroy target_02211974
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK str_FREE_intwork;
extern s32 DWC_Http_Destroy();
extern void *target_022527f8;

void ov030_02213a8c_usa_m2c_verified_sweep_sp2p4_natural(void) {
    if (target_022527f8 == NULL) {
        return;
    }
    DWC_Http_Destroy(target_022527f8 + 8);
    M2C_FIELD(target_022527f8, M2C_UNK (**)(M2C_UNK *, void *, M2C_UNK), 4)(&str_FREE_intwork, target_022527f8, 0);
    target_022527f8 = NULL;
}

