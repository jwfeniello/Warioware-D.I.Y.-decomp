typedef unsigned char u8;
extern "C" {
extern int target_020c0b70, target_021a2c38, target_021a2c44, target_021a2c54,
    target_021a2c6c, target_021a2c70, target_021a2c78, target_021a2c80,
    target_020c0b74, target_021a2cac, target_021a2c24;
void target_02002298(void *, int);
}

extern "C" void ov004_021e9df0_usa_ResetSceneModeSettings(u8 *scene) {
  target_02002298(*(void **)(scene + 16), 19);
  target_021a2c44 = 0;
  target_020c0b70 = 120;
  target_021a2c54 = 0;
  target_021a2c6c = 0;
  target_021a2c70 = 0;
  target_021a2c78 = 0;
  target_021a2c80 = 0;
  target_020c0b74 = 0;
  target_021a2cac = 0;
  target_021a2c38 = 8;
  target_021a2c24 = 4;
}
