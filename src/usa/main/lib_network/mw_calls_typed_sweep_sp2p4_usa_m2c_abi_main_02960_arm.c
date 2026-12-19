/* GameSpy sake: the answer with a random record; SOCL: start-up. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiGetRandomRecordProcessSoapResponse main_02078040_usa_m2c_abi_sweep_sp2p4_natural
#define SOCL_Startup main_020781d8_usa_m2c_abi_sweep_sp2p4_natural
#define gSoclConfigPtr target_020c7904
#define KeepVersionText target_02000b98
#define gsifree target_0205122c
#define sakeiReadOutputRecords target_020775b4
#define SOCLi_StartupSOCL target_02078214
#define SOCLi_StartupCPS target_02078254
/* NAMES END */
#include "wwdiy/net_stack.h"

int KeepVersionText();
int gsifree();
extern int sakeiReadOutputRecords();
extern SoclConfig *gSoclConfigPtr;
int SOCLi_StartupSOCL();
void SOCLi_StartupCPS();

/* Address of the library's version text, which must stay in the ROM. */
#define SOCL_VERSION_TEXT 0x02000BC0

/* Keeps the first record of the answer as the output, NULL if there is none,
 * and frees the array around it. */
int sakeiGetRandomRecordProcessSoapResponse(SakeRequest *request) {
    SakeField **records;
    int recordCount;
    SakeRandomRecordOutput *output;
    int result;
    SakeGetRandomRecordInput *input;

    input = (SakeGetRandomRecordInput *)request->input;
    output = (SakeRandomRecordOutput *)request->output;
    result = sakeiReadOutputRecords(request, &records, &recordCount, input->fieldCount, input->fieldNames);
    if (result == SAKE_RESULT_SUCCESS) {
        if ((records != NULL) && (recordCount > 0)) {
            output->record = *records;
        } else {
            output->record = NULL;
        }
    }
    gsifree(records);
    return result;
}

/* Starts the TCP/IP stack and the sockets; a second call does nothing. */
int SOCL_Startup(SoclConfig *config) {
    KeepVersionText(SOCL_VERSION_TEXT);
    if (gSoclConfigPtr != NULL) {
        return 0;
    }
    gSoclConfigPtr = config;
    SOCLi_StartupCPS();
    return SOCLi_StartupSOCL();
}
