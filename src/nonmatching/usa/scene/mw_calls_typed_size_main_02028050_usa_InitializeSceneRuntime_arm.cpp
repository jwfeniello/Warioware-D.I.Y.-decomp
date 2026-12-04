typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
extern "C" {
extern u8 target_021a2b5c, target_020c0b54;
void target_020280f4();
void target_02028114();
void target_02028168();
void target_02028198();
void target_020281ec();
void target_0202820c();
void target_02028250();
void target_0202828c();
void target_020282ac();
void target_020282f0();
void target_02028350();
}

extern "C" void main_02028050_usa_InitializeSceneRuntime(void) {
  target_020280f4();
  *(s32 *)((u8 *)&target_021a2b5c + 0xC8) = 0;
  *(s32 *)((u8 *)&target_021a2b5c + 0x2C) = 0;
  *(s32 *)((u8 *)&target_021a2b5c + 0xD8) = 0;
  *(s32 *)((u8 *)&target_021a2b5c + 0x90) = 0;
  *(s32 *)((u8 *)&target_021a2b5c + 0x94) = 0;
  target_02028114();
  *(s32 *)((u8 *)&target_021a2b5c + 0x160) = 0;
  *(s32 *)((u8 *)&target_021a2b5c + 0x134) = 0;
  *(s32 *)((u8 *)&target_021a2b5c + 0x144) = 0;
  *(u8 *)((u8 *)&target_020c0b54 + 0) = 1;
  target_02028168();
  target_02028198();
  target_020281ec();
  *(s8 *)((u8 *)&target_021a2b5c + 0x14) = 0;
  *(s8 *)((u8 *)&target_021a2b5c + 6) = 0;
  target_0202820c();
  *(s32 *)((u8 *)&target_021a2b5c + 0xD4) = 0;
  *(s32 *)((u8 *)&target_020c0b54 + 0x14) = -1;
  *(s8 *)((u8 *)&target_021a2b5c + 2) = 0;
  target_02028250();
  target_0202828c();
  target_020282ac();
  target_020282f0();
  target_02028350();
}