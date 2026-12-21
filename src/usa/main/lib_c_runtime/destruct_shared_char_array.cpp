#pragma exceptions on
#pragma optimize_for_size off

struct SharedCharArrayCount;
struct SharedCharArray {
    char *array;                   /* 0x00 */
    SharedCharArrayCount *count;   /* 0x04 */
};
extern "C" void ReleaseSharedUse(SharedCharArrayCount *count);

/* Gives up a shared_ptr's share; the last one frees the array. */
extern "C" SharedCharArray *DestructSharedCharArray(SharedCharArray *self) throw() {
    if (self->count) {
        ReleaseSharedUse(self->count);
    }
    return self;
}
