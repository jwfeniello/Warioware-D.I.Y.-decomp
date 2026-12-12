/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallAndReturnNonZero main_020265e0_usa_Function
/* NAMES END */
typedef unsigned int u32;
typedef unsigned long long u64;
extern "C" void target_02245140(void *a, u64 v);

extern "C" int CallAndReturnNonZero(void *a, u64 v) {
    target_02245140(a, v);
    if (v == 0) {
        return 0;
    }
    return 1;
}

