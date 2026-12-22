/* GameSpy sake: the answer with a random record; SOCL: start-up. */
#include "wwdiy/net_stack.h"
#include "wwdiy/decls/main_lib_network.h"

int KeepVersionText();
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
