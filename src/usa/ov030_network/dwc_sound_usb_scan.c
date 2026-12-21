#include "wwdiy/dwc_move.h"

void DWCi_SNDlSetVolume(int volume)
{
    NNS_SndPlayerSetVolume(&gDwcUtilSound->handle, volume);
}

void DWCi_SNDlSetPitch(int tracks, int pitch)
{
    NNS_SndPlayerSetTrackPitch(&gDwcUtilSound->handle, tracks, pitch);
}

void DWCi_SNDlStop(void)
{
    NNS_SndPlayerStopSeq(&gDwcUtilSound->handle, 0);
}

/* Loads the utility's sounds and sets the 32 sequence players up: full
 * volume, one sequence each. */
void DWCi_SNDlInit(void)
{
    u32 size;
    int player;

    gDwcUtilSound = DWCi_HEAPlAllocEx(sizeof(UtilSound), 4);
    gDwcUtilSound->data = DWCi_ARClReadEx(str_sound_sound_data_sdat_l, &size, 32);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(gDwcUtilSound, gDwcUtilSound->data);
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit(&gDwcUtilSound->handle);
    player = 0;
    do {
        NNS_SndPlayerSetPlayerVolume(player, 127);
        NNS_SndPlayerSetPlayableSeqCount(player, 1);
        NNS_SndPlayerSetAllocatableChannel(player, 0);
        player += 1;
    } while (player < 32);
    gDwcUtilSound->task = DWCi_TSKlForm(TASKS_MAIN, DWCUtilSound_UpdateTask, 0, 200);
}

/* Plays one of the utility's sound effects. */
void DWCi_SNDlPlay(int sound)
{
    NNS_SndArcPlayerStartSeqArc(&gDwcUtilSound->handle, 0, sound);
}

/* Starts one scan for the Nintendo Wi-Fi USB Connector. */
int usbap_startScan(void)
{
    if (WM_StartScanEx(usbap_cbWm, gDwcUtilUsbAp->param) == WM_ERRCODE_OPERATING) {
        return 1;
    }
    return 0;
}
