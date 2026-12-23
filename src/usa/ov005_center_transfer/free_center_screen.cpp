#include "wwdiy/center.h"
#include "wwdiy/functional.h"

/* The controls' virtual functions: 9 releases what is attached to it, 20
 * (CCase) frees its images. */
struct ReleasableControl {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void release();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void clear();
};
extern "C" {
extern unsigned char gMessageBank[];
void DestroySceneWidgetResources(CenterScene *), ReleaseImageBuffer(void *), ReleaseTilemapCells(void *),
    FreeHeapLocked(void *), FreeMessageBank(unsigned char *bank, int index);
void ReleaseShelf(Shelf *), ReplaceCenterKeyboard(Keyboard **holder, int keyboard),
    FreeCenterSprites(CenterScene *), StopPackThread(CenterScene *);
}
/* A background screen (BgLayer, 20 bytes) as the class it is. */
struct ScreenLayer {
    unsigned char data[20];
    void ReleaseTilemapCells();
};

/* The member-pointer literals of the file's functions before this one
 * (scripts/literal_pool.py): they put this function's own at their offset. */
static int sEarlierPages[1024] = {1};
static int *GetEarlierPages() { return sEarlierPages; }
struct EarlierMethods {
  void
    CheckStoreGame(), FinishShelfTabChange(), LoadShelfTab(), StartShelfTabChange(),
    HandleRequestAnswer(), ContinueAfterSendRefused(), SendOrRequest(), ReturnAfterLossStep(),
    ShowWiiShipShelfPage(), StartReturnToBoxChoice(), ShowBoxChoice(), StartReturnAfterLoss(),
    WatchPartnerAtShelf(), StopExchange(), AskSendOrRequest(), LeaveExchangeShelf(),
    ShowWiiShipShelf(), LeaveStoreShelfOffline(), ResetBoxChoice(), ShowConnectMenu(),
    ReturnAfterConnectionEnd(), WaitForConnectionEnd(), EndConnection(), WatchPartnerAtBoxChoice(),
    WatchPartnerRefusal(), OpenExchangeShelf(), AskEndConnection(), OpenBoxChoiceAfterSwap(),
    FinishCatalogSwap(), SwapComicCatalogs(), SwapRecordCatalogs(), StopWiiExchange(),
    TellWiiReady(), CompleteCatalogSwap(), StartCatalogSwap(), PressPartnerOk(),
    ReturnToConnectMenuByButton(), ShowWiiMenu(), OpenWiiMenu(), ResumeStoreShelfAfterReceive(),
    ResumeConnectMenu(), ShowWiiFound(), FinishWiiSearch(), SwapComicCatalogsWithWii(),
    SwapRecordCatalogsWithWii(), ConnectToWii(), SwapGameCatalogsWithWii(), BeginWiiDelivery(),
    WaitForReadySent(), CancelWiiSearch(), StartWiiSearch(), ResetConnectCards(),
    ReopenWirelessNotice(), PressTryStoreGame(), ShowPartnerList(), OpenWirelessNotice(),
    ConfirmConnectMenu(), CloseWirelessNotice(), ShowNextNoticePage(), CancelPartnerSearch(),
    PressFooterButton(), GoBackInNotice(), FinishLeavingCenter();
};
static void (EarlierMethods::*sEarlierLiterals[68])() = {
    &EarlierMethods::CheckStoreGame, &EarlierMethods::FinishShelfTabChange,
    &EarlierMethods::LoadShelfTab, &EarlierMethods::StartShelfTabChange,
    &EarlierMethods::HandleRequestAnswer, &EarlierMethods::ContinueAfterSendRefused,
    &EarlierMethods::SendOrRequest, &EarlierMethods::ReturnAfterLossStep,
    &EarlierMethods::ShowWiiShipShelfPage, &EarlierMethods::StartReturnToBoxChoice,
    &EarlierMethods::ShowBoxChoice, &EarlierMethods::StartReturnAfterLoss,
    &EarlierMethods::WatchPartnerAtShelf, &EarlierMethods::StopExchange,
    &EarlierMethods::AskSendOrRequest, &EarlierMethods::LeaveExchangeShelf,
    &EarlierMethods::ShowWiiShipShelf, &EarlierMethods::LeaveStoreShelfOffline,
    &EarlierMethods::ResetBoxChoice, &EarlierMethods::ShowConnectMenu,
    &EarlierMethods::ReturnAfterConnectionEnd, &EarlierMethods::WaitForConnectionEnd,
    &EarlierMethods::EndConnection, &EarlierMethods::WatchPartnerAtBoxChoice,
    &EarlierMethods::WatchPartnerRefusal, &EarlierMethods::OpenExchangeShelf,
    &EarlierMethods::AskEndConnection, &EarlierMethods::ShowBoxChoice,
    &EarlierMethods::OpenBoxChoiceAfterSwap, &EarlierMethods::FinishCatalogSwap,
    &EarlierMethods::SwapComicCatalogs, &EarlierMethods::SwapRecordCatalogs,
    &EarlierMethods::StopWiiExchange, &EarlierMethods::TellWiiReady,
    &EarlierMethods::CompleteCatalogSwap, &EarlierMethods::StartCatalogSwap,
    &EarlierMethods::PressPartnerOk, &EarlierMethods::ReturnToConnectMenuByButton,
    &EarlierMethods::ShowWiiMenu, &EarlierMethods::OpenWiiMenu,
    &EarlierMethods::ResumeStoreShelfAfterReceive, &EarlierMethods::ResumeConnectMenu,
    &EarlierMethods::ShowWiiFound, &EarlierMethods::FinishWiiSearch,
    &EarlierMethods::SwapComicCatalogsWithWii, &EarlierMethods::SwapRecordCatalogsWithWii,
    &EarlierMethods::ConnectToWii, &EarlierMethods::SwapGameCatalogsWithWii,
    &EarlierMethods::BeginWiiDelivery, &EarlierMethods::WaitForReadySent,
    &EarlierMethods::ConnectToWii, &EarlierMethods::ResumeConnectMenu,
    &EarlierMethods::CancelWiiSearch, &EarlierMethods::StartWiiSearch,
    &EarlierMethods::ResetConnectCards, &EarlierMethods::ReopenWirelessNotice,
    &EarlierMethods::PressTryStoreGame, &EarlierMethods::ShowPartnerList,
    &EarlierMethods::ShowConnectMenu, &EarlierMethods::OpenWirelessNotice,
    &EarlierMethods::ConfirmConnectMenu, &EarlierMethods::CloseWirelessNotice,
    &EarlierMethods::ShowNextNoticePage, &EarlierMethods::CloseWirelessNotice,
    &EarlierMethods::CancelPartnerSearch, &EarlierMethods::PressFooterButton,
    &EarlierMethods::GoBackInNotice, &EarlierMethods::FinishLeavingCenter};
