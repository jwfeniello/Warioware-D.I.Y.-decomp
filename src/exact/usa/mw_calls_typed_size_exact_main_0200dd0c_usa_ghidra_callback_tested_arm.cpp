/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWidgetAnimationTracks main_0200dd0c_usa_ghidra_callback
#define InitAnimationTrack target_0200cd1c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

struct Obj {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u16 field_16;
    u8 field_18;
    u8 padding_19[1];
    u16 field_1a;
    u16 field_1c;
    u8 field_1e;
    u8 b1f_0 : 6;
    u8 b1f_6 : 2;
    u8 b20_0 : 3;
    u8 b20_3 : 1;
    u8 b20_4 : 1;
    u8 b20_5 : 1;
    u8 b20_6 : 1;
    u8 b20_7 : 1;
    u8 b21_0 : 1;
    u8 b21_1 : 1;
    u8 b21_2 : 1;
    u8 b21_3 : 1;
    u8 b21_4 : 1;
    u8 b21_5 : 1;
    u8 b21_6 : 1;
    u8 b21_7 : 1;
    u8 b22_0 : 5;
    u8 b22_5 : 3;
    u8 b23_0 : 5;
    u8 b23_5 : 3;
    u8 field_24[0x50 - 0x24];
    u16 field_50;
    u16 field_52;
    u16 field_54;
    u16 field_56;
    Obj *field_58;
    Callback cb[12];
    u8 field_bc;
};

extern "C" void InitAnimationTrack(...);
extern "C" void SetControlVisibility(...);

extern "C" void InitWidgetAnimationTracks(Obj *arg0)
{
  arg0->field_4 = 0;
  arg0->field_8 = 0;
  arg0->field_c = 0;
  arg0->field_10 = 0;
  arg0->field_12 = 0;
  arg0->field_14 = 0;
  arg0->field_16 = 0;
  arg0->field_18 = 0;
  arg0->field_1a = 0;
  arg0->field_1c = 0;
  arg0->b20_0 = 1;
  arg0->field_1e = 0;
  arg0->b1f_0 = 0;
  SetControlVisibility(arg0, 1);
  arg0->b20_4 = 1;
  arg0->b20_5 = 1;
  arg0->b20_6 = 0;
  arg0->b20_7 = 0;
  arg0->b21_0 = 0;
  arg0->b21_1 = 0;
  arg0->b21_2 = 0;
  arg0->b21_3 = 0;
  arg0->b21_4 = 0;
  arg0->b21_5 = 0;
  arg0->b21_6 = 0;
  arg0->b22_0 = 0x1e;
  arg0->b23_0 = 0xf;
  arg0->field_50 = 0;
  arg0->field_52 = 0;
  arg0->field_54 = 0;
  arg0->field_56 = 0;
  arg0->field_58 = arg0;
  arg0->cb[0] = 0;
  arg0->cb[1] = 0;
  arg0->cb[2] = 0;
  arg0->cb[3] = 0;
  arg0->cb[4] = 0;
  arg0->cb[5] = 0;
  arg0->cb[6] = 0;
  arg0->cb[7] = 0;
  arg0->cb[8] = 0;
  arg0->cb[9] = 0;
  arg0->cb[11] = 0;
  arg0->cb[10] = 0;
  arg0->field_bc = 0;
  InitAnimationTrack(arg0->field_24);
}
