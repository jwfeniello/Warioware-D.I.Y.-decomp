
typedef unsigned char u8;

typedef int bool;
extern u8 target_0225571c[];
extern void target_0222de28();
extern void target_02230bf0();

void ov030_02230c90_usa_ghidra(void)

{
  (*(u8 *)target_0225571c) = (*(u8 *)target_0225571c) + 1;
  if ((*(u8 *)target_0225571c) < 0x78) {
    return;
  }
  target_0222de28(target_02230bf0);
  return;
}

