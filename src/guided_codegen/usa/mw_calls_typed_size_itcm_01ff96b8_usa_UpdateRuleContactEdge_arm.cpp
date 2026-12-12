/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRuleContactEdge itcm_01ff96b8_usa_UpdateRuleContactEdge
/* NAMES END */
// Records whether contact condition `condition` of `rule` holds now, and
// flags the tick on which the contact begins.
#include "wwdiy/microgame.h"

extern "C" void UpdateRuleContactEdge(MicrogameObject *s, int rule,
                                                        int condition,
                                                        unsigned status) {
  u8 *started = s->touchStarted[rule];
  started[condition] = 0;
  if (s->touching[rule][condition] != status) {
    s->touching[rule][condition] = status;
    if (s->touching[rule][condition])
      *(signed char *)(started + condition) = status;
  }
}
