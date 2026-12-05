typedef unsigned int u32;
typedef unsigned long long u64;
extern "C" void target_02245140(void *a, u64 v);

extern "C" int main_020265e0_usa_Function(void *a, u64 v) {
    target_02245140(a, v);
    if (v == 0) {
        return 0;
    }
    return 1;
}

