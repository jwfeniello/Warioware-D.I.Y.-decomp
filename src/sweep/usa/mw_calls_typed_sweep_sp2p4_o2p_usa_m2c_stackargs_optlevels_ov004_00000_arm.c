/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMenuCanvasResources ov004_021de5bc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define InitCanvasSurface target_01ff82f0
#define LoadResourceAndBindAnimation target_021de674
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void InitCanvasSurface(void *, s32, u32);
void LoadResourceAndBindAnimation(void *);

void InitMenuCanvasResources(void *arg0) {
    s32 var_r8;
    s32 var_r9;
    s32 var_r9_2;

    M2C_FIELD(arg0, s8 *, 0x8B8) = 0;
    M2C_FIELD(arg0, s8 *, 0x8B9) = 0;
    LoadResourceAndBindAnimation(arg0);
    var_r8 = 0;
    do {
        InitCanvasSurface((void *) ((var_r8 * 0x28) + (s32) arg0), 0x1C, 0x10U);
        var_r8 += 1;
    } while (var_r8 < 2);
    var_r9 = 0;
    do {
        InitCanvasSurface((void *) ((var_r9 * 0x28) + (s32) (arg0 + 0x50)), 0xA, 2U);
        var_r9 += 1;
    } while (var_r9 < 0x28);
    var_r9_2 = 0;
    do {
        InitCanvasSurface((void *) ((var_r9_2 * 0x28) + (s32) (arg0 + 0x690)), 0x16, 2U);
        var_r9_2 += 1;
    } while (var_r9_2 < 8);
    InitCanvasSurface(arg0 + 0x7D0, 0x14, 2U);
}

