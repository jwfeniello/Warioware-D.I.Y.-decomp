typedef unsigned char u8;
extern "C" {
extern int target_020c94a8[];
int target_020030b4(int), target_02003274(int);
}

extern "C" int main_02003314_usa_PollCardTransfer() {
  switch (target_020c94a8[15]) {
  case 0:
    return 1;
  case 1:
    if (!target_020030b4(target_020c94a8[17]))
      return 0;
    break;
  default:
    return 0;
  }
  target_020c94a8[15] = 0;
  return target_02003274(-1);
}
