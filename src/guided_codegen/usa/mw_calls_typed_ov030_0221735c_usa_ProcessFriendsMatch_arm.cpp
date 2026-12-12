/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessFriendsMatch ov030_0221735c_usa_ProcessFriendsMatch
#define FriendProcess target_022191a8
#define TransportProcess target_022220b8
#define RecvBuddyMessage target_02217e68
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_02252874;
extern "C" int target_02216518(), target_02215b50(), target_020514c0(),
    target_02217bc8(int), target_0205d470(void *, int, int, int),
    target_0205d4f0(void *, int, void *, int);
extern "C" void target_02217b44(), target_02217b48(int), target_02218400(),
    target_0221854c(int, int), target_02218438(), FriendProcess(),
    target_0221adbc(int), TransportProcess(), target_020711e4(void *);
extern "C" u8 target_02217e30[], RecvBuddyMessage[], target_02219608[],
    target_022195bc[], target_02219638[];
extern "C" void ProcessFriendsMatch() {
  if (target_02216518())
    target_02217b44();
  if (!target_02252874 || !*(int *)(target_02252874 + 0x24) ||
      target_02215b50())
    return;
  switch (*(int *)(target_02252874 + 0x24)) {
  case 1:
    switch (target_020514c0()) {
    case 1:
      if (target_02217bc8(target_0205d470(target_02252874 + 0x1c,
                                          *(int *)(target_02252874 + 0xa0), 16,
                                          11)))
        return;
      if (target_02217bc8(
              target_0205d4f0(target_02252874 + 0x1c, 0, target_02217e30, 0)))
        return;
      if (target_02217bc8(
              target_0205d4f0(target_02252874 + 0x1c, 3, RecvBuddyMessage, 0)))
        return;
      if (target_02217bc8(
              target_0205d4f0(target_02252874 + 0x1c, 7, target_02219608, 0)))
        return;
      if (target_02217bc8(
              target_0205d4f0(target_02252874 + 0x1c, 1, target_022195bc, 0)))
        return;
      if (target_02217bc8(
              target_0205d4f0(target_02252874 + 0x1c, 2, target_02219638, 0)))
        return;
      target_02217b48(2);
      target_02218400();
      break;
    case 2:
      target_0221854c(3, -20110);
      return;
    case 3:
      target_0221854c(4, -20101);
      return;
    }
    break;
  case 2:
    target_02218438();
    break;
  case 3:
  case 4:
    FriendProcess();
    target_0221adbc(0);
    break;
  case 5:
    target_0221adbc(1);
    FriendProcess();
    break;
  case 6:
    TransportProcess();
    FriendProcess();
    if (((volatile u8 *)target_02252874)[0x38d] == 2 ||
        ((volatile u8 *)target_02252874)[0x38d] == 3)
      target_0221adbc(1);
    else if (*(void **)target_02252874)
      target_0221adbc(0);
    break;
  }
  if (target_02252874[0x390] == 1) {
    if (*(void **)(target_02252874 + 0x388)) {
      target_020711e4(*(void **)(target_02252874 + 0x388));
      *(void **)(target_02252874 + 0x388) = 0;
    }
    target_02252874[0x390] = 0;
  }
}
