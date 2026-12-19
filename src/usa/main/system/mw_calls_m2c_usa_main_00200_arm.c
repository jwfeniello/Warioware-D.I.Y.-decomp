/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSoundGroupIntoHeap main_02005fb0_usa_m2c
#define WaitForDeviceWorkerThunk main_0200754c_usa_m2c
#define RunBackupRead main_02006c44_usa_m2c
#define ReadBackupChipId main_020075e0_usa_m2c
#define RunBackupWrite main_02006c18_usa_m2c
#define IsLidOrWorkerIdle main_02007558_usa_m2c
#define RunBackupClear main_02006c70_usa_m2c
#define SetMasterVolume main_0200620c_usa_m2c
#define gBackupDevice target_0219f920
#define GetSoundHeap target_02006248
#define GetCardNandId target_02003a88
#define ReadBackupData target_02006d1c
#define ClearBackupData target_02006f38
#define WriteBackupData target_020071f8
#define WaitForDeviceWorker target_02007580
#define RetryCardOperation target_020076b4
#define NNS_SndSetMasterVolume target_0208bf6c
#define NNS_SndHeapClear target_0208dbbc
#define NNS_SndArcLoadGroup target_0208dea0
/* NAMES END */
#include "wwdiy/system.h"

void GetCardNandId();
int GetSoundHeap();
void ReadBackupData();
void ClearBackupData();
void WriteBackupData();
void WaitForDeviceWorker();
void RetryCardOperation();
void NNS_SndSetMasterVolume();
void NNS_SndHeapClear();
int NNS_SndArcLoadGroup();                          /* loads a group of the sound archive into a heap */
extern BackupDevice gBackupDevice;

/* gBackupDevice + 0x1000, where the fields after the worker's stack are; the
 * worker functions load this address itself. */
#define gBackupDeviceHigh target_021a0920
#define BACKUP_HIGH 0x1000
extern unsigned char gBackupDeviceHigh[];
#define gBackupBusy gBackupDeviceHigh[OFFSET_OF_BUSY - BACKUP_HIGH]
#define OFFSET_OF_BUSY 0x10D1          /* BackupDevice.busy */

/* A request of the backup worker thread. */
typedef struct BackupRequest {
    void *buffer;
    unsigned int offset;               /* 0x4 in the save area */
    unsigned int size;                 /* 0x8 bytes */
} BackupRequest;

/* Empties sound heap `heap` (0 the main heap, 1 and 2 the 100 KB ones) and
 * loads sound group `group` of the archive into it. Returns whether that
 * worked. */
int LoadSoundGroupIntoHeap(SoundSystem *sound, int heap, int group) {
    /* The call passes its arguments on in the registers they came in. */
    if (GetSoundHeap() == 0) {
        return 0;
    }
    RetryCardOperation(&gBackupDevice);
    GetSoundHeap(sound, heap);
    NNS_SndHeapClear();                /* the heap just returned */
    if (NNS_SndArcLoadGroup(group, GetSoundHeap(sound, heap)) != 0) {
        return 1;
    }
    return 0;
}

/* Waits until the backup worker thread is done (with the device passed). */
void WaitForDeviceWorkerThunk(void) {
    WaitForDeviceWorker();
}

/* The worker thread's body for a read from the save chip. */
void RunBackupRead(BackupRequest *request) {
    ReadBackupData(&gBackupDevice, request->offset, request->buffer, request->size);
    gBackupBusy = 0;
}

/* Copies the 16-byte ID of the card's save chip; nothing without a working
 * chip. It goes into the header of every creation (deviceId). */
void ReadBackupChipId(BackupDevice *device, unsigned int *id) {
    if (device->ready == 0) {
        return;
    }
    GetCardNandId(id);
}

/* The worker thread's body for a write. */
void RunBackupWrite(BackupRequest *request) {
    WriteBackupData(&gBackupDevice, request->offset, request->buffer, request->size);
    gBackupBusy = 0;
}

/* Whether no request is running on the worker thread. */
int IsLidOrWorkerIdle(BackupDevice *device) {
    if (device->ready == 0) {
        return 1;
    }
    if (device->busy == 0) {
        return 1;
    }
    return 0;
}

/* The worker thread's body for filling a part of the chip with zeros. */
void RunBackupClear(BackupRequest *request) {
    ClearBackupData(&gBackupDevice, request->offset, request->size);
    gBackupBusy = 0;
}

/* Sets the master volume, 0-127, and remembers it unless `remember` is 0. */
void SetMasterVolume(SoundSystem *sound, int volume, int remember) {
    if (volume < 0) {
        return;
    }
    if (volume > SOUND_MAX_VOLUME) {
        return;
    }
    if (remember != 0) {
        sound->restoredMasterVolume = volume;
    }
    NNS_SndSetMasterVolume(volume);
}
