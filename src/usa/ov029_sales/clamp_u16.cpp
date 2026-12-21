/* Keeps a number within low and high, for the sales figures of a shipped
 * game. */
extern "C" void ClampU16(unsigned short *value, unsigned low, unsigned high) {
  if (*value < low)
    *value = low;
  if (*value > high)
    *value = high;
}
