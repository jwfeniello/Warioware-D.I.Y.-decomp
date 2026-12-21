/* Small setters, probably all void: the returned address is only what the
 * compiler left in the register. (Built without the project's headers.) */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct { u32 unused[2]; volatile u32 step; } WdsScan;
typedef struct { volatile u32 release, alloc; } MemFunc;
typedef struct { u32 unused[3]; volatile u32 control; volatile u32 persCallbackLevel; } FriendState;

extern WdsScan gWdsScan;
extern MemFunc gMemFunc;
extern FriendState gFriendState;

/* WM's callbacks for DWC_AC_ProcessGetWDSInfo: each enters the next step. */
u32 WDS_Initialize_CB(void)
{
    gWdsScan.step = 2;
    return (u32)&gWdsScan;
}

u32 WDS_StartScan_CB(void)
{
    gWdsScan.step = 4;
    return (u32)&gWdsScan;
}

u32 WDS_EndScan_CB(void)
{
    gWdsScan.step = 7;
    return (u32)&gWdsScan;
}

u32 WDS_End_CB(void)
{
    gWdsScan.step = 9;
    return (u32)&gWdsScan;
}

u32 WDS_Error_End_CB(void)
{
    gWdsScan.step = 11;
    return (u32)&gWdsScan;
}

/* The game's allocator and release function for all of DWC. */
void DWC_SetMemFunc(u32 alloc, u32 release)
{
    gMemFunc.alloc = alloc;
    gMemFunc.release = release;
}

u32 DWCi_ShutdownFriend(void)
{
    gFriendState.control = 0;
    return (u32)&gFriendState;
}

/* Around the callback that the statistics connection calls when it closes. */
u32 DWCi_BeginCloseStatsConnection(void)
{
    gFriendState.persCallbackLevel = 1;
    return (u32)&gFriendState;
}

u32 DWCi_EndCloseStatsConnection(void)
{
    gFriendState.persCallbackLevel = 0;
    return (u32)&gFriendState;
}

extern u8 gDwcUtilMain[];

/* Asks the Wi-Fi settings screens (dwcutilui) to end. */
u32 DWCi_EndUtility(void)
{
    *(volatile u8 *)&gDwcUtilMain[1] = 1;
    return (u32)gDwcUtilMain;
}
