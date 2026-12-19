/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WmGetSharedDataAddress main_020a07dc_usa_call
#define WM_StartKeySharing main_020a080c_usa_call
#define WM_SetWEPKey main_020a0834_usa_call
#define WM_SetLifeTime main_020a0a2c_usa_call
#define WM_MeasureChannel main_020a0a8c_usa_call
#define MB_CommSetParentStateCallback main_020a0b04_usa_call
#define MB_CommGetChildUser main_020a0b2c_usa_call
#define MBi_CommParentSendMsg main_020a1788_usa_call
#define MBi_BlockHeaderEnd main_020a2bc4_usa_call
#define MBi_SetMPData main_020a4fbc_usa_call
#define MBi_EndTaskThread main_020a5620_usa_call
#define CTRDGi_ChangeLatestAccessCycle main_020a5b00_usa_body
#define CTRDGi_UnlockByProcessor main_020a5bd8_usa_call
#define CTRDG_Enable main_020a5c4c_usa_call
#define CTRDGi_InitTaskThread main_020a5fec_usa_call
#define MATH_CountPopulation main_020a617c_usa_body
#define MATH_CalcCRC32 main_020a6388_usa_call
#define string_put_char main_020a6f78_usa_body
#define abs main_020a7c48_usa_body
#define labs main_020a7c54_usa_call
#define __convert_from_newlines main_020a7c60_usa_call
#define __convert_to_newlines main_020a7c64_usa_call
#define __prep_buffer main_020a7c68_usa_body
#define OS_RestoreInterrupts target_02094b80
#define gMBParentWork target_021dd62c
#define OS_DisableInterrupts target_02094b6c
#define WMi_SetCallbackTable target_0209e060
#define WMi_SendCommand target_0209e0d0
#define WMi_CheckIdle target_0209e218
#define CTRDGi_InitTaskInfo target_020a6078
#define gCtrdgTaskWork target_021dd848
#define OS_UnLockCartridge target_02092b24
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define DC_StoreRange target_02093e0c
#define DC_FlushRange target_02093e28
#define DC_WaitWriteBufferEmpty target_02093e4c
#define OS_SetDPermissionsForProtectionRegion target_02094310
#define MI_CpuCopy8 target_020956d8
#define WMi_SendCommandDirect target_0209e17c
#define WMi_GetSystemWork target_0209e1ec
#define WMi_CheckStateEx target_0209e260
#define WM_SetMPDataToPortEx target_0209f914
#define WM_StartDataSharing target_0209fc8c
#define IsChildAidValid target_020a1eac
#define MBi_SendMP target_020a5008
#define MBi_CheckWmErrcode target_020a5190
#define MBi_IsTaskAvailable target_020a5474
#define MBi_SetTask target_020a54bc
#define MBi_MakeParentSendBuffer target_020a56fc
#define CTRDG_IsOptionCartridge target_020a59b4
#define CTRDGi_TaskThread target_020a608c
#define MATHi_CRC32UpdateRev target_020a62fc
#define gMBTaskWork target_021dd660
#define gCtrdgEnabled target_021dd678
#define gCtrdgTaskInfo target_021dd84c
#define gExitWork target_021ddc70
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define MBi_BlockHeaderEnd_call target_020a2bc4
#define MATH_CountPopulation_call target_020a617c

extern void OS_UnLockCartridge(u16 lockId);
extern void OS_CreateThread(OSThread *thread, void (*function)(void *), void *arg, void *stack, u32 stackSize,
                            u32 priority);
