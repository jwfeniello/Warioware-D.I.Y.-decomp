/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickMenuEntryScoreDelay ov002_021e55a0_usa_ghidra_callback
#define SetUpMenuEntryBadge target_021e5fb0_a1
#define ShowEntryScoreDigits target_021eafa8_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Data_func_ov002_021e5fb0_arg0 {
    u8 padding_0[95132];
    u32 field_1739c;
    u32 field_173a0;
    u8 padding_173a4[92334];
    u8 field_2dc52;
};
struct Data_func_ov002_021eafa8_arg0 {
    u8 padding_0[90636];
    u32 field_1620c;
    u32 field_16210;
    u8 padding_16214[96830];
    u8 field_2dc52;
};
struct Data_func_ov002_021e55a0_arg0 {
    u8 padding_0[187474];
    u8 field_2dc52;
    u8 padding_2dc53[33];
    u32 field_2dc74;
};
struct Data_func_ov002_021e55a0_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
};
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" void SetUpMenuEntryBadge(struct Data_func_ov002_021e5fb0_arg0 *);
extern "C" void ShowEntryScoreDigits(struct Data_func_ov002_021eafa8_arg0 *, s32);

extern "C" void TickMenuEntryScoreDelay(struct Data_func_ov002_021e55a0_arg0 *arg0,struct Data_func_ov002_021e55a0_arg1 *arg1)

{
  if (arg0->field_2dc74 == 0) {
    arg0->field_2dc52 = arg0->field_2dc52 | 0x40;
    ShowEntryScoreDigits((struct Data_func_ov002_021eafa8_arg0 *)arg0,1);
    SetUpMenuEntryBadge((struct Data_func_ov002_021e5fb0_arg0 *)arg0);
    *reinterpret_cast<Callback *>(&(arg1->field_5c)) = 0;
    return;
  }
  arg0->field_2dc74 = arg0->field_2dc74 - 1;
  return;
}

