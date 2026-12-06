typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 target_0200355c(...);
extern "C" s32 target_02007600(...);
extern "C" s32 target_020076b4(...);
extern "C" void target_02007780(...);
extern "C" void target_02092b9c(...);
extern "C" void target_02093be4(...);
extern "C" void target_02093c68(...);
extern "C" void target_02095540(...);

struct Object_0219f120 {
    void method_0200355c(s32, s32, s32);
    void method_02093df0(s32);
    void method_02093e0c(s32);
};
extern "C" Object_0219f120 target_0219f120;

extern "C" int main_020071f8_usa_global_method_raw(u8 *arg0, u32 arg1, u8 *arg2, u32 arg3)
{
    u32 off;

    if (arg0[0x10d0] == 0)
        return 0;
    target_02093be4(arg0 + 0x10d4);
    off = (u32)((s32)arg1 << 21) >> 21;
    if (off != 0) {
        u32 base = (u32)((s32)(arg1 >> 11) << 11);
        target_0219f120.method_02093df0(0x800);
        if (target_02007600(arg0, &target_0219f120, base, 0x800) == 0) {
            target_02093c68(arg0 + 0x10d4);
            return 0;
        }
        u32 n = off;
        if (arg3 < off)
            n = arg3;
        target_02095540(arg2, (u8 *)&target_0219f120 + (0x800 - off), n);
        if (target_020076b4(arg0) != 0) {
            target_02007780(arg0);
            target_0219f120.method_0200355c(base, 0x800, -1);
            target_02092b9c((u16)*(u32 *)(arg0 + 0x10cc));
        } else {
            target_02093c68(arg0 + 0x10d4);
            return 0;
        }
        arg3 -= n;
        arg1 += n;
        arg2 += n;
    }
    if ((u32)((s32)arg3 << 21) >> 21 != 0) {
        for (; arg3 != 0; arg3 -= 0x800, arg1 += 0x800, arg2 += 0x800) {
            if (arg3 < 0x800) {
                target_0219f120.method_02093df0(0x800);
                if (target_02007600(arg0, &target_0219f120, arg1, 0x800) == 0) {
                    target_02093c68(arg0 + 0x10d4);
                    return 0;
                }
                target_02095540(arg2, &target_0219f120, arg3);
                target_0219f120.method_02093e0c(arg3);
                if (target_020076b4(arg0) != 0) {
                    target_02007780(arg0);
                    target_0219f120.method_0200355c(arg1, 0x800, -1);
                    target_02092b9c((u16)*(u32 *)(arg0 + 0x10cc));
                } else {
                    target_02093c68(arg0 + 0x10d4);
                    return 0;
                }
                break;
            }
            target_02095540(arg2, &target_0219f120, 0x800);
            target_0219f120.method_02093e0c(0x800);
            if (target_020076b4(arg0) != 0) {
                target_02007780(arg0);
                target_0219f120.method_0200355c(arg1, 0x800, -1);
                target_02092b9c((u16)*(u32 *)(arg0 + 0x10cc));
            } else {
                target_02093c68(arg0 + 0x10d4);
                return 0;
            }
        }
    } else if (arg3 != 0) {
        if (target_020076b4(arg0) != 0) {
            target_02007780(arg0);
            target_0200355c(arg2, arg1, arg3, -1);
            target_02092b9c((u16)*(u32 *)(arg0 + 0x10cc));
        } else {
            target_02093c68(arg0 + 0x10d4);
            return 0;
        }
    }
    target_02093c68(arg0 + 0x10d4);
    return 1;
}


