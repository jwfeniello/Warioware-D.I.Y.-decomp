/* Globals of the main binary that sources share.
 *
 * Declared here once for the sources of every area. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_DATA_H
#define WWDIY_DECLS_MAIN_DATA_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern u8 gCreationMagic[]; /* 0x020b7d00 */ // "DSMIO_S"

extern u8 gAnyBssid[]; /* 0x020ba8c8 */
extern u8 gAnySsid[]; /* 0x020ba8d0 */
/* Sine and cosine pairs (fx16), 4096 entries for a full turn. */
extern short FX_SinCosTable_[]; /* 0x020ba9c0 */ /* sine, cosine; 4096 angles */

extern char gVectorLengthErrorText[]; /* 0x020bfd68 */ /* the vector length error message */
extern u8 gSceneManagerVtable[]; /* 0x020bfdd0 */ /* the scene manager's vtable */
extern void *gCanvasSurfaceVtable[]; /* 0x020bffcc */ /* the vtable of the canvas surfaces */
/* The message printed when the vector would grow too large. */
extern char str_vector_length_error_020c04f0[]; /* 0x020c04f0 */
/* RTTI of CSprite (020c0544) and of the control class the handlers get
 * (020c0588), for __dynamic_cast. */
extern u8 gTypeInfoCDisplayObject[]; /* 0x020c0544 */ /* RTTI descriptors for __dynamic_cast */
extern void *gActiveMessageVtable[]; /* 0x020c07b4 */
extern signed char gShipShowIntro; /* 0x020c0b54 */
extern signed char gShopFreshEntry; /* 0x020c0b55 */
extern unsigned char gMusicEditorMode; /* 0x020c0b57 */ /* editor mode flag (ToggleSoundEditorMode) */
extern short gCompanyJob; /* 0x020c0b5a */
/* The graphics editor's tool and colour state, reset before a game or
 * comic maker opens. */
extern short gGraphicsLastTool; /* 0x020c0b5c */ /* tool to start with next time */
extern int gMusicEditTempo; /* 0x020c0b60 */ /* tempo index, or -1 for 120 BPM */
extern int gShopView; /* 0x020c0b64 */
extern int gJobSelectedPart; /* 0x020c0b68 */
extern int gPlayTempo; /* 0x020c0b70 */
extern int gCenterEntry; /* 0x020c0b78 */ /* enum CenterEntry */
extern void *const gGameAppConstructionVtables[]; /* 0x020c0b80 */ /* the vtables CGameApp's base class is destroyed with */
extern u8 gTypeInfoIMenuBase[]; /* 0x020c165c */
extern unsigned char vtable_IMenuBase_020c19f8[]; /* 0x020c19f8 */ // the scene control's vtable
extern int gKeyboardVtable; /* 0x020c1b7c */ /* CKeyboard's vtable */
extern u8 vtable_CCase[]; /* 0x020c209c */ /* the vtable of CCase */
/* CMask's vtable. */
extern int vtable_CMask; /* 0x020c2244 */ /* CMask's vtable */
extern int vtable_CEvent_020c2afc; /* 0x020c2afc */ /* CEvent's vtables: the scene, */
extern int vtable_CEvent; /* 0x020c2b5c */ /* its control (base class at 0x38) */
extern int vtable_CEvent_020c2bcc; /* 0x020c2bcc */ /* and its virtual base Task */
extern unsigned int gNonportRandom; /* 0x020c415c */
extern char str_sesskey_020c4a08[]; /* 0x020c4a08 */
extern char str_final_020c4a2c[]; /* 0x020c4a2c */
extern u8 gNatNegMagic[]; /* 0x020c5b48 */
extern const char str_ns1_020c7470[]; /* 0x020c7470 */
extern const char str_tableid_020c7524[]; /* 0x020c7524 */
extern const char str_recordid_020c752c[]; /* 0x020c752c */
extern const char str_ns1_020c77c0[]; /* 0x020c77c0 */
extern const char str_tableid_020c78b8[]; /* 0x020c78b8 */
extern int gGXDefaultDma; /* 0x020c7cac */ /* DMA channel of these functions, -1 for none */
extern u32 gRandSeed; /* 0x020c8370 */
extern int gMainHeap; /* 0x020c88a0 */ /* the NitroSystem expanded heap's handle */
extern int gDmaQueue; /* 0x020c88a4 */
/* gKeyInput: word 0 probably the held buttons; valid while byte 0x78 is set. */
extern unsigned char gKeyInput[]; /* 0x020c975c */ /* pad state: u32 keys at 0, valid flag at 0x78 */

