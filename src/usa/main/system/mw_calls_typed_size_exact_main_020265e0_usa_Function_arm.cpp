/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallAndReturnNonZero main_020265e0_usa_Function
#define DWC_FriendKeyToString target_02245140
/* NAMES END */
typedef unsigned long long u64;
extern "C" void DWC_FriendKeyToString(void *a, u64 v);

/* Passes a 64-bit value (probably a friend key, by its width) to ov030
 * 0x02245140 and returns whether it is non-zero. */
extern "C" int CallAndReturnNonZero(void *object, u64 value) {
    DWC_FriendKeyToString(object, value);
    if (value == 0) {
        return 0;
    }
    return 1;
}
