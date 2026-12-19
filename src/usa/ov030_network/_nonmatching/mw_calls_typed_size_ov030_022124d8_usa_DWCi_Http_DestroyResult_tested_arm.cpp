/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_DestroyResult ov030_022124d8_usa_DWCi_Http_DestroyResult
#define str_FREE_array_entry_i_label target_0224f6dc
#define str_FREE_array_entry_i_value target_0224f6f8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" const char str_FREE_array_entry_i_label[], str_FREE_array_entry_i_value[];

/* Frees the names and values of an answer. */
extern "C" void DWCi_Http_DestroyResult(HttpWork *http, HttpEntry *results, int count) {
  const char *valueLabel = str_FREE_array_entry_i_value, *nameLabel = str_FREE_array_entry_i_label;
  DwcFree release = http->param.release;
  for (int i = 0; i < count; i++) {
    if (results[i].name) {
      release(nameLabel, results[i].name, 0);
      results[i].name = 0;
    }
    if (results[i].value) {
      release(valueLabel, results[i].value, 0);
      results[i].value = 0;
    }
  }
}