extern int gBackupDevice; /* 0x0219f920 */
/* data_021a0ad0 (gBgLayers)/021a0b0c: main-screen tilemaps; data_021a0b20/021a0b5c:
 * sub-screen tilemaps. */
extern u8 gSubBg3[]; /* 0x021a0b5c */ /* gBgLayers[7] */
/* Graphics state and resource names (file name strings in 0220c2dc and
 * after). */
extern unsigned char gMessageBank[]; /* 0x021a2760 */
extern unsigned char *gMpMgr; /* 0x021a2b34 */ /* wwdiy/multiplayer.h */
/* data_021a2b3c, the object InitLidCallbacks gets at start-up. */
extern unsigned char gLid[]; /* 0x021a2b3c */
extern u8 gCompanyDoor; /* 0x021a2b5c */
extern u8 gCompanyRoom; /* 0x021a2b5d */
extern unsigned char gCenterFriendsChanged; /* 0x021a2b5f */
extern u8 gCompanyDojoResult; /* 0x021a2b62 */
extern unsigned char gCenterUserDataChanged; /* 0x021a2b65 */
extern u8 gMakerImporting; /* 0x021a2b66 */
extern signed char gShopEntryHome; /* 0x021a2b67 */
extern u8 gComicImporting; /* 0x021a2b6e */
extern unsigned char gCompanyLesson; /* 0x021a2b71 */
extern u8 gCompanyLessonKind; /* 0x021a2b73 */
extern short gCompanyEntry; /* 0x021a2b76 */
extern short gGraphicsEditColor; /* 0x021a2b78 */ /* the drawing colour */
extern s16 gCompanyStep; /* 0x021a2b7a */
extern s16 gCompanyStepTop; /* 0x021a2b7c */
extern short gCompanyJobTop; /* 0x021a2b7e */
extern int gCenterCrateKind; /* 0x021a2b80 */
extern int gCenterFriendRow; /* 0x021a2b84 */
extern s32 gMainMenuSelection; /* 0x021a2b88 */
extern int gGraphicsPartY; /* 0x021a2b8c */ /* part edits: source y in tiles */
/* Globals of the Shop (ov002) cleared when it is opened; their meaning is
 * not known here. */
extern int gShopEntryBooth; /* 0x021a2b94 */ /* the shop's kind on return (shop.h) */
extern s32 gShopEntryMessage; /* 0x021a2b98 */ /* entry mode 2: message 0x50008 + it is shown */
extern int gGraphicsMenuAnimation; /* 0x021a2ba0 */ /* animation chosen on the object screen */
extern int gGraphicsSelectorObject; /* 0x021a2ba4 */ /* object of the animation selector */
extern int gGraphicsColorPage; /* 0x021a2bb4 */ /* its colour page */
extern u8 *gCenterCrateHeaders; /* 0x021a2bb8 */
extern s32 gGraphicsPartHeight; /* 0x021a2bc0 */ /* part edits: height in tiles */
extern int gGraphicsPartX; /* 0x021a2bc4 */ /* part edits: source x in tiles */
extern int gCenterFriendPage; /* 0x021a2bc8 */
extern int gCenterCrateSlot; /* 0x021a2bd0 */
extern s32 gMakerInfoItem; /* 0x021a2bd4 */
extern int gCenterCrateOwner; /* 0x021a2bd8 */
extern int gShopBooth; /* 0x021a2bdc */
extern int gShopOption; /* 0x021a2be0 */
extern int gArrangementHighlightedSlot; /* 0x021a2bf4 */ /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern int gArrangementSelectedSlot; /* 0x021a2bfc */ /* selected slot */
extern int gShopKind; /* 0x021a2c04 */
extern s32 gComicHomeTab; /* 0x021a2c10 */
extern s32 gComicGuidePose; /* 0x021a2c18 */
/* The graphics editor's edit lock (docs/graphics_editor.md); the studio
 * clears it before it opens the MakerMatic. */
extern int gEditLock; /* 0x021a2c24 */ /* edit lock, MUSIC_EDIT_* */
extern s32 gComicSelectedPanel; /* 0x021a2c28 */
extern s32 gJobEditorTab; /* 0x021a2c30 */
extern int gPlayMode; /* 0x021a2c38 */
extern int gMusicEditOption; /* 0x021a2c40 */
extern int gPlayMaxLives; /* 0x021a2c44 */
extern int gMusicEditTrack; /* 0x021a2c48 */ /* 0-3 melodic, 4 rhythm */
extern int gShopEntryMode; /* 0x021a2c60 */
extern int gGraphicsMenuObject; /* 0x021a2c64 */ /* object chosen on the object screen */
/* 021a2c68: 1 when the object screen edits an object that already
 * existed, 0 for an object created on entry (ChooseCreationMenuDestination). */
