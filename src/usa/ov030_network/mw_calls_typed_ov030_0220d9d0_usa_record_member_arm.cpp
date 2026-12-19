/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetNotFoundInet ov030_0220d9d0_usa_record_member
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* The error code of an access point without internet: by the phase reached,
 * then by the return code of the connection test. The kind of access point
 * is taken off each. */
struct AcResult : AcControl {
  int GetError();
};

inline int AcResult::GetError() {
  int code;
  u32 type;

  type = this->fixedApType;
  if (type == 0) {
    type = this->endType;
  }
  if (this->endPhase < AC_PHASE_TEST_START) {
    if (this->endState == AC_RESULT_WRONG_KEY) {
      return -51100 - type;
    }
    if (this->endState == AC_RESULT_FULL) {
      return -51200 - type;
    }
    return -51300 - type;
  }
  if (this->endPhase < AC_PHASE_TEST_CREATE) {
    return -52000 - type;
  }
  code = this->testError;
  if (code == 0) {
    return -50000 - type;
  }
  if (code == -1) {
    return -52100 - type;
  }
  if (code == -2) {
    return -52200 - type;
  }
  if (code == -3) {
    return -52300 - type;
  }
  if (code == -4) {
    return -53000 - type;
  }
  if (code == -5) {
    return -53100 - type;
  }
  if (code == -6) {
    code = -53200 - type;
  }
  return code;
}

extern "C" int GetNotFoundInet(AcControl *control) {
  return ((AcResult *)control)->GetError();
}
