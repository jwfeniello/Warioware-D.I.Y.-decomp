
typedef unsigned char u8;

typedef int bool;
extern u8 target_02255760[];
extern void target_0222de28();
extern void target_02238418();

void ov030_022384c4_usa_ghidra(void)

{
  (*(u8 *)target_02255760) = (*(u8 *)target_02255760) + 1;
  if ((*(u8 *)target_02255760) < 0x78) {
    return;
  }
  target_0222de28(target_02238418);
  return;
}

