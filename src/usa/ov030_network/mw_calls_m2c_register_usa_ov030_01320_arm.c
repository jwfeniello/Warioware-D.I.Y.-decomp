/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SNDlSetVolume ov030_0223d204_usa_m2c_register
#define DWCi_SNDlSetPitch ov030_0223d224_usa_m2c_register
#define DWCi_SNDlStop ov030_0223d248_usa_m2c_register
#define DWCi_SNDlInit ov030_0223d0e4_usa_m2c_register
#define DWCi_SNDlPlay ov030_0223d1e0_usa_m2c_register
#define usbap_startScan ov030_0223df34_usa_m2c_register
#define gDwcUtilSound target_022557ac
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define NNS_SndPlayerStopSeq target_0208c230
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_ARClReadEx target_02241f84
#define str_sound_sound_data_sdat_l target_02251748
#define NNS_SndInit target_0208beb4
#define NNS_SndArcInitOnMemory target_0208d698
#define NNS_SndArcPlayerSetup target_0208e894
#define NNS_SndHandleInit target_0208c33c
#define NNS_SndPlayerSetPlayerVolume target_0208c14c
#define NNS_SndPlayerSetPlayableSeqCount target_0208c164
#define NNS_SndPlayerSetAllocatableChannel target_0208c184
#define DWCi_TSKlForm target_02244b80
#define DWCUtilSound_UpdateTask target_0223d268
#define NNS_SndArcPlayerStartSeqArc target_0208e978
#define WM_StartScanEx target_0209f354
#define usbap_cbWm target_0223e064
#define gDwcUtilUsbAp target_022557b8
/* NAMES END */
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
