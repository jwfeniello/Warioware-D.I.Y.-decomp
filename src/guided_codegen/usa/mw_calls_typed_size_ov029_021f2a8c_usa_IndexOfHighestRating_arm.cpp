typedef unsigned char u8;
extern "C" {
int target_02031c24(u8 *, int), target_02031ca4(u8 *), target_02031d24(u8 *),
    target_0208f6d8(int, int);
}

extern "C" int ov029_021f2a8c_usa_IndexOfHighestRating(int a, int b, int c) {
  int winner;
  if (c >= a) {
    if (c >= b)
      winner = 2;
    else
      winner = 1;
  } else {
    if (a >= b)
      winner = 0;
    else
      winner = 1;
  }
  return winner;
}
