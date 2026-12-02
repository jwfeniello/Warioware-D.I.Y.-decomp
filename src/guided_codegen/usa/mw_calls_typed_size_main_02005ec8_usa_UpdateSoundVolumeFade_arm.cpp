typedef unsigned char u8;
extern "C" {
void target_02005ca0(u8 *), target_0208c33c(u8 *), target_0208bf3c(),
    target_0208c368(u8 *, int), target_02005e68(u8 *);
void *target_02002730(unsigned, int), *target_0208db34(void *, unsigned);
}

extern "C" void main_02005ec8_usa_UpdateSoundVolumeFade(u8 *self) {
  target_0208bf3c();
  if (self[0xd50d3])
    (*(int *)(self + 0xd50d4)) -= 4;
  else
    (*(int *)(self + 0xd50d4)) += 4;
  if ((*(int *)(self + 0xd50d4)) < (*(int *)(self + 0xd50d8)))
    (*(int *)(self + 0xd50d4)) = (*(int *)(self + 0xd50d8));
  if ((*(int *)(self + 0xd50d4)) > 127)
    (*(int *)(self + 0xd50d4)) = 127;
  target_0208c368(self + 0xd50e0, (*(int *)(self + 0xd50d4)));
}
