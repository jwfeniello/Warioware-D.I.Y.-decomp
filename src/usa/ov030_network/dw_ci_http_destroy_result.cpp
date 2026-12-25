#include "wwdiy/dwc_core.h"

extern "C" const char str_FREE_array_entry_i_label[], str_FREE_array_entry_i_value[];

/* Frees the names and values of an answer. */
extern "C" void DWCi_Http_DestroyResult(HttpWork *http, HttpEntry *results, int count) {
    DwcFree release = http->param.release;
    int i = 0;

    if (count <= 0)
        return;
    const char *nameLabel = str_FREE_array_entry_i_label;
    const char *valueLabel = str_FREE_array_entry_i_value;
    do {
        if (results[i].name) {
            release(nameLabel, results[i].name, 0);
            results[i].name = 0;
        }
        if (results[i].value) {
            release(valueLabel, results[i].value, 0);
            results[i].value = 0;
        }
        i++;
    } while (i < count);
}