extern void OS_WakeupThreadDirect(OSThread *thread);
extern void DC_StoreRange(const void *start, u32 size);
extern void DC_FlushRange(void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern void OS_SetDPermissionsForProtectionRegion(u32 mask, u32 access);
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void MI_CpuCopy8(const void *source, void *destination, u32 size);
extern void WMi_SetCallbackTable(int api, void (*callback)());
extern int WMi_SendCommand(int api, int argumentCount, ...);
extern int WMi_SendCommandDirect(void *command, u32 size);
extern void *WMi_GetSystemWork(void);
extern int WMi_CheckIdle(void);
extern int WMi_CheckStateEx(int stateCount, ...);
extern int WM_SetMPDataToPortEx(void (*callback)(), void *arg, const void *data, int size, u16 children, u16 port,
                                u16 priority);
extern int WM_StartDataSharing(void *info, u16 port, u16 children, u16 size, BOOL doubleMode);
extern BOOL IsChildAidValid(u16 child);
extern int MBi_SendMP(void *buffer, int size, int children);
extern void MBi_CheckWmErrcode(int api, int result);
extern BOOL MBi_IsTaskAvailable(void);
extern void MBi_SetTask(void *task, void *function, void (*callback)(), u32 priority);
extern void MBi_MakeParentSendBuffer(u8 *header, void *buffer);
extern BOOL CTRDG_IsOptionCartridge(void);
extern void CTRDGi_InitTaskInfo(void *task);
extern void CTRDGi_TaskThread(void *work);
extern void MATHi_CRC32UpdateRev(const u32 *table, u32 *sum, const u8 *data, u32 size);

/* ---- wm ---- */

typedef struct WMDataSharingInfo {
    u8 unused000[0x810];
    u16 dataLength;                /* 0x810 bytes per system */
} WMDataSharingInfo;
NITRO_FIELD(WMDataSharingInfo, dataLength, 0x810);

u32 MATH_CountPopulation_call(u32 bits);

/* Data sharing: the part of `received` that system `aid` sent. The parts of
 * the systems in `systems` follow each other. */
u8 *WmGetSharedDataAddress(WMDataSharingInfo *info, u32 systems, u8 *received, u8 aid) {
    return received + info->dataLength * MATH_CountPopulation_call(systems & ((1 << aid) - 1));
}

/* Data sharing with two bytes per system: the buttons. */
int WM_StartKeySharing(void *info, u16 port) {
    return WM_StartDataSharing(info, port, 0xFFFF, 2, TRUE);
}

#define WM_WEPKEY_SIZE 80

/* Sets the encryption of the connection, `mode` 0 for none. */
int WM_SetWEPKey(void (*callback)(), u32 mode, const void *key) {
    int result = WMi_CheckIdle();

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (mode > 3) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (mode != 0) {
        if (key == NULL) {
            return WM_ERRCODE_INVALID_PARAM;
        }
        DC_StoreRange(key, WM_WEPKEY_SIZE);
    }
    WMi_SetCallbackTable(WM_APIID_SET_WEPKEY, callback);
    result = WMi_SendCommand(WM_APIID_SET_WEPKEY, 2, mode, key);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* How long the wireless hardware keeps its table entries, frames and silent
 * partners, probably in tenths of a second. */
int WM_SetLifeTime(void (*callback)(), int tables, int camEntries, int frames, u16 mp) {
    int result = WMi_CheckIdle();

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_SET_LIFETIME, callback);
    result = WMi_SendCommand(WM_APIID_SET_LIFETIME, 4, tables, camEntries, frames, mp);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* Measures how busy a wireless channel is. The buffer is one word longer than
 * the five values sent. */
int WM_MeasureChannel(void (*callback)(), u16 mode, u16 threshold, u16 channel, u16 time) {
    u16 command[6];
    int result;

    WMi_GetSystemWork();
    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WMi_SetCallbackTable(WM_APIID_MEASURE_CHANNEL, callback);
    command[0] = WM_APIID_MEASURE_CHANNEL;
    command[1] = mode;
    command[2] = threshold;
    command[3] = channel;
    command[4] = time;
    result = WMi_SendCommandDirect(command, 10);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    return WM_ERRCODE_OPERATING;
}

/* ---- mb: download play, the side that gives a program away ---- */

extern MBParentWork *gMBParentWork;
extern struct MBTaskWork *gMBTaskWork;

/* Sets the function that hears what each child does. */
void MB_CommSetParentStateCallback(void (*callback)()) {
    u32 state = OS_DisableInterrupts();

    gMBParentWork->stateCallback = callback;
    OS_RestoreInterrupts(state);
}

/* Name and colour of a child, in a buffer that the next call uses again; NULL
 * without such a child. */
MBUserInfo *MB_CommGetChildUser(u16 child) {
    u32 state = OS_DisableInterrupts();

    if (gMBParentWork != NULL && IsChildAidValid(child)) {
        MI_CpuCopy8(&gMBParentWork->childUsers[child - 1], &gMBParentWork->childUserCopy, sizeof(MBUserInfo));
        OS_RestoreInterrupts(state);
        return &gMBParentWork->childUserCopy;
    }
    OS_RestoreInterrupts(state);
    return NULL;
}

int MBi_BlockHeaderEnd_call(int size, int children, void *buffer);

#define MB_PARENT_HEADER_SIZE 6

/* Sends a message without data to the children in `children`. */
int MBi_CommParentSendMsg(u8 type, int children) {
    u8 header[8];
    MBParentWork *work = gMBParentWork;

    header[0] = type;
    MBi_MakeParentSendBuffer(header, work);
    return MBi_BlockHeaderEnd_call(MB_PARENT_HEADER_SIZE, children, gMBParentWork);
}

/* Sends a finished block; the wireless hardware reads it from memory. */
int MBi_BlockHeaderEnd(int size, int children, void *buffer) {
    DC_FlushRange(buffer, (size + 31) & ~31);
    DC_WaitWriteBufferEmpty();
    return MBi_SendMP(buffer, size, children);
}

#define WM_PORT_BT 1
#define WM_PRIORITY_LOW 3

/* Hands data to the wireless manager. The fourth argument is not used. */
int MBi_SetMPData(void (*callback)(), const void *data, int size, int unused, u16 children) {
    int result = WM_SetMPDataToPortEx(callback, NULL, data, size, children, WM_PORT_BT, WM_PRIORITY_LOW);

    MBi_CheckWmErrcode(WM_APIID_SET_MP_DATA, result);
    return result;
}

typedef struct MBTaskWork {
    u8 unused00[0xC4];
    u8 endTask[0x18];              /* 0xC4 the job that ends the thread */
} MBTaskWork;

/* Lets the file thread end after the jobs it still has; then `callback` runs. */
void MBi_EndTaskThread(void (*callback)()) {
    u32 state = OS_DisableInterrupts();

    if (MBi_IsTaskAvailable()) {
        MBi_SetTask(gMBTaskWork->endTask, NULL, callback, 0);
    }
    OS_RestoreInterrupts(state);
}

/* ---- ctrdg: slot 2 ---- */

#define REG_EXMEMCNT REG16(0x04000204)
#define EXMEM_ROM_FIRST 0xC        /* wait states of the first access */
#define EXMEM_ROM_SECOND 0x10      /* and of the following ones */

typedef struct CTRDGRomCycle {
    u32 first;                     /* 0x00 */
    u32 second;                    /* 0x04 */
} CTRDGRomCycle;

/* Sets the slowest access to slot 2, so that any cartridge can be read, and
 * keeps the old setting for CTRDGi_RestoreAccessCycle. */
void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *previous) {
    previous->first = (REG_EXMEMCNT & EXMEM_ROM_FIRST) >> 2;
    previous->second = (REG_EXMEMCNT & EXMEM_ROM_SECOND) >> 4;
    REG_EXMEMCNT = REG_EXMEMCNT & ~EXMEM_ROM_FIRST | EXMEM_ROM_FIRST;
    REG_EXMEMCNT = REG_EXMEMCNT & ~EXMEM_ROM_SECOND;
}

typedef struct CTRDGLockInfo {
    BOOL alreadyLocked;            /* 0x00 this CPU had the slot before */
    u32 state;                     /* 0x04 of the interrupts */
} CTRDGLockInfo;

/* Undoes CTRDGi_LockByProcessor. */
void CTRDGi_UnlockByProcessor(u16 lockId, CTRDGLockInfo *info) {
    if (!info->alreadyLocked) {
        OS_UnLockCartridge(lockId);
    }
    OS_RestoreInterrupts(info->state);
}

extern BOOL gCtrdgEnabled;

#define PROTECTION_REGION3_MASK 0xF000
#define PROTECTION_REGION3_READ_WRITE 0x1000
#define PROTECTION_REGION3_READ_ONLY 0x5000

/* Allows or forbids the program to use slot 2. Unless an option pack is in
 * it, its memory is write protected while it is forbidden. */
void CTRDG_Enable(BOOL enable) {
    u32 state = OS_DisableInterrupts();
    u32 access;

    gCtrdgEnabled = enable;
    if (!CTRDG_IsOptionCartridge()) {
        if (enable) {
            access = PROTECTION_REGION3_READ_WRITE;
        } else {
            access = PROTECTION_REGION3_READ_ONLY;
        }
        OS_SetDPermissionsForProtectionRegion(PROTECTION_REGION3_MASK, access);
    }
    OS_RestoreInterrupts(state);
}

typedef struct CTRDGTaskWork {
    OSThread thread;               /* 0x00 */
    void *jobs;                    /* 0xC0 */
    u8 endTask[0x24];              /* 0xC4 */
} CTRDGTaskWork;

extern CTRDGTaskWork *gCtrdgTaskWork;
extern u8 gCtrdgTaskInfo[];
extern u8 gExitWork[];             /* the thread's stack ends in front of it */

#define CTRDG_THREAD_STACK_SIZE 1024
#define CTRDG_THREAD_PRIORITY 20

/* Starts the thread that reads and writes slot 2 in the background. */
void CTRDGi_InitTaskThread(CTRDGTaskWork *work) {
    u32 state = OS_DisableInterrupts();

    if (gCtrdgTaskWork == NULL) {
        gCtrdgTaskWork = work;
        CTRDGi_InitTaskInfo(work->endTask);
        CTRDGi_InitTaskInfo(gCtrdgTaskInfo);
        work->jobs = NULL;
        OS_CreateThread(&work->thread, CTRDGi_TaskThread, work, gExitWork, CTRDG_THREAD_STACK_SIZE,
                        CTRDG_THREAD_PRIORITY);
        OS_WakeupThreadDirect(&work->thread);
    }
    OS_RestoreInterrupts(state);
}

/* ---- math and std ---- */

/* Number of bits that are set: adds up pairs of bits, then groups of 4, 8, 16
 * and 32. */
u32 MATH_CountPopulation(u32 bits) {
    bits = bits - (0x55555555 & (bits >> 1));
    bits = (bits & 0x33333333) + (0x33333333 & (bits >> 2));
    bits = (bits + (bits >> 4)) & 0x0F0F0F0F;
    bits = bits + (bits >> 8);
    return (bits + (bits >> 16)) & 0xFF;
}

/* The CRC-32 of zlib. */
u32 MATH_CalcCRC32(const u32 *table, const u8 *data, u32 size) {
    u32 sum = 0xFFFFFFFF;

    MATHi_CRC32UpdateRev(table, &sum, data, size);
    return ~sum;
}

/* Where formatted text goes. The position runs on when the space is used up,
 * so that the full length is known at the end. */
typedef struct StringTarget {
    u32 space;                     /* 0x00 */
    char *position;                /* 0x04 */
} StringTarget;

void string_put_char(StringTarget *target, char character) {
    if (target->space != 0) {
        *target->position = character;
        target->space--;
    }
    target->position++;
}

/* ---- C runtime ---- */

int abs(int value) {
    if (value < 0) {
        return -value;
    }
    return value;
}

long labs(long value) {
    if (value < 0) {
        return -value;
    }
    return value;
}

/* Line ends are the same in files and in memory on the DS. */

void __convert_from_newlines(void) {
}

void __convert_to_newlines(void) {
}

/* Starts an empty buffer for a file, aligned as the device wants it. */
void __prep_buffer(StdioFile *file) {
    file->bufferPosition = file->buffer;
    file->bufferLength = file->bufferSize;
    file->bufferLength -= file->position & file->bufferAlignment;
    file->bufferFilePosition = file->position;
}
