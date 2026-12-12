/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestTransferPageWrapper main_020268cc_usa_ghidra_infer
#define SetConnectionCommandParams target_020224dc
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
extern u32 * SetConnectionCommandParams();

void RequestTransferPageWrapper(int *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                  int param_7)

{
  SetConnectionCommandParams(*param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}

