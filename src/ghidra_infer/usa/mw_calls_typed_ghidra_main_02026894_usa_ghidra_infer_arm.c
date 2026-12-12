/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ForwardConnectionCommand main_02026894_usa_ghidra_infer
#define SetTransferCommandParams target_020224a0
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
extern u32 * SetTransferCommandParams();

void ForwardConnectionCommand(int *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                  int param_7,int param_8)

{
  SetTransferCommandParams(*param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}

