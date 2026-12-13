/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferWidgetsAndRefresh ov005_021ff318_usa_stack_layout
#define ResetTransferWidgets10AtE3FC target_021fecd8
#define UpdateTransferChoiceWidgets target_02201a5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern s32 target_021a2b84;
extern s32 target_021a2bc8;
void ResetTransferWidgets10AtE3FC(void *);
void target_021fee74(void *, s32);
void UpdateTransferChoiceWidgets(void *, void *, s32, s32);

s32 ResetTransferWidgetsAndRefresh(void *arg0, s32 arg1, s32 arg2) {
  s32 var_ip;
  s32 var_r3;

  var_r3 = 0;
  for (var_ip = 0; var_ip < 10; var_ip++) {
    if (arg1 == ((var_ip * 0x170) + (s32)(arg0 + 0xe3fc))) {
      var_r3 = var_ip;
      break;
    }
  }
  if (var_r3 == target_021a2bc8) {
    return 0;
  }
  target_021a2bc8 = var_r3;
  target_021a2b84 = -1;
  ResetTransferWidgets10AtE3FC(arg0);
  UpdateTransferChoiceWidgets(arg0, (void *)arg1, 1, 1);
  target_021fee74(arg0, arg2);
  return 1;
}
