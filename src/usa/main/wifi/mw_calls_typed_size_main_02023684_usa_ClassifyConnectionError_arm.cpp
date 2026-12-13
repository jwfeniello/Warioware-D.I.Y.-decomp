/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClassifyConnectionError main_02023684_usa_ClassifyConnectionError
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* Sorts the worker's DWC error code (negated, so 20000-80430) into the
 * group the game reacts to, probably the message it shows:
 *   1  20000-20999 except 20101/20108/20110, the 5200x-5230x ranges
 *      except their first four codes, 52300-52399, 53000-53299
 *   2  20101 and 23000-23999          3  20108
 *   4  20110                          5  51200-51299
 *   6  50000-50099                    7  51000-51099, 51100-51199 except
 *      51103, 51300-51399
 *   8  51103                          9  52000-52003, 52100-52103,
 *      52200-52203
 *   10 80430
 *   14 any other code when the error type is DWC_ETYPE_FATAL
 *   13 31000-31999, 12 anything else.
 * The range tests keep the matched code's order and form. */
extern "C" int ClassifyConnectionError(TransferWorker *worker) {
  int reason;
  int code;
  int result;
  code = -worker->errorCode;
  reason = worker->errorType;
  result = 1;
  if (((code >= 20000 && code <= 20999) && code != 20101 && code != 20108 &&
       code != 20110) ||
      ((code >= 52000 && code <= 52099) && !(code >= 52000 && code <= 52003)) ||
      ((code >= 52100 && code <= 52199) && !(code >= 52100 && code <= 52103)) ||
      ((code >= 52200 && code <= 52299) && !(code >= 52200 && code <= 52203)) ||
      ((code >= 52300 && code <= 52399)) ||
      ((code >= 53000 && code <= 53099)) ||
      ((code >= 53100 && code <= 53199)) || ((code >= 53200 && code <= 53299)))
    goto done;
  result = 2;
  if ((code == 20101) || ((code >= 23000 && code <= 23999)))
    goto done;
  result = 3;
  if ((code == 20108))
    goto done;
  result = 4;
  if ((code == 20110))
    goto done;
  result = 5;
  if (((code >= 51200 && code <= 51299)))
    goto done;
  result = 6;
  if (((code >= 50000 && code <= 50099)))
    goto done;
  result = 7;
  if (((code >= 51000 && code <= 51099)) ||
      ((code >= 51100 && code <= 51199) && code != 51103) ||
      ((code >= 51300 && code <= 51399)))
    goto done;
  result = 8;
  if ((code == 51103))
    goto done;
  result = 9;
  if (((code >= 52000 && code <= 52003)) ||
      ((code >= 52100 && code <= 52103)) || ((code >= 52200 && code <= 52203)))
    goto done;
  result = 10;
  if ((code == 80430))
    goto done;
  if (reason == TRANSFER_DWC_ETYPE_FATAL)
    return 14;
  result = 12;
  if ((code >= 31000 && code <= 31999))
    result = 13;
done:
  return result;
}
