/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_FndAllocFromExpHeapEx main_02087ec8_usa_context
#define expheap_AllocFromHead target_02087c30
#define expheap_AllocFromTail target_02087ce4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 expheap_AllocFromHead();
 expheap_AllocFromTail();

void NNS_FndAllocFromExpHeapEx(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r1;
    s32 var_r1;

    var_r1 = arg1;
    if (var_r1 == 0) {
        var_r1 = 1;
    }
    temp_r1 = (var_r1 + 3) & ~3;
    if (arg2 >= 0) {
        expheap_AllocFromHead(arg0, temp_r1, arg2);
        return;
    }
    expheap_AllocFromTail(arg0, temp_r1, 0 - arg2);
}

