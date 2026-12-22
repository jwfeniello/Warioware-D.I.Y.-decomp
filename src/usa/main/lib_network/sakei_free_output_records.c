/* GameSpy sake: freeing records. */
#include "wwdiy/net_stack.h"
#include "wwdiy/decls/main_lib_network.h"


/* Frees records: first the values that own memory, then each record's field
 * array, then the array of records. */
void sakeiFreeOutputRecords(int fieldCount, int recordCount, SakeField **records) {
    int i;
    int j;
    void *value;

    if (records == NULL) {
        return;
    }
    i = 0;
    if (recordCount > 0) {
        do {
            j = 0;
            if (fieldCount > 0) {
                do {
                    if (records[i][j].type == SAKE_FIELD_BINARY_DATA) {
                        value = records[i][j].value;
                        if (value != NULL) {
                            gsifree(value);
                        }
                    }
                    if (records[i][j].type == SAKE_FIELD_UNICODE_STRING) {
                        gsifree(records[i][j].value);
                    }
                    j += 1;
                } while (j < fieldCount);
            }
            gsifree(records[i]);
            i += 1;
        } while (i < recordCount);
    }
    gsifree(records);
}
