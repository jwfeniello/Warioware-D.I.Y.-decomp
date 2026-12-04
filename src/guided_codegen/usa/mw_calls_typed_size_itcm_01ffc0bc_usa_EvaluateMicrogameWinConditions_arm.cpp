typedef unsigned char u8;
extern "C" void itcm_01ffc0bc_usa_EvaluateMicrogameWinConditions(u8 *runtime) {
  enum { SwitchOn = 1, SwitchOff = 2 };
  if (runtime[0x40] || runtime[0x41])
    return;
  for (int group = 0; group < 6; ++group) {
    int pass = 1;
    for (int i = 0; i < 6; ++i) {
      u8 *entry = runtime + group * 48 + i * 8;
      int kind = *(int *)(entry + 0x320c4), object = *(int *)(entry + 0x320c8);
      switch (kind) {
      case SwitchOn:
        if (object >= 0 && object < 15 && !runtime[object * 0x2a14 + 0x53])
          pass = 0;
        break;
      case SwitchOff:
        if (object >= 0 && object < 15 && runtime[object * 0x2a14 + 0x53])
          pass = 0;
        break;
      default:
        // An empty first slot disables the entire group.
        if (!i)
          pass = 0;
        break;
      }
      if (!pass)
        break;
    }
    // Any satisfied group sets both the win state and its transition flag.
    if (pass) {
      runtime[0x40] = 1;
      runtime[0x42] = 1;
    }
  }
}
