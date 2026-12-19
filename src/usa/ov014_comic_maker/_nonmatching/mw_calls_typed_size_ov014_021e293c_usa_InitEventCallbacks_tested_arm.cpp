/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov014_021e293c ov014_021e293c_usa_InitEventCallbacks
#define gComicHomeCallbacks target_021e2c00
/* NAMES END */
#include "generated/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" Callback gComicHomeCallbacks[];
extern "C" Callback target_021e2e9c[];
extern "C" Callback target_021e2f1c[];
extern "C" Callback target_021e2f9c[];
extern "C" Callback target_021e30a4[];
extern "C" Callback target_021e335c[];
extern "C" Callback target_021e345c[];
extern "C" Callback target_021e369c[];
/* A handler with `adjustment` added to its `this` offset. */
static inline Callback adjustCallback(Callback cb,int adjustment){cb.encodedThisAdjustment+=adjustment;return cb;}
/* Static initializer of the overlay: stores the press and other handlers of
 * the comic maker's buttons in their layout records. They are members of the
 * scene (entries of its handler table), so the compiler fills them in at
 * start-up, with the adjustment of the control inside the scene. */
extern "C" void __sinit_ov014_021e293c(){
target_021e335c[3]=adjustCallback(gComicHomeCallbacks[7],-112);
target_021e335c[11]=adjustCallback(gComicHomeCallbacks[29],-112);
target_021e335c[19]=adjustCallback(gComicHomeCallbacks[6],-112);
target_021e335c[27]=adjustCallback(gComicHomeCallbacks[0],-112);
target_021e2e9c[3]=adjustCallback(gComicHomeCallbacks[16],-112);
target_021e2e9c[11]=adjustCallback(gComicHomeCallbacks[15],-112);
target_021e30a4[3]=adjustCallback(gComicHomeCallbacks[25],-112);
target_021e30a4[11]=adjustCallback(gComicHomeCallbacks[53],-112);
target_021e30a4[19]=adjustCallback(gComicHomeCallbacks[24],-112);
target_021e2f1c[3]=adjustCallback(gComicHomeCallbacks[34],-112);
target_021e2f1c[11]=adjustCallback(gComicHomeCallbacks[12],-112);
target_021e345c[3]=adjustCallback(gComicHomeCallbacks[31],-112);
target_021e345c[11]=adjustCallback(gComicHomeCallbacks[14],-112);
target_021e345c[19]=adjustCallback(gComicHomeCallbacks[1],-112);
target_021e345c[27]=adjustCallback(gComicHomeCallbacks[2],-112);
target_021e369c[3]=adjustCallback(gComicHomeCallbacks[51],-112);
target_021e369c[11]=adjustCallback(gComicHomeCallbacks[5],-112);
target_021e369c[19]=adjustCallback(gComicHomeCallbacks[3],-112);
target_021e369c[27]=adjustCallback(gComicHomeCallbacks[4],-112);
target_021e369c[75]=adjustCallback(gComicHomeCallbacks[52],-112);
target_021e369c[83]=adjustCallback(gComicHomeCallbacks[55],-112);
target_021e2f9c[3]=adjustCallback(gComicHomeCallbacks[10],-112);
}
