/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocFromHeapAndClear main_020027f8_usa_m2c
#define OperatorNew main_02002840_usa_m2c
#define OperatorDeleteArray main_02002884_usa_m2c
#define OperatorNewArray main_0200285c_usa_m2c
#define AllocWithFlags main_02002730_usa_m2c
#define OperatorDelete_02002878 main_02002878_usa_m2c
#define CallWithInterruptsDisabled_020026b8 target_020026b8
#define FreeHeapLocked target_0200274c
#define MI_CpuFill8 target_0209561c
#define NNS_FndAllocFromExpHeapEx target_02087ec8
/* NAMES END */
int CallWithInterruptsDisabled_020026b8();
void FreeHeapLocked();
void MI_CpuFill8();
int NNS_FndAllocFromExpHeapEx();

/* Blocks of more than this many bytes are taken from the top of the heap, so
 * that large and small ones do not mix. */
#define LARGE_BLOCK 0x200
#define HEAP_ALIGN 0x20                /* negative: from the top of the heap */

/* Allocates from the main heap (`heap` holds its handle), from its top when
 * `fromTop`, and zeroes the block when `clear`. Returns 0 when it is full. */
int AllocFromHeapAndClear(int *heap, unsigned int size, int fromTop, int clear) {
    int align;
    int block;

    if (fromTop != 0) {
        align = -HEAP_ALIGN;
    } else {
        align = HEAP_ALIGN;
    }
    block = NNS_FndAllocFromExpHeapEx(*heap, size, align);
    if ((block != 0) && (clear != 0)) {
        MI_CpuFill8(block, 0, size);
    }
    return block;
}

/* operator new. The call leaves the block in the result register; declared
 * without a result as in the draft that matched. */
void OperatorNew(unsigned int size) {
    int fromTop;

    if (size > LARGE_BLOCK) {
        fromTop = 1;
    } else {
        fromTop = 0;
    }
    CallWithInterruptsDisabled_020026b8(size, fromTop, 0);
}

/* operator delete[]; the block passes through in its register. */
void OperatorDeleteArray(void) {
    FreeHeapLocked();
}

/* operator new[]. */
void OperatorNewArray(unsigned int size) {
    int fromTop;

    if (size > LARGE_BLOCK) {
        fromTop = 1;
    } else {
        fromTop = 0;
    }
    CallWithInterruptsDisabled_020026b8(size, fromTop, 0);
}

/* Allocates from the main heap and zeroes the block when `clear` is set. */
void AllocWithFlags(unsigned int size, int clear) {
    int fromTop;

    if (size > LARGE_BLOCK) {
        fromTop = 1;
    } else {
        fromTop = 0;
    }
    CallWithInterruptsDisabled_020026b8(size, fromTop, clear);
}

/* operator delete. */
void OperatorDelete_02002878(void) {
    FreeHeapLocked();
}
