/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

extern u8 target_02255858[];
extern void target_02246a78();

int ov030_02246acc_usa_recovered_operand(undefined *arg0)

{
  target_02246a78(*(undefined **)(arg0 + 0x34));
  target_02246a78(*(undefined **)(arg0 + 0x38));
  if (*(int *)(arg0 + 0x20) != 0) {
    if (*(int *)(*(int *)(arg0 + 0x20) + 0x800) != 0) {
      (*(*(s32 (**)())target_02255858))(*(int *)(*(int *)(arg0 + 0x20) + 0x800));
    }
    (*(*(s32 (**)())target_02255858))(*(undefined4 *)(arg0 + 0x20));
  }
  (*(*(s32 (**)())target_02255858))(*(undefined4 *)(arg0 + 0x24));
  (*(*(s32 (**)())target_02255858))(arg0);
  return 1;
}
