/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareCardTransfer main_02003178_usa_PrepareCardTransfer
#define PollCardTransfer target_02003314
#define ReadCardResponseWords target_02002e78
/* NAMES END */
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
int ReadCardResponseWords(unsigned *, unsigned);
int PollCardTransfer();
}

extern "C" int PrepareCardTransfer() {
  target_020c94a8.timeout = 20;
  target_020c94a8.remaining = target_020c94a8.requested;
  target_020c94a8.transferMode = 0;
  if (target_020c94a8.cardEnd < 0x08000000 || !target_020c94a8.requested ||
      target_020c94a8.requested > target_020c94a8.capacity) {
    target_020c94a8.requested = 0;
    PollCardTransfer();
    target_020c94a8.error = 2;
    return 0;
  }
  target_020c94a8.cardEnd -= 0x600000;
  if (target_020c94a8.requested > target_020c94a8.cardEnd) {
    target_020c94a8.requested = 0;
    PollCardTransfer();
    target_020c94a8.error = 2;
    return 0;
  }
  target_020c94a8.start = target_020c94a8.cardEnd - target_020c94a8.requested;
  if (!ReadCardResponseWords(target_020c94b8, target_020c94a8.flags)) {
    PollCardTransfer();
    target_020c94a8.error = 4;
    return 0;
  }
  target_020c94a8.transferred = 0;
  target_020c94a8.progress = 0;
  target_020c94a8.cursor = 0;
  target_020c94a8.error = 0;
  PollCardTransfer();
  target_020c94a8.error = 0;
  return 1;
}
