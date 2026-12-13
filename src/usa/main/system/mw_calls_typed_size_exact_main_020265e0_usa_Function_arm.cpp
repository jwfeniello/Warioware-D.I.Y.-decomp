/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallAndReturnNonZero main_020265e0_usa_Function
/* NAMES END */
typedef unsigned long long u64;
extern "C" void target_02245140(void *a, u64 v);

/* Passes a 64-bit value (probably a friend key, by its width) to ov030
 * 0x02245140 and returns whether it is non-zero. */
extern "C" int CallAndReturnNonZero(void *object, u64 value) {
    target_02245140(object, value);
    if (value == 0) {
        return 0;
    }
    return 1;
}
