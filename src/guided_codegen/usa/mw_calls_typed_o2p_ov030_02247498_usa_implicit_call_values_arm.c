/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;

extern u8 target_02255858[];

void ov030_02247498_usa_implicit_call_values(undefined *arg0)

{
  if (arg0 == (undefined *)0x0) {
    return;
  }
  if (*(int *)(arg0 + 0x800) != 0) {
    (*(*(s32 (**)())target_02255858))(*(int *)(arg0 + 0x800));
  }
  (*(*(s32 (**)())target_02255858))(arg0);
  return;
}
