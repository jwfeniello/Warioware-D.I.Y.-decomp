/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Construct main_020b1764_usa_Construct
#define Construct_data_020c84ec target_020c84ec
#define Construct_data_020c8504 target_020c8504
#define OperatorNew target_02002840
#define FreeOwnedPointer target_020b1874
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern u8 Construct_data_020c84ec[];
extern u8 Construct_data_020c8504[];
void *OperatorNew(u32);
void FreeOwnedPointer(void *);
}

struct VaState {
    u32 value;
    char *args;
};

// Variadic constructor: stores value, allocates a small ref-counted holder
// for it and hands a (value, va_list) record to a helper.
extern "C" u32 *Construct(u32 *self, u32 value, u32 rest, ...) {
    self[0] = value;
    VaState st;
    st.value = value;
    st.args = (char *)&rest;
    u32 *p = (u32 *)OperatorNew(0x10);
    if (p != 0) {
        p[0] = (u32)Construct_data_020c84ec;
        p[1] = 1;
        p[2] = 1;
        p[0] = (u32)Construct_data_020c8504;
        p[3] = value;
    }
    self[1] = (u32)p;
    st.value = 0;
    FreeOwnedPointer(&st);
    return self;
}
