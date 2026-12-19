/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define atermset_Calloc ov030_02229214_usa_m2c
#define ATERMi_ApConfigGetResult ov030_02229464_usa_m2c
#define memset target_020a8cb0
#define gAtermResult target_0225429c
#define memcpy target_020a8c44
#define gAterm target_02254130
/* NAMES END */
#include "wwdiy/dwc_core.h"

void memcpy();
void memset();         /* memset */
extern AtermState gAterm;
extern u8 gAtermResult[0xe8];

/* Allocates memory with the caller's function and clears it. */
s32 atermset_Calloc(s32 count, s32 size) {
    s32 memory;
    s32 total;

    total = count * size;
    memory = gAterm.alloc(total);
    if (memory != 0) {
        memset(memory, 0, total);
    }
    return memory;
}

/* Copies the settings that the AtermStation gave. */
s32 ATERMi_ApConfigGetResult(void *out) {
    memcpy(out, gAtermResult, sizeof(gAtermResult));
    return 1;
}
