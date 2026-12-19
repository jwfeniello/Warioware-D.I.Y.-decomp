/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMeasureChannel ov030_02240564_usa_StartMeasureChannel
#define DWCi_MOV_WH_ChangeSysState target_0223fcd0
#define DWCi_MOV_WH_SetError target_0223fd4c
#define OS_GetMacAddress target_02094c8c
#define DWCi_MOV_WH_StateInMeasureChannel target_0224063c
/* NAMES END */
typedef unsigned char u8;
extern "C" unsigned target_027ffc3c;
extern "C" u8 target_022557c4[];
extern "C" void OS_GetMacAddress(void *), DWCi_MOV_WH_ChangeSysState(int), DWCi_MOV_WH_SetError(int);
extern "C" int DWCi_MOV_WH_StateInMeasureChannel(int);

extern "C" int StartMeasureChannel() {
    unsigned short address[3];
    OS_GetMacAddress(address);
    *(unsigned *)((*(u8 **)(target_022557c4 + 4)) + 0x58) =
        target_027ffc3c + address[0] + address[1] + address[2];
    *(unsigned *)((*(u8 **)(target_022557c4 + 4)) + 0x58) =
        *(unsigned *)((*(u8 **)(target_022557c4 + 4)) + 0x58) * 0x10dcd + 12345;
    *(unsigned short *)((*(u8 **)(target_022557c4 + 4)) + 0x5c) = 0;
    *(unsigned short *)((*(u8 **)(target_022557c4 + 4)) + 0x5e) = 101;
    DWCi_MOV_WH_ChangeSysState(3);
    int status = DWCi_MOV_WH_StateInMeasureChannel(1);
    if (status == 24) {
        DWCi_MOV_WH_SetError(24);
        DWCi_MOV_WH_ChangeSysState(9);
        return 0;
    }
    if (status == 2)
        return 1;
    DWCi_MOV_WH_SetError(status);
    DWCi_MOV_WH_ChangeSysState(9);
    return 0;
}