extern int gGraphicsObjectExisted; /* 0x021a2c68 */ /* 1: the object existed before, 0: created on entry */
extern int gPlayHighScoreCount; /* 0x021a2c70 */
extern int gPlaySet; /* 0x021a2c78 */
extern int gShopShelfPage; /* 0x021a2c7c */
extern int gPlayRoundRule; /* 0x021a2c80 */
extern s32 gGraphicsPartWidth; /* 0x021a2c84 */ /* part edits: width in tiles */
extern s32 gGraphicsEditFrame; /* 0x021a2c88 */ /* frame being edited */
/* Set before the ship scene; probably the kind of creation to ship
 * (SAVE_KIND_RECORD), and two settings of that scene. */
extern int gShipKind; /* 0x021a2c90 */
extern s32 gGraphicsEditTarget; /* 0x021a2c94 */ /* enum GraphicsEditTarget */
extern int gMakerObject; /* 0x021a2c98 */
extern int gShipPlaced; /* 0x021a2ca0 */
extern s32 gMakerAssemblyItem; /* 0x021a2ca4 */
extern s32 gMakerArtItem; /* 0x021a2ca8 */
extern int gPlayListLength; /* 0x021a2cac */
extern s32 gMakerTab; /* 0x021a2cb0 */
extern s32 gMakerItemIcon; /* 0x021a2cb4 */
extern int gStudioSelection; /* 0x021a2cbc */
extern s32 gShopEntryTab; /* 0x021a2cc0 */
extern int gShopSlot; /* 0x021a2cc4 */
/* Word 0x18 of this object probably counts the frames of the session:
 * compared with JOB_BREAK_FRAMES. */
extern unsigned char gGameApp[]; /* 0x021a2cd4 */
/* data_021a2d24 + 0x28B2C is CurrentGame (0x021CB850), the game being
 * edited; the relocation names 021a2d24, so it is addressed from there. */
extern unsigned char gSaveManager[]; /* 0x021a2d24 */ /* the save data */
/* SaveRecord.brand and playerName (gSaveManager + 0x28 and + 0x3B):
 * copied into a new creation's text35 and text48 (RecordFile of
 * wwdiy/record_player.h: probably the brand and the creator's name). */
extern unsigned char gSaveBrand[]; /* 0x021a2d4c */
extern unsigned char gPlayerName[]; /* 0x021a2d5f */
/* gSaveManager + 0x2000: byte 0xD72 is SaveRecord byte 0x2D72, which gets
 * the job's index (probably the last job saved). */
extern unsigned char gSaveRecord2000[]; /* 0x021a4d24 */ /* gSaveManager + 0x2000 */
extern u8 gSaveMenuEntryState[]; /* 0x021a57a6 */
/* gSaveManager + 0x2B2C, SaveRecord.flags, a symbol of its own. */
extern unsigned char gSaveFlags[]; /* 0x021a5850 */
extern unsigned char gMedalStates[]; /* 0x021a5955 */
extern u8 gSaveStageThemes[]; /* 0x021a5a97 */
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0]. */
extern unsigned char gSaveWorkBuffer[]; /* 0x021a5d24 */ /* another record; its song is at +0x100 */
extern u8 gShopRecordSong[]; /* 0x021a5e24 */

extern u8 gShopGameSong[]; /* 0x021b167e */

/* gSaveManager.workBuffers[1]: the game being worked on. */
extern unsigned char gWorkCreation[]; /* 0x021b5d24 */ /* gSaveManager.workBuffers[1] */

extern void *gNegotiateList; /* 0x021cd454 */
extern int gCpsMyIp; /* 0x021cdb94 */ /* of the socket library; 0: closed by the other side */
extern int gCpsDnsIp[]; /* 0x021cdba4 */
extern u8 gCpsScavengerThread[]; /* 0x021cdcec */
extern u8 gCpsTcpipThread[]; /* 0x021cddac */

/* Its fields under their own names, as the code addresses them. */
extern u16 gGXBanksTexture; /* 0x021d45a8 */
extern u16 gGXBanksBgExtPalette; /* 0x021d45ae */
extern u16 gGXBanksObjExtPalette; /* 0x021d45b0 */
extern u16 gGXBanksSubBgExtPalette; /* 0x021d45b6 */

extern u32 gRegionOwners[]; /* 0x021ddd80 */
extern u32 gRegionDepths[]; /* 0x021ddda4 */
extern int gErrno; /* 0x021de1a0 */ /* errno; 34: out of range */

/* Routines, by address. */
s32 DestructDisplayButton(void *tab); /* 0x020129c0 */

#ifdef __cplusplus
}
#endif

#endif
