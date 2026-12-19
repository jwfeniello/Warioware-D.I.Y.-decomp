/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define usbap_startScan ov030_0223df34_usa_m2c_register
#define ShutdownSoundSystem target_0208beb4
#define NNS_SndPlayerSetPlayerVolume target_0208c14c
#define NNS_SndPlayerSetPlayableSeqCount target_0208c164
#define NNS_SndPlayerSetAllocatableChannel target_0208c184
#define NNS_SndPlayerStopSeq target_0208c230
#define NNS_SndHandleInit target_0208c33c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define NNS_SndArcInitOnMemory target_0208d698
#define NNS_SndArcPlayerSetup target_0208e894
#define NNS_SndArcPlayerStartSeqArc target_0208e978
#define DWCi_TSKlForm target_02244b80
#define str_sound_sound_data_sdat_l target_02251748
#define WM_StartScanEx target_0209f354
#define DWCi_ARClReadEx target_02241f84
#define usbap_cbWm target_0223e064
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ShutdownSoundSystem();
 NNS_SndPlayerSetPlayerVolume();
 NNS_SndPlayerSetPlayableSeqCount();
 NNS_SndPlayerSetAllocatableChannel();
 NNS_SndPlayerStopSeq();
 NNS_SndHandleInit();
 NNS_SndPlayerSetVolume();
 NNS_SndPlayerSetTrackPitch();
 NNS_SndArcInitOnMemory();
 NNS_SndArcPlayerSetup();
 NNS_SndArcPlayerStartSeqArc();
 DWCi_TSKlForm();
extern M2C_UNK str_sound_sound_data_sdat_l;
extern u8 *target_022557ac;
extern u8 *target_022557b8;
s32 WM_StartScanEx();
s32 DWCi_ARClReadEx();
u8 * target_022438b4();
void target_0223d268();
void usbap_cbWm();

void ov030_0223d204_usa_m2c_register(M2C_UNK arg0) {
    NNS_SndPlayerSetVolume(target_022557ac + 0x94, arg0);
}

void ov030_0223d224_usa_m2c_register(M2C_UNK arg0, M2C_UNK arg1) {
    NNS_SndPlayerSetTrackPitch(target_022557ac + 0x94, arg0, arg1);
}

void ov030_0223d248_usa_m2c_register(void) {
    NNS_SndPlayerStopSeq(target_022557ac + 0x94, 0);
}

void ov030_0223d0e4_usa_m2c_register(void) {
    M2C_UNK sp0;
    s32 var_r7;
    s32 var_r6;
    s32 var_r5;
    s32 var_r4;

    target_022557ac = target_022438b4(0xA0, 4);
    M2C_FIELD(target_022557ac, s32 *, 0x98) = DWCi_ARClReadEx(&str_sound_sound_data_sdat_l, &sp0, 0x20);
    ShutdownSoundSystem();
    NNS_SndArcInitOnMemory(target_022557ac, M2C_FIELD(target_022557ac, s32 *, 0x98));
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit(target_022557ac + 0x94);
    var_r7 = 0;
    var_r6 = 0x7F;
    var_r5 = 1;
    var_r4 = 0;
    do {
        NNS_SndPlayerSetPlayerVolume(var_r7, 0x7F);
        NNS_SndPlayerSetPlayableSeqCount(var_r7, 1);
        NNS_SndPlayerSetAllocatableChannel(var_r7, 0);
        var_r7 += 1;
    } while (var_r7 < 0x20);
    M2C_FIELD(target_022557ac, s32 *, 0x9C) = DWCi_TSKlForm(0, target_0223d268, 0, 0xC8);
}

void ov030_0223d1e0_usa_m2c_register(M2C_UNK arg0) {
    NNS_SndArcPlayerStartSeqArc(target_022557ac + 0x94, 0, arg0);
}

s32 usbap_startScan(void) {
    if (WM_StartScanEx(usbap_cbWm, target_022557b8 + 0x1374) == 2) {
        return 1;
    }
    return 0;
}

