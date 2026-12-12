/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddPostBase64Item target_02211bc4
#define Strlen_020ab40c target_020ab40c
#define Wcslen target_020ad12c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s8 target_0224f3d8;
extern s8 target_0224f3e4;
extern s8 target_0224f3ec;
extern s8 target_0224f3f4;
extern s8 target_0224f3fc;
extern s8 target_0224f404;
extern s8 target_0224f40c;
extern s8 target_0224f414;
extern s8 target_0224f41c;
extern s8 target_0224f424;
extern s8 target_0224f42c;
extern s8 target_0224f434;
extern s8 target_0224f43c;
extern s8 target_0224f444;
extern s8 target_0224f44c;
extern s8 target_0224f454;
extern s8 target_0224f46c;
extern s8 target_0224f478;
s32 target_02092cfc();
s32 Wcslen();
s32 target_02211ae8();
s32 AddPostBase64Item();
u32 Strlen_020ab40c();

s32 ov030_02210e74_usa_m2c_sweep_sp2p4_frame_28(s8 *arg0, s8 *arg1, s32 arg2) {
    struct {
        s8 sp4;
        u8 pad_5[35];
    } frame;


    target_02092cfc(&frame.sp4, 0x21, &target_0224f3d8, 3U, (s8 *)1);
    if (AddPostBase64Item(arg0, &target_0224f3e4, &frame.sp4, Strlen_020ab40c(&frame.sp4)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f3ec, arg1, Strlen_020ab40c(arg1)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f3f4, arg1 + 0xE, Strlen_020ab40c(arg1 + 0xE)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f3fc, arg1 + 0x41, Strlen_020ab40c(arg1 + 0x41)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f404, arg1 + 0x6F, Strlen_020ab40c(arg1 + 0x6F)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f40c, arg1 + 0x15, Strlen_020ab40c(arg1 + 0x15)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f414, arg1 + 0x1A, Strlen_020ab40c(arg1 + 0x1A)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f41c, arg1 + 0x1D, Strlen_020ab40c(arg1 + 0x1D)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f424, arg1 + 0x1F, Strlen_020ab40c(arg1 + 0x1F)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f42c, arg1 + 0x2C, Strlen_020ab40c(arg1 + 0x2C)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f434, arg1 + 0x2F, Strlen_020ab40c(arg1 + 0x2F)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f43c, arg1 + 0x34, Strlen_020ab40c(arg1 + 0x34)) != 0) {
        return 0;
    }
    if (AddPostBase64Item(arg0, &target_0224f444, arg1 + 0x7E, Wcslen(arg1 + 0x7E) * 2) != 0) {
        return 0;
    }
    if ((arg2 == 1) && (AddPostBase64Item(arg0, &target_0224f44c, arg1 + 0x4E, Strlen_020ab40c(arg1 + 0x4E)) != 0)) {
        return 0;
    }
    target_02092cfc(&frame.sp4, 0x21, &target_0224f454, 3U, (s8 *)1);
    if (target_02211ae8(arg0, &target_0224f46c, &frame.sp4) != 0) {
        return 0;
    }
    if (target_02211ae8(arg0, &target_0224f478, arg1 + 0x15) == 0) {
        return 1;
    }
    return 0;
}

