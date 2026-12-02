typedef unsigned char u8;
struct Pairs {
  u8 controllers[2][28];
  u8 entries[2][48];
};
extern void target_020891a4(void *), target_02088ff4(void *);
void main_0200afa8_usa_InitializeRecordPairs(struct Pairs *pairs) {
  int i = 0;
  while (i < 2) {
    target_020891a4(pairs->entries[i]);
    target_02088ff4(pairs->controllers[i]);
    ((int *)((u8 *)pairs + 0x1b98))[i] = 0;
    i++;
  }
}
