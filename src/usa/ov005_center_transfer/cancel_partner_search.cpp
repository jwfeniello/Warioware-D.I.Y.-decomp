#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)();

/* The wireless link broke during the partner search: runs the search's
 * onSearchCancel. */
extern "C" void CancelPartnerSearch(CenterScene *scene) {
  CenterScene *receiver = scene;
  if (*(Callback *)&scene->onSearchCancel)
    (receiver->*(*(Callback *)&scene->onSearchCancel))();
}
