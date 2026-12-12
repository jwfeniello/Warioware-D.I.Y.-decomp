/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCardCommand main_02002c8c_usa_WriteCardCommand
/* NAMES END */
typedef volatile unsigned char Reg8;

extern "C" int WriteCardCommand(unsigned a, unsigned b) {
  while (*(volatile unsigned *)0x040001a4 & 0x80000000) {
  }
  Reg8 *reg = (Reg8 *)0x040001a1;
  reg[0] = 0xc0;
  reg[7] = a >> 24;
  reg[8] = a >> 16;
  reg[9] = a >> 8;
  reg[10] = a >> 0;
  reg[11] = b >> 24;
  reg[12] = b >> 16;
  reg[13] = b >> 8;
  reg[14] = b >> 0;
  return 1;
}
