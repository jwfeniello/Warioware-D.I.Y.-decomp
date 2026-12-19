/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapGlobalCallback main_0208d75c_usa_m2c
#define NNS_SndArcLoadGroup main_0208dea0_usa_m2c
#define CallWithZeroArg_0208de00 main_0208de00_usa_m2c
#define CreateHeapInRegion main_0208db34_usa_m2c
#define NNS_FndInitList target_02087690
#define NNS_FndDestroyFrmHeap target_020880d0
#define NNS_FndCreateFrmHeapEx target_02088098
#define InitHeap target_0208de10
#define NNSi_SndArcLoadGroup target_0208deb8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 NNS_FndInitList();
 NNS_FndDestroyFrmHeap();
extern void *target_021d38f0;
s32 NNS_FndCreateFrmHeapEx();
s32 InitHeap();
s32 NNSi_SndArcLoadGroup();

void * SwapGlobalCallback(void *arg0) {
    void *temp_r2;

    temp_r2 = target_021d38f0;
    target_021d38f0 = arg0;
    return temp_r2;
}

s32 NNS_SndArcLoadGroup(void) {
    if (NNSi_SndArcLoadGroup() == 0) {
        return 1;
    }
    return 0;
}

void CallWithZeroArg_0208de00(s32 arg0) {
    NNS_FndInitList(arg0, 0);
}

u32 CreateHeapInRegion(s32 arg0, s32 arg1) {
    s32 temp_r0_2;
    u32 temp_r0;
    u32 temp_r1;
    u32 temp_r5;

    temp_r0 = arg0 + arg1;
    temp_r5 = (arg0 + 3) & ~3;
    if (temp_r5 > temp_r0) {
        return 0U;
    }
    temp_r1 = temp_r0 - temp_r5;
    if (temp_r1 < 0x10U) {
        return 0U;
    }
    temp_r0_2 = NNS_FndCreateFrmHeapEx(temp_r5 + 0x10, temp_r1 - 0x10, 0);
    if (temp_r0_2 == 0) {
        return 0U;
    }
    if (InitHeap(temp_r5, temp_r0_2) != 0) {
        return temp_r5;
    }
    NNS_FndDestroyFrmHeap(temp_r0_2);
    return 0U;
}

