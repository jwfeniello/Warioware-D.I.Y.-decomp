typedef unsigned char u8;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))

extern "C" int target_020011ec(u8 *);

extern "C" void main_0203caa0_usa_Function(u8 *obj, u8 *src) {
    for (int i = 0; i < I32(obj, 0xb4d8); i++) {
        int n = target_020011ec(src);
        if (n == 0)
            return;
        for (int j = 0; j < n; j++) {
            u8 c = *src++;
            U8(obj, 0xb4e0 + i * 3 + j) = c;
            U8(obj, 0xb54c + i * 3 + j) = c;
        }
    }
}
