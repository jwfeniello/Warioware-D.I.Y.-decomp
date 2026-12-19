/* GameSpy sake: reading records out of the answers. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiSearchForRecordsProcessSoapResponse main_02077d50_usa_m2c_sweep_sp2p4_byte
#define sakeiGetMyRecordsProcessSoapResponse main_02077e28_usa_m2c_sweep_sp2p4_byte
#define sakeiGetSpecificRecordsProcessSoapResponse main_02077f30_usa_m2c_sweep_sp2p4_byte
#define sakeiReadOutputRecords target_020775b4
/* NAMES END */
#include "wwdiy/net_stack.h"

int sakeiReadOutputRecords();

/* Read the records of the answer into the request's output. */
void sakeiSearchForRecordsProcessSoapResponse(SakeRequest *request) {
    SakeRecordsOutput *output;
    SakeSearchForRecordsInput *input;

    input = (SakeSearchForRecordsInput *)request->input;
    output = (SakeRecordsOutput *)request->output;
    sakeiReadOutputRecords(request, &output->records, output, input->fieldCount, input->fieldNames);
}

void sakeiGetMyRecordsProcessSoapResponse(SakeRequest *request) {
    SakeRecordsOutput *output;
    SakeGetMyRecordsInput *input;

    input = (SakeGetMyRecordsInput *)request->input;
    output = (SakeRecordsOutput *)request->output;
    sakeiReadOutputRecords(request, &output->records, output, input->fieldCount, input->fieldNames);
}

void sakeiGetSpecificRecordsProcessSoapResponse(SakeRequest *request) {
    SakeRecordsOutput *output;
    SakeGetSpecificRecordsInput *input;

    input = (SakeGetSpecificRecordsInput *)request->input;
    output = (SakeRecordsOutput *)request->output;
    sakeiReadOutputRecords(request, &output->records, output, input->fieldCount, input->fieldNames);
}
