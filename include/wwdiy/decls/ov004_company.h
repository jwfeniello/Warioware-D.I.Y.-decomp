/* Routines and globals of ov004_company that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV004_COMPANY_H
#define WWDIY_DECLS_OV004_COMPANY_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern const u8 gTechniquePageCounts[]; /* 0x021ea6dc */ /* hint pages per technique */

extern u8 str_CompanyBTutB_NCLR[]; /* 0x021f0e5c */ /* "CompanyBTutB.NCLR" */
extern u8 str_CompanyBTutB_NCGR_P[]; /* 0x021f0e84 */ /* "CompanyBTutB.NCGR.P" */
extern u8 str_CompanyBDojoBResult0_NCGR_P[]; /* 0x021f0fb4 */ /* CompanyBDojoBResult0.NCGR.P */

/* Routines, by address. */
void AnimateLessonButtons(void *scene, s32 lesson); /* 0x021e4f64 */
void AnimateClassKindButtons(void *scene, u8 kind); /* 0x021e5594 */
void FadeToNextExplanationPicture(void *); /* 0x021e6990 */

#ifdef __cplusplus
}
#endif

#endif
