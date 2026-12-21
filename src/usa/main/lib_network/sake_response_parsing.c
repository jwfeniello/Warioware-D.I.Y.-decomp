/* GameSpy sake: reading records out of the answers. */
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
