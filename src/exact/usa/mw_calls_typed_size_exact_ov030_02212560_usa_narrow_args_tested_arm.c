/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearQuad_02093bcc target_02093bcc
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_ClearQuad_02093bcc_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
extern M2C_UNK target_0224f73c;
extern M2C_UNK target_0224f750;
extern M2C_UNK target_02252768;
void ClearQuad_02093bcc(struct Data_ClearQuad_02093bcc_arg0 *);
void MemFill32_0209561c(u32, s32, u32);
void target_022127f8(void);

typedef struct { u32 a, b, c; } Trip;
typedef struct {
    u8 *buf;
    s32 field_4;
    u32 pad[3];
    s32 field_14;
} Ctx;
#define G (*(Ctx *)&target_02252768)

s32 ov030_02212560_usa_narrow_args(Trip *arg0) {
    void *(*alloc)(void *, s32);
    void *p;

    alloc = (void *(*)(void *, s32))arg0->a;
    if (G.buf != 0) {
        return 4;
    }
    p = alloc(&target_0224f73c, 0x11F4);
    G.buf = (u8 *)p;
    if (p == 0) {
        return 4;
    }
    MemFill32_0209561c((u32)p, 0, 0x11F4U);
    *(s32 *)(G.buf + 0x1004) = 0xFFFE7961;
    *(Trip *)(G.buf + 0x1108) = *arg0;
    if (G.field_14 != 0) {
        return 4;
    }
    p = alloc(&target_0224f750, 0x1C14);
    G.field_14 = (s32)p;
    if (p == 0) {
        return 4;
    }
    G.field_4 = 0;
    ClearQuad_02093bcc((struct Data_ClearQuad_02093bcc_arg0 *)(G.buf + 0x11DC));
    target_022127f8();
    return 0;
}