static void *GetEarlierLiterals() { return sEarlierLiterals; }

/* Frees everything LoadCenterScreen loaded: tilemaps, shelf, keyboard, text
 * images, case, sprites and message bank 7, and ends a running Wi-Fi
 * transfer. Also run first by LoadCenterScreen itself. */
extern "C" void FreeCenterScreen(CenterScene *scene) {
    DestroySceneWidgetResources(scene);
    for (int i = 0; i < 4; i++)
        ReleaseTilemapCells((unsigned char *)scene->roomScreens + 20 * i);
    /* only the first four of the 26 */
    std::for_each((ScreenLayer *)scene->screens, (ScreenLayer *)&scene->screens[4],
                  std::mem_fun_ref(&ScreenLayer::ReleaseTilemapCells));
    ReleaseTilemapCells(&scene->frameMine);
    ReleaseTilemapCells(&scene->frameOther);
    ReleaseTilemapCells(&scene->catalogMine0);
    ReleaseTilemapCells(&scene->catalogOther);
    ReleaseTilemapCells(&scene->catalogMine1);
    ReleaseTilemapCells(&scene->titleScreen);
    ReleaseTilemapCells(&scene->baseWindow1);
    ReleaseTilemapCells(&scene->baseWindow2);
    ReleaseTilemapCells(&scene->buffer28B74);
    ReleaseShelf(&scene->shelf);
    ReplaceCenterKeyboard(&scene->keyboard, 0);
    ReleaseImageBuffer(&scene->text28B88);
    ReleaseImageBuffer(&scene->text28BD8);
    ReleaseImageBuffer(&scene->text28C28);
    ReleaseImageBuffer(&scene->text28C78);
    ((ReleasableControl *)&scene->packageCase)->clear();
    ((ReleasableControl *)&scene->base.control)->release();
    FreeCenterSprites(scene);
    if (scene->sortTable) {
        FreeHeapLocked(scene->sortTable);
        scene->sortTable = 0;
    }
    FreeMessageBank(gMessageBank, 7);
    StopPackThread(scene);
}
