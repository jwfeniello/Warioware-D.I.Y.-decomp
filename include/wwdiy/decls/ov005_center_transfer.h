/* Routines and globals of ov005_center_transfer that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV005_CENTER_TRANSFER_H
#define WWDIY_DECLS_OV005_CENTER_TRANSFER_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern const char *gCenterCrateFields[]; /* 0x022039f4 */ /* all the fields of a crate record */
/* Field names of "box_us_eu" */
extern const char gCenterFieldType[]; /* 0x02203b20 */ /* "m_type" */
extern const char gCenterFieldIndex[]; /* 0x02203b28 */ /* "m_index" */
extern const char gCenterFieldRecordId[]; /* 0x02203b38 */ /* "recordid" */
extern const char gCenterFieldEnable[]; /* 0x02203b44 */ /* "m_enable" */
extern const char gCenterFieldHeader[]; /* 0x02203b50 */ /* "m_header" */
extern const char gCenterCrateTable[]; /* 0x02203b5c */ /* "box_us_eu" */
extern const char gCenterFieldFileSize[]; /* 0x02203b8c */ /* "m_file_id.size" */
extern const char gCenterFieldFileDownloads[]; /* 0x02203b9c */ /* "m_file_id.downloads" */
extern const char gCenterFieldFileTime[]; /* 0x02203be0 */ /* "m_file_id.create_time" */

/* Routines, by address. */
int IsLeapYear(int year); /* 0x021de4e0 */
int GetDaysInMonth(int year, int month); /* 0x021de52c */
int CompareDates(int year1, int month1, int day1, int year2, int month2, int day2); /* 0x021de788 */
void SplitNumberIntoDigits(unsigned *digits, unsigned count, unsigned number); /* 0x021de7d4 */
const char *FindTextLine(const char *text, int length, int line); /* 0x021de820 */
void ParseDateText(void *year, int *month, int *day, char *text); /* 0x021de888 */
int ParseNumberText(char *text); /* 0x021dea28 */
void CopyWideDigit(char *text, unsigned digit); /* 0x021deb70 */
void CopyWideSpace(char *text); /* 0x021debb4 */
void *DestructCenterLink(void *link); /* 0x021dfb78 */

int IsInStore(void *); /* 0x021ea9f4 */

void ClampStoreValue(int *value, int minimum, int maximum); /* 0x021f384c */

void CopyScreenToLayer(void *scene, int layer, u8 *screen); /* 0x021fa554 */
void DrawBoardHeading(void *); /* 0x021fb9c4 */
int SetCenterStep(...); /* 0x021fc004 */
void ShowWindowText(void *scene, int text, void *figure, void *frame); /* 0x021fcb2c */

void SendLinkCommand(void *scene, int command); /* 0x021ff748 */
int IsFatalWifiError(int errorState); /* 0x02200328 */
void SetFooterButton(void *scene, int button, int shown, int atOnce); /* 0x0220185c */
int GetKindIndex(int kind); /* 0x0220247c */

#ifdef __cplusplus
}
#endif

#endif
