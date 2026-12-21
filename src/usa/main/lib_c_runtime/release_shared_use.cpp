/* tr1::detail::shared_ptr_deleter_common: how often something is shared. */
struct SharedCount {
    virtual void destruct();       /* slot 0 */
    virtual void destroy();        /* slot 1: destruct and free */
    virtual void *getDeleter(const void *type);
    virtual void dispose();        /* slot 3: frees what is shared */
    int uses;                      /* 0x04 */
    int weakUses;                  /* 0x08 */
};
extern "C" void ReleaseSharedWeak(SharedCount *count);

/* One user less; the last one frees what is shared. */
extern "C" void ReleaseSharedUse(SharedCount *count) {
    if (--count->uses == 0) {
        count->dispose();
        ReleaseSharedWeak(count);
    }
}
