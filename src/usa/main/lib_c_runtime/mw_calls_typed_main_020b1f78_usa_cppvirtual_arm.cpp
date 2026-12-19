/* tr1::detail::shared_ptr_deleter_common: how often something is shared. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSharedUse main_020b1f78_usa_cppvirtual
#define ReleaseSharedWeak target_020b1fa8
/* NAMES END */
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
