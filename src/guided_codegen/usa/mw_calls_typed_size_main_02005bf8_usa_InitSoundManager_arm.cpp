typedef unsigned char u8;
extern "C" {
void target_02005ca0(u8 *), target_0208c33c(u8 *), target_0208bf3c(),
    target_0208c368(u8 *, int), target_02005e68(u8 *);
void *target_02002730(unsigned, int), *target_0208db34(void *, unsigned);
}

extern "C" u8 *main_02005bf8_usa_InitSoundManager(u8 *self) {
  target_02005ca0(self + 0xd4008);
  target_0208c33c(self + 0xd50e0);
  self[0xd50e4] = 0;
  for (int i = 0; i < 3; i++)
    ((int *)(self + 0xd5030))[i] = 0;
  for (int i = 0; i < 2; i++)
    ((int *)(self + 0xd4000))[i] = 0;
  (*(int *)(self + 0xd502c)) = 0;
  self[0xd50d0] = 1;
  self[0xd50d1] = 1;
  self[0xd50d3] = 0;
  self[0xd50d2] = 0;
  (*(int *)(self + 0xd50d4)) = 127;
  (*(int *)(self + 0xd50d8)) = 0;
  (*(int *)(self + 0xd50dc)) = 127;
  (*(int *)(self + 0xd50e8)) = 0;
  self[0xd50ec] = 0;
  (*(int *)(self + 0xd50f0)) = 0;
  (*(int *)(self + 0xd50f4)) = 0;
  return self;
}
