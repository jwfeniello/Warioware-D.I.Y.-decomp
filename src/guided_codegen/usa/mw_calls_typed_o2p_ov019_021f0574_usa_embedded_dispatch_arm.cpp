/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginOrMoveEditorRectSelection ov019_021f0574_usa_embedded_dispatch
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define ApplySpriteOnce target_02005bbc
#define ResetEditorDragCursor target_022011e0
#define SetControlVisibility target_0200ea20
#define CloseEditorPopupWithSound target_02201864
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_ApplySpriteOnce_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_GetTouchOffsetX_arg0 {
    u8 padding_0[16];
    s16 field_10;
};
struct Data_GetTouchOffsetY_arg0 {
    u8 padding_0[18];
    s16 field_12;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov019_021f0574_arg0_field37b8 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_ov019_021f0574_arg0_field3928 {
    u8 padding_0[44];
    u32 field_2c;
};
struct Data_func_ov019_021f0574_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[7475];
    u8 field_29e4;
    u8 padding_29e5[1375];
    u8 field_2f44;
    u8 padding_2f45[2163];
    struct Data_func_ov019_021f0574_arg0_field37b8 * field_37b8;
    u8 padding_37bc[40];
    u8 field_37e4;
    u8 padding_37e5[323];
    struct Data_func_ov019_021f0574_arg0_field3928 * field_3928;
    u8 padding_392c[40];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
    u8 padding_3f15[161819];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[192];
    u8 field_2b82c;
    u8 padding_2b82d[1];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
    u16 field_2b836;
    u16 field_2b838;
    u16 field_2b83a;
    u16 field_2b83c;
    u8 field_2b83e;
};
struct Data_func_ov019_021f0574_arg1 {
    u8 padding_0[16];
    s16 field_10;
    s16 field_12;
    u8 padding_14[13];
    u8 field_21;
};
struct Data_func_ov019_022011e0_arg0_field2b978 {
    u8 padding_0[12];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov019_022011e0_arg0 {
    u8 padding_0[3240];
    s32 field_ca8;
    u8 padding_cac[4];
    u8 field_cb0;
    u8 padding_cb1[23];
    void * field_cc8;
    u32 field_ccc;
    u8 padding_cd0[12];
    u32 field_cdc;
    u8 padding_ce0[80];
    u32 field_d30;
    s32 field_d34;
    u32 field_d38;
    s32 field_d3c;
    u8 padding_d40[7244];
    u32 field_298c;
    u16 field_2990;
    u8 padding_2992[1458];
    u8 field_2f44;
    u8 padding_2f45[2207];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
    u8 padding_3f15[162403];
    struct Data_func_ov019_022011e0_arg0_field2b978 * field_2b978;
    u32 field_2b97c;
    u16 field_2b980;
};
struct Data_func_ov019_02201864_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[11059];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
    u8 padding_3f15[161819];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[192];
    u8 field_2b82c;
    u8 padding_2b82d[3];
    s16 field_2b830;
    u8 padding_2b832[2];
    s16 field_2b834;
};
extern M2C_UNK target_020c975c;
extern "C" s16 GetTouchOffsetX(struct Data_GetTouchOffsetX_arg0 *);
extern "C" s16 GetTouchOffsetY(struct Data_GetTouchOffsetY_arg0 *);
extern "C" void ApplySpriteOnce(struct Data_ApplySpriteOnce_arg0 *, s32);
extern "C" void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern "C" void ResetEditorDragCursor(struct Data_func_ov019_022011e0_arg0 *, s32);
extern "C" void CloseEditorPopupWithSound(struct Data_func_ov019_02201864_arg0 *);

struct CallTable11 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); virtual int method10(); virtual int method11(); };
extern "C" void BeginOrMoveEditorRectSelection(struct Data_func_ov019_021f0574_arg0 *arg0, struct Data_func_ov019_021f0574_arg1 *arg1) {
    s32 var_r0;

    if ((((CallTable11 *)((u8 *)arg0 + 0x37b8))->method11() != 0) || (((CallTable11 *)((u8 *)arg0 + 0x3928))->method11() != 0)) {
        arg1->field_21 &= ~0x40;
        return;
    }
    if (arg0->field_2b82c == 0) {
        arg0->field_2b82e = GetTouchOffsetX((struct Data_GetTouchOffsetX_arg0 *) arg1) + 0x60;
        arg0->field_2b830 = GetTouchOffsetY((struct Data_GetTouchOffsetY_arg0 *) arg1) + 0x40;
        arg0->field_2b832 = arg0->field_2b82e;
        arg0->field_2b834 = arg0->field_2b830;
        arg0->field_2b83e = 0;
        arg0->field_2b82c = 1;
        if (arg0->field_2b730 != 0x16) {
            SetControlVisibility((struct Data_SetControlVisibility_arg0 *) ((arg0->field_2b768 * 0x118) + (s32) (&arg0->padding_cb1[0x6F] + 0x5E000)), 0);
        }
        if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
            var_r0 = M2C_FIELD(&target_020c975c, s32 *, 0);
        } else {
            var_r0 = 0;
        }
        if (var_r0 & 0x300) {
            arg0->field_2b82e = (arg0->field_2b82e + 4) & ~7;
            arg0->field_2b830 = (arg0->field_2b830 + 4) & ~7;
        }
        ApplySpriteOnce((struct Data_ApplySpriteOnce_arg0 *) (&arg0->padding_0[0x9E0] + 0x2000), 0x2F);
        ResetEditorDragCursor((struct Data_func_ov019_022011e0_arg0 *) arg0, 1);
        return;
    }
    if (((s32) (GetTouchOffsetX((struct Data_GetTouchOffsetX_arg0 *) arg1) + 0x60) >= (s32) arg0->field_2b82e) && ((s32) (GetTouchOffsetX((struct Data_GetTouchOffsetX_arg0 *) arg1) + 0x60) <= (s32) arg0->field_2b832) && ((s32) (GetTouchOffsetY((struct Data_GetTouchOffsetY_arg0 *) arg1) + 0x40) >= (s32) arg0->field_2b830) && ((s32) (GetTouchOffsetY((struct Data_GetTouchOffsetY_arg0 *) arg1) + 0x40) <= (s32) arg0->field_2b834)) {
        arg0->field_2b83e = 1;
        arg0->field_2b836 = (u16) arg0->field_2b82e;
        arg0->field_2b83a = (u16) arg0->field_2b832;
        arg0->field_2b838 = (u16) arg0->field_2b830;
        arg0->field_2b83c = (u16) arg0->field_2b834;
        ApplySpriteOnce((struct Data_ApplySpriteOnce_arg0 *) (&arg0->padding_0[0x9E0] + 0x2000), 0x32);
        ResetEditorDragCursor((struct Data_func_ov019_022011e0_arg0 *) arg0, 1);
        return;
    }
    CloseEditorPopupWithSound((struct Data_func_ov019_02201864_arg0 *) arg0);
}