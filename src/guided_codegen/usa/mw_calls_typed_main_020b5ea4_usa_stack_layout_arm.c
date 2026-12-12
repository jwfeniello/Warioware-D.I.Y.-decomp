/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunStaticInitializers main_020b5ea4_usa_stack_layout
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

void RunStaticInitializers(void) {
  M2C_UNK (**var_r4)();
  M2C_UNK (*temp_r0)();

  var_r4 = (M2C_UNK(**)())0x020BFC08;
  while (var_r4 && (temp_r0 = *var_r4) != 0) {
    temp_r0();
    var_r4++;
  }
}
