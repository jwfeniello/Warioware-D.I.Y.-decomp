
typedef unsigned char u8;

typedef int bool;
extern u8 target_02255734[];
extern void target_0222de28();
extern void target_02231ecc();

void ov030_02231f78_usa_ghidra(void)

{
  (*(u8 *)target_02255734) = (*(u8 *)target_02255734) + 1;
  if ((*(u8 *)target_02255734) < 0x78) {
    return;
  }
  target_0222de28(target_02231ecc);
  return;
}

