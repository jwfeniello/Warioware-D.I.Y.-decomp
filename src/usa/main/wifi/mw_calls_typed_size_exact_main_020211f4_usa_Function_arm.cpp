/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunWfcSetupUtility main_020211f4_usa_Function
#define TransferAssertFailed target_02020b8c
#define AllocWorkerBufferAligned target_020261ac
#define CallWorkerFreeCallback target_0202621c
#define gWfcUtilityLanguages target_020b79d0
#define gWfcUtilityParams target_020b79ec
#define CopyTransferConfig target_02022510
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
#include "wwdiy/transfer_worker.h"

#define DWC_LANGUAGE_COUNT 7           /* DWC_LANGUAGE_JAPANESE..DWC_LANGUAGE_HANGUL */
#define UTILITY_REGION_COUNT 4         /* USA, EUR, JPN, common */
#define DWC_AUTH_RELEASE 2             /* DWC_CONNECTINET_AUTH_RELEASE */

/* 0x020b79d0: the DWC language for each language index (0-6 map to 0-6). */
struct UtilityLanguages { int v[DWC_LANGUAGE_COUNT]; };
/* 0x020b79ec: DWC_StartUtility's param per region, [0] start at the top
 * menu, [1] at the connection settings: {0,1} {0,1} {0x10,0x11} {0,1}
 * (DWC_UTILITY_TOP_MENU_FOR_* / DWC_UTILITY_SETTING_FOR_*). */
struct UtilityParams { int v[UTILITY_REGION_COUNT][2]; };
extern "C" const UtilityLanguages gWfcUtilityLanguages;
extern "C" const UtilityParams gWfcUtilityParams;
extern "C" void TransferAssertFailed(int);
extern "C" void CopyTransferConfig(TransferConfig *, const TransferConfig *);
extern "C" void *AllocWorkerBufferAligned(TransferWorker *, u32);
extern "C" void CallWorkerFreeCallback(TransferWorker *, void *);
extern "C" void target_02244cb0(void *);
extern "C" void target_02215d88(int);
extern "C" void target_0222d96c(void *, int, int);

/* Runs the Nintendo Wi-Fi Connection setup utility. Takes the settings,
 * runs ov030 0x02244cb0 (probably DWC_Init) on a 0x700-byte work buffer,
 * sets the auth server type (ov030 0x02215d88(2), probably
 * DWC_SetAuthServer(DWC_CONNECTINET_AUTH_RELEASE)), then runs ov030
 * 0x0222d96c (probably DWC_StartUtility) on a 0x40000-byte work buffer
 * with the DWC language of `language` and the start parameter of `region`
 * and `atSettings` (0 top menu, 1 connection settings). Stops
 * (TransferAssertFailed does not return) on an initialized worker or an index
 * out of range. The name "RunWfcSetupUtility" is probably wrong. */
extern "C" void RunWfcSetupUtility(TransferWorker *worker, const TransferConfig *config,
                                      int language, int region, int atSettings)
{
    if (worker->initialized != 0) TransferAssertFailed(0x412);
    CopyTransferConfig(&worker->config, config);
    void *work = AllocWorkerBufferAligned(worker, TRANSFER_DWC_INIT_WORK_SIZE);
    target_02244cb0(work);
    if (work != 0) CallWorkerFreeCallback(worker, work);
    work = AllocWorkerBufferAligned(worker, TRANSFER_DWC_UTILITY_WORK_SIZE);
    target_02215d88(DWC_AUTH_RELEASE);
    UtilityLanguages languages = gWfcUtilityLanguages;
    if (language < 0 || language >= DWC_LANGUAGE_COUNT) TransferAssertFailed(0x435);
    int dwcLanguage = languages.v[language];
    UtilityParams params = gWfcUtilityParams;
    if (atSettings < 0 || atSettings >= 2) TransferAssertFailed(0x450);
    if (region < 0 || region >= UTILITY_REGION_COUNT) TransferAssertFailed(0x451);
    target_0222d96c(work, dwcLanguage, params.v[region][atSettings]);
    if (work != 0) CallWorkerFreeCallback(worker, work);
}
