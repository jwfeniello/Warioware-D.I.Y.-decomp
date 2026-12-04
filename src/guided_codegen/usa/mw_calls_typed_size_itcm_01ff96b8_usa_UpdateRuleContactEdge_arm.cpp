typedef unsigned char u8;

extern "C" void itcm_01ff96b8_usa_UpdateRuleContactEdge(u8 *s, int rule,
                                                        int trigger,
                                                        unsigned status) {
  u8 *start = s + 0x8c + rule * 6;
  start[trigger] = 0;
  if ((s + rule * 6 + trigger)[0x68] != status) {
    (s + 0x68 + rule * 6)[trigger] = status;
    if ((s + 0x68 + rule * 6)[trigger])
      *(signed char *)(start + trigger) = status;
  }
}
