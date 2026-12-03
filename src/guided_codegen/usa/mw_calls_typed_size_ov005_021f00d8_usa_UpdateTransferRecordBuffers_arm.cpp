typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
void target_021f007c(u8 *, u8 *, u8 *, u8 *, unsigned);
}

extern "C" void ov005_021f00d8_usa_UpdateTransferRecordBuffers(u8 *s) {
  u8 *state = target_021a2b90 + 0xf64;
  target_021f007c(s, target_021a2b90 + 0x1e58, state + 0x7c54, state + 0x7cb8,
                  *(unsigned *)(target_021a2b90 + 0x15c8));
  target_021f007c(s, target_021a2b90 + 0x8c80, state + 0xe948, state + 0xe966,
                  *(unsigned *)(target_021a2b90 + 0x1680));
  for (unsigned i = 0; i < *(unsigned *)(target_021a2b90 + 0x1738); i++) {
    target_021f007c(s, (target_021a2b90 + 0xf8e8) + i * 0x30f0,
                    (state + 0x14b64) + i * 48, (state + 0x14bc4) + i * 48,
                    *(unsigned *)(target_021a2b90 + 0x1a58 + i * 4));
  }
}
