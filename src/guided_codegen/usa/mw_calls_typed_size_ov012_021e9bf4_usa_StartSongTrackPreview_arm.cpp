typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
extern u8 target_021ea1d0[], target_021cad24[];
extern signed char target_021ea1c8[];
int target_02031580(u8 *, int), target_02031560(u8 *, int),
    target_02031570(u8 *, int);
void target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int);
}

extern "C" void ov012_021e9bf4_usa_StartSongTrackPreview(u8 *scene, int bank,
                                                         int track, int base) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int note = target_02031580(*owner, track);
  u8 *handle = scene + 0x286c + track * 8;
  target_0208e9f8(handle, bank, -1, -1, note / 8, base + (note % 8) * 25);
  target_0208c368(handle, target_021ea1d0[target_02031560(*owner, track)]);
  target_0208c3d0(handle, 65535,
                  target_021ea1c8[target_02031570(*owner, track)]);
}
