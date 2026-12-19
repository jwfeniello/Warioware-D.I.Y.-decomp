/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapGameCatalogsWithWii ov005_021e4ed4_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define SwapRecordCatalogsWithWii ov005_021e4f30_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define SwapComicCatalogsWithWii ov005_021e4f84_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define IsWiiCatalogPending target_021e4e54
#define ExchangeCatalogs target_022024a8
#define TerminatePartnerName target_0220137c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kSwapRecordCatalogsWithWii gCenterSteps2[45]  /* 021e4f30 */
#define kSwapComicCatalogsWithWii gCenterSteps2[44]  /* 021e4f84 */
#define kFinishWiiSearch gCenterSteps2[43]  /* 021e4fd8 */
int IsWiiCatalogPending(CenterScene *scene);
int TerminatePartnerName(CenterScene *scene);

/* Steps: the Wii and the DS tell each other what they have, the headers of
 * one kind at a time. */

void SwapGameCatalogsWithWii(CenterScene *scene) {
    if (IsWiiCatalogPending(scene) == 0) {
        TerminatePartnerName(scene);
        ExchangeCatalogs(scene, SAVE_KIND_GAME, 1, 1, 1);
        scene->requestStep = kSwapRecordCatalogsWithWii;
    }
}

/* Steps after the games' catalogs: the records', then the comics'. */
void SwapRecordCatalogsWithWii(CenterScene *scene) {
    if (IsWiiCatalogPending(scene) == 0) {
        ExchangeCatalogs(scene, SAVE_KIND_RECORD, 1, 1, 1);
        scene->requestStep = kSwapComicCatalogsWithWii;
    }
}

/* The last catalog; FinishWiiSearch waits for it. */
void SwapComicCatalogsWithWii(CenterScene *scene) {
    if (IsWiiCatalogPending(scene) == 0) {
        ExchangeCatalogs(scene, SAVE_KIND_COMIC, 1, 1, 1);
        scene->requestStep = kFinishWiiSearch;
    }
}
