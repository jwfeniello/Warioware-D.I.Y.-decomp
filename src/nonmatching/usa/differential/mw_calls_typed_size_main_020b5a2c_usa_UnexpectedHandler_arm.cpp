typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void target_020b6484(void);
void target_020b646c(void);
}

// Exception-specification violation handler: calls unexpected(), then
// terminate(). The retail catch block that rethrows allowed types or
// bad_exception is only reachable through exception unwinding.
extern "C" void main_020b5a2c_usa_UnexpectedHandler(u8 *info) {
    volatile u32 spec = *(volatile u32 *)(info + 0x14);
    (void)spec;
    target_020b6484();
    target_020b646c();
}
