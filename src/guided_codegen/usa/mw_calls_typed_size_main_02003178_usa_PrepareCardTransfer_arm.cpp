struct CardState {
  unsigned capacity, requested, remaining, reserved;
  unsigned response[4];
  unsigned cardEnd, start, error, cursor, progress, unused34, transferred,
      transferMode, flags, statusFlags;
  unsigned short timeout;
};
extern "C" {
extern CardState target_020c94a8;
extern unsigned target_020c94b8[];
int target_02002e78(unsigned *, unsigned);
int target_02003314();
}

extern "C" int main_02003178_usa_PrepareCardTransfer() {
  target_020c94a8.timeout = 20;
  target_020c94a8.remaining = target_020c94a8.requested;
  target_020c94a8.transferMode = 0;
  if (target_020c94a8.cardEnd < 0x08000000 || !target_020c94a8.requested ||
      target_020c94a8.requested > target_020c94a8.capacity) {
    target_020c94a8.requested = 0;
    target_02003314();
    target_020c94a8.error = 2;
    return 0;
  }
  target_020c94a8.cardEnd -= 0x600000;
  if (target_020c94a8.requested > target_020c94a8.cardEnd) {
    target_020c94a8.requested = 0;
    target_02003314();
    target_020c94a8.error = 2;
    return 0;
  }
  target_020c94a8.start = target_020c94a8.cardEnd - target_020c94a8.requested;
  if (!target_02002e78(target_020c94b8, target_020c94a8.flags)) {
    target_02003314();
    target_020c94a8.error = 4;
    return 0;
  }
  target_020c94a8.transferred = 0;
  target_020c94a8.progress = 0;
  target_020c94a8.cursor = 0;
  target_020c94a8.error = 0;
  target_02003314();
  target_020c94a8.error = 0;
  return 1;
}
