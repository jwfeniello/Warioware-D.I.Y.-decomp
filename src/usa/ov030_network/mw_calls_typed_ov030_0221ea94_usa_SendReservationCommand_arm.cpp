/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SendResvCommand ov030_0221ea94_usa_SendReservationCommand
#define OS_GetTick target_02094654
#define str_dwc_pid target_02250898
#define SBServerGetIntValueA target_020737f8
#define DWCi_SendMatchCommand target_0221d1f8
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" u8 *target_02221b20();
extern "C" u8 str_dwc_pid[];
extern "C" int target_02074314(int, int), SBServerGetIntValueA(int, void *, int),
    target_020738a0(int), target_020738a8(int),
    DWCi_SendMatchCommand(int, int, int, int, void *, int);
extern "C" int DWCi_SendResvCommand(int id, int force) {
  int data[3], length;
  if (force || (!(*(int *)(target_02221b20() + 0x1c)) &&
                !(*(unsigned short *)(target_02221b20() + 0x1a)))) {
    (*(int *)(target_02221b20() + 0x1bc)) = 1;
    (*(u64 *)(target_02221b20() + 0x1c0)) = OS_GetTick();
    (*(int *)(target_02221b20() + 0xf4)) = id;
    (*(int *)(target_02221b20() + 0x204)) = 0;
    return 0;
  }
  if ((*(u8 *)(target_02221b20() + 0x15)) == 0) {
    int server = target_02074314((*(int *)(target_02221b20() + 0xe4)), 0);
    (*(int *)(target_02221b20() + 0xf4)) =
        SBServerGetIntValueA(server, str_dwc_pid, 0);
    (*(int *)(target_02221b20() + 0x24)) = target_020738a0(server);
    (*(unsigned short *)(target_02221b20() + 0xa4)) = target_020738a8(server);
    (*(int *)(target_02221b20() + 0x204)) =
        (*(int *)(target_02221b20() + 0xf4));
    length = 1;
  } else {
    if ((*(u8 *)(target_02221b20() + 0x15)) == 1)
      (*(int *)(target_02221b20() + 0xf4)) = id;
    (*(int *)(target_02221b20() + 0x204)) = id;
    data[1] = (*(int *)(target_02221b20() + 0x1c));
    data[2] = (*(unsigned short *)(target_02221b20() + 0x1a));
    length = 3;
  }
  (*(int *)(target_02221b20() + 0x1c8)) = 6000;
  (*(u64 *)(target_02221b20() + 0x1cc)) = OS_GetTick();
  (*(int *)(target_02221b20() + 0x1bc)) = 0;
  int command = (*(int *)(target_02221b20() + 0x208)) ? 11 : 1;
  data[0] = (*(u8 *)(target_02221b20() + 0x15));
  return DWCi_SendMatchCommand(command, id, (*(int *)(target_02221b20() + 0x24)),
                         (*(unsigned short *)(target_02221b20() + 0xa4)), data,
                         length);
}
