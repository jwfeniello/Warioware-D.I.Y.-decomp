typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern u8 target_020c84ec[];
extern u8 target_020c8504[];
void *target_02002840(u32);
void target_020b1874(void *);
}

struct VaState {
    u32 value;
    char *args;
};

// Variadic constructor: stores value, allocates a small ref-counted holder
// for it and hands a (value, va_list) record to a helper.
extern "C" u32 *main_020b1764_usa_Construct(u32 *self, u32 value, ...) {
    self[0] = value;
    VaState st;
    st.value = value;
    st.args = (char *)((u32)&value & ~3u) + 4;
    u32 *p = (u32 *)target_02002840(0x10);
    if (p != 0) {
        p[0] = (u32)target_020c84ec;
        p[1] = 1;
        p[2] = 1;
        p[0] = (u32)target_020c8504;
        p[3] = value;
    }
    self[1] = (u32)p;
    st.value = 0;
    target_020b1874(&st);
    return self;
}
