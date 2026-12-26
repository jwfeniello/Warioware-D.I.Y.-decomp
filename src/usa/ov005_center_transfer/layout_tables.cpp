/* The layout tables of overlay 5 whose handlers its static initializer
 * (__sinit_ov005_02204600) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void AcceptFriendCode();
  void AcceptFriendName();
  void AcceptPartner();
  void AcceptStocking();
  void AnswerWifiNo();
  void AnswerWifiOk();
  void AnswerWifiYes();
  void AskDeleteFriend();
  void AskEndConnection();
  void AskEndWiiConnection();
  void AskSendOrRequest();
  void AskShipToWii();
  void AskToGiveProduct();
  void BackFromWirelessRegister();
  void BeginWiiDelivery();
  void CallUpdateTransferRecordScrollAnimation();
  void CancelFriendCode();
  void CancelFriendName();
  void CancelPartnerSearch();
  void CancelWiiSearch();
  void ChangePageBehindBoard();
  void CheckNewFriend();
  void CheckReceivedProduct();
  void CheckStoreGame();
  void CheckWiiProduct();
  void ChooseCatalogBox();
  void ChooseSendBox();
  void ClearStoreStep();
  void CloseDelivery();
  void CloseRefusalWindow();
  void CloseShelfAfterCrateError();
  void CloseShelfAfterCrateShip();
  void CloseShelfAfterEntry();
  void CloseShelfAfterEntryError();
  void CloseStoreSort();
  void CloseWhenLinkOff();
  void CloseWindowAfterDelay();
  void CloseWirelessNotice();
  void CompleteCatalogSwap();
  void ConfirmConnectMenu();
  void ConfirmStocking();
  void ConfirmWfcMenu();
  void ConfirmWiiMenu();
  void ConnectToWii();
  void ContinueAfterPartnerWasFirst();
  void ContinueAfterSend();
  void ContinueAfterSendRefused();
  void CopyShelfHeaders();
  void DeleteFriend();
  void CenterStep237_Wait();
  void CenterStep55_Wait();
  void CenterStep511_Wait();
  void CenterStep474_Wait();
  void CenterStep582_Wait();
  void CenterStep186_Wait();
  void DragStoreThumb();
  void EnableStoreShelfButtons();
  void EndConnection();
  void EndConnectionAfterLoss();
  void EndFriendExchange();
  void EndSavingWindow();
  void EndWiiConnection();
  void EnterBioPage();
  void FadeOutThenRunSecond();
  void FinishBioRequests();
  void FinishCatalogSwap();
  void FinishChallengeEntry();
  void FinishChallengeRequests();
  void FinishCrateCheck();
  void FinishCrateDelete();
  void FinishCrateDoorAnimation();
  void FinishCrateReceive();
  void FinishCrateShip();
  void FinishCrateShipRequests();
  void FinishFriendExchange();
  void FinishLeavingCenter();
  void FinishLinkError();
  void FinishNoteSlide();
  void FinishPageSlide();
  void FinishShelfTabChange();
  void FinishStockProduct();
  void FinishStoreDownload();
  void FinishStoreReceive();
  void FinishWiiSearch();
  void FinishWiiShipping();
  void GiveProduct();
  void GoBackInNotice();
  void GoForwardInNotice();
  void GuardWiiShipShelf();
  void HandleRequestAnswer();
  void HideThemeDetails();
  void HostAskPartner();
  void HostExchangeNames();
  void HostWaitForPartner();
  void JoinAskPartner();
  void JoinExchangeNames();
  void JoinHost();
  void JoinStartExchange();
  void JoinWaitForAnswer();
  void KeepStocking();
  void LeaveCenter();
  void LeaveChallengeOffline();
  void LeaveClosedStore();
  void LeaveCrateFriendsOffline();
  void LeaveCrateOffline();
  void LeaveCrateOwnerOffline();
  void LeaveCrateOwnerPage();
  void LeaveExchangeShelf();
  void LeaveShelf();
  void LeaveStockingShelf();
  void LeaveStore();
  void LeaveStoreAfterError();
  void LeaveStoreMenuOffline();
  void LeaveStoreShelf();
  void LeaveStoreShelfOffline();
  void LeaveWiiShipShelf();
  void LeaveWiiStockingShelf();
  void LeaveWirelessRegister();
  void LoadRequestedProduct();
  void LoadShelfTab();
  void OnCaseSlidOut();
  void OnCaseTurned();
  void OnShelfLoadStart();
  void OnShelfLoaded();
  void OpenBioPage();
  void OpenBoxChoiceAfterSwap();
  void OpenChallengeNotice();
  void OpenChallengeShelf();
  void OpenChosenCrates();
  void OpenCrateOwnerPage();
  void OpenCratePage();
  void OpenCratePlacement();
  void OpenCrateShipShelf();
  void OpenExchangeShelf();
  void OpenFriendCrate();
  void OpenStockingShelf();
  void OpenStoreAfterDownload();
  void OpenStoreChoice();
  void OpenStorePage();
  void OpenStorePlacement();
  void OpenWfcService();
  void OpenWfcSettings();
  void OpenWiiMenu();
  void OpenWiiStockingShelf();
  void OpenWirelessNotice();
  void PackChallengeGame();
  void PackCrateItem();
  void PressBigNameTab();
  void PressBioBack();
  void PressChallengeBack();
  void PressChallengeEnter();
  void PressChallengeNoticeBack();
  void PressChallengeNoticeNext();
  void PressComicCrate();
  void PressCrateBack();
  void PressCrateDelete();
  void PressCrateFriend();
  void PressCrateFriendBack();
  void PressCrateFriendTab();
  void PressCrateOwnerBack();
  void PressCrateShipOrReceive();
  void PressEnterGame();
  void PressFooterButton();
  void PressFriendChange();
  void PressFriendRegisterCode();
  void PressFriendRosterBack();
  void PressGameCrate();
  void PressPartnerOk();
  void PressRecordCrate();
  void PressRegisterWireless();
  void PressRosterTab();
  void PressShelfBack();
  void PressShelfOk();
  void PressShipToCrate();
  void PressSkipCrateTry();
  void PressSkipStoreTry();
  void PressStoreChallenge();
  void PressStoreGames();
  void PressStoreMenuBack();
  void PressStoreMenuOk();
  void PressStoreReceive();
  void PressStoreRow();
  void PressStoreScrollDown();
  void PressStoreScrollTrack();
  void PressStoreScrollUp();
  void PressStoreShelfBack();
  void PressStoreSort();
  void PressStoreSortRow();
  void PressThemeDetails();
  void PressThemeFlag();
  void PressThemeTab();
  void PressTryCrateItem();
  void PressTryStoreGame();
  void PressWeeklyTab();
  void ReadClosedFlag();
  void ReadContestTextStep();
  void ReadThemeText();
  void ReadWeeklyEnd();
  void ReadWiiAnswer();
  void ReadWiiStocking();
  void ReceiveNewCatalog();
  void ReceiveProduct();
  void ReceiveRequestedKind();
  void ReceiveWiiKind();
  void ReceiveWiiProduct();
  void ReceiveWiiSize();
  void RefreshCrateAfterDelete();
  void RefreshCrateFriends();
  void RefusePartner();
  void RefuseRequest();
  void RegisterPartner();
  void ReleaseStoreScrollArrow();
  void ReleaseStoreScrollTrack();
  void ReleaseStoreThumb();
  void ReleaseTilemapCells();
  void ReopenCodeKeyboard();
  void ReopenExchangeShelf();
  void ReopenWirelessNotice();
  void RepeatStoreScrollDown();
  void RepeatStoreScrollUp();
  void RepeatStoreTrackPage();
  void ReportWiiStockingStep();
  void RequestChallengeEntryWrite();
  void RequestChallengeMarkWrite();
  void RequestClosedFlag();
  void RequestContestEntries();
  void RequestContestFile();
  void RequestContestText();
  void RequestCrateDelete();
  void RequestCrateDownload();
  void RequestCrateItemTime();
  void RequestCrateRecordWrite();
  void RequestCrateRecords();
  void RequestCrateSlotRecord();
  void RequestFriendCratePage();
  void RequestListFiles();
  void RequestThemeFiles();
  void RequestThemeText();
  void ResetBoxChoice();
  void ResetConnectCards();
  void ResetCrateOwnerCards();
  void ResetStoreMenuChoice();
  void ResetWfcCards();
  void ResetWiiCards();
  void RestartPartnerSearch();
  void ResumeConnectMenu();
  void ResumeCrateOwnerPage();
  void ResumeCrateOwnerPageB();
  void ResumeCratePage();
  void ResumeCratePageB();
  void ResumeExchangeShelfStep();
  void ResumeStoreMenu();
  void ResumeStoreShelf();
  void ResumeStoreShelfAfterBio();
  void ResumeStoreShelfAfterReceive();
  void ResumeWifiDialogue();
  void ReturnAfterConnectionEnd();
  void ReturnAfterLossStep();
  void ReturnAfterStocking();
  void ReturnAfterWiiLoss();
  void ReturnToBoxChoiceStep();
  void ReturnToChallengeAfterEntry();
  void ReturnToChallengeFromNotice();
  void ReturnToChallengeFromShelf();
  void ReturnToConnectMenu();
  void ReturnToConnectMenuAfterWii();
  void ReturnToConnectMenuByButton();
  void ReturnToConnectMenuFromShelf();
  void ReturnToConnectMenuFromWfc();
  void ReturnToConnectMenuFromWii();
  void ReturnToCrateChoice();
  void ReturnToCrateFromPlacement();
  void ReturnToCrateFromShelf();
  void ReturnToCrateOwnerFromShelf();
  void ReturnToCrateOwnerPage();
  void ReturnToExchangeShelfStep();
  void ReturnToFriendList();
  void ReturnToShelfAfterGiving();
  void ReturnToStoreMenuFromChallenge();
  void ReturnToStoreMenuFromShelf();
  void ReturnToStoreShelfFromBio();
  void ReturnToStoreShelfFromPlacement();
  void ReturnToWfcMenu();
  void ReturnToWiiMenu();
  void ReturnToWiiMenuStep();
  void ReturnToWiiShipShelf();
  void RunFriendCodePage();
  void RunFriendNamePage();
  void RunLinkStep();
  void RunOnPartnerWhenAccepted();
  void RunPlainStep();
  void FinishShelfThenRunSecond();
  void FinishShelfThenRunThird();
  void RunWifiDialogue();
  void RunWifiStep();
  void RunWirelessRegisterPage();
  void SaveStocking();
  void ScrollBoardScreens();
  void ScrollTopNotice();
  void SelectComicsTab();
  void SelectDsCard();
  void SelectFriendCratesCard();
  void SelectFriendRow();
  void SelectFriendSettingsCard();
  void SelectGamesTab();
  void SelectHost();
  void SelectOwnCratesCard();
  void SelectPartner();
  void SelectReceiveCard();
  void SelectRecordsTab();
  void SelectShipCard();
  void SelectStoreCard();
  void SelectWarehouseCard();
  void SelectWfcCard();
  void SelectWfcSettingsCard();
  void SelectWiiCard();
  void SendFriendRecord();
  void SendNewCatalog();
  void SendOrRequest();
  void SendProduct();
  void SendProductKind();
  void SendRequestedKind();
  void SendRequestedSlot();
  void SendStockingResult();
  void SendWiiCatalog();
  void SendWiiDone();
  void SendWiiKind();
  void SendWiiProduct();
  void SendWiiSize();
  void SendWiiStockingResult();
  void SetUpDeliveryStep();
  void ShipToWiiStep();
  void ShowBioPage();
  void ShowBoxChoice();
  void ShowChallengePage();
  void ShowChallengeShelf();
  void ShowConnectMenu();
  void ShowConnectMenuPage();
  void ShowCrateFriendPage();
  void ShowCrateOwnerPage();
  void ShowCratePage();
  void ShowCratePlacement();
  void ShowCrateShipShelf();
  void ShowExchangeShelf();
  void ShowExchangeShelfPage();
  void ShowFriendCodeKeys();
  void ShowFriendNameKeys();
  void ShowFriendRoster();
  void ShowLinkError();
  void ShowNextChallengeNotice();
  void ShowNextNoticePage();
  void ShowPartnerList();
  void ShowPartnerSearchFailed();
  void ShowPreviousChallengeNotice();
  void ShowPreviousNoticePage();
  void ShowRefusedByPartner();
  void ShowRefusedByPlayer();
  void ShowRequestedProduct();
  void ShowSendResult();
  void ShowStockingResult();
  void ShowStockingShelf();
  void ShowStoreMenu();
  void ShowStorePlacement();
  void ShowStoreShelf();
  void ShowThemeDetails();
  void ShowWfcMenu();
  void ShowWfcMenuAfterChallenge();
  void ShowWfcMenuAfterChallengeShelf();
  void ShowWfcMenuAfterCrate();
  void ShowWfcMenuAfterCrateShelf();
  void ShowWfcMenuAfterStore();
  void ShowWfcMenuAfterStoreShelf();
  void ShowWifiDialogueError();
  void ShowWiiFound();
  void ShowWiiMenu();
  void ShowWiiShipShelf();
  void ShowWiiShipShelfPage();
  void ShowWiiStockingResult();
  void ShowWiiStockingShelf();
  void ShowWiiStockingShelfPage();
  void SortListFiles();
  void StartBioDownload();
  void StartCatalogSwap();
  void StartChallengeEntry();
  void StartCrateDelete();
  void StartCrateDoorAnimation();
  void StartCrateOwnerPageStep();
  void StartCrateReceive();
  void StartCrateShip();
  void StartFriendExchange();
  void StartLeaveShelf();
  void StartLeavingWiiShelf();
  void StartPartnerSearch();
  void StartRequestQuestion();
  void StartReturnAfterLoss();
  void StartReturnAfterWiiLoss();
  void StartReturnToBoxChoice();
  void StartReturnToShelf();
  void StartShelfSave();
  void StartShelfTabChange();
  void StartStockProduct();
  void StartStoreFiles();
  void StartStoreReceive();
  void StartStoreThumbDrag();
  void StartWiiSearch();
  void StartWiiShelf();
  void StepBioRequest();
  void StepDeliveryLeft();
  void StepDeliveryRight();
  void StepStoreGameRequest();
  void StepWifiProgress();
  void StockProduct();
  void StopExchange();
  void StopExchangeAfterStocking();
  void StopStorageService();
  void StopWaitingForWii();
  void StopWiiExchange();
  void StopWiiExchangeAtShelf();
  void StopWiiShipping();
  void SwapComicCatalogs();
  void SwapComicCatalogsWithWii();
  void SwapGameCatalogs();
  void SwapGameCatalogsWithWii();
  void SwapRecordCatalogs();
  void SwapRecordCatalogsWithWii();
  void TellWiiProductComes();
  void TellWiiReady();
  void TryCrateItem();
  void TryStoreGame();
  void TurnCase();
  void UnlockWfcMenu();
  void UnlockWfcMenuB();
  void UnpackBio();
  void UnpackStoreGame();
  void UnselectFriendRows();
  void UnselectPartners();
  void UpdateCasePreview();
  void UpdateChallengePage();
  void UpdateCrateFriendPage();
  void UpdateCrateOwnerPage();
  void UpdateCratePage();
  void UpdateOkFromKeyboard();
  void UpdatePartnerList();
  void UpdateStoreMenu();
  void UpdateStoreShelf();
  void UploadChallengeGame();
  void UploadCrateItem();
  void WaitForCatalogSent();
  void WaitForConnectionEnd();
  void WaitForDelivery();
  void WaitForNewCatalog();
  void WaitForProductSent();
  void WaitForReadySent();
  void WaitForRefusalSent();
  void WaitForRequestAnswer();
  void WaitForRequestedProduct();
  void WaitForShippingEnd();
  void WaitForStoreShelfExit();
  void WaitForWiiCatalog();
  void WaitForWiiCatalogSent();
  void WaitForWiiDelivery();
  void WaitForWiiDone();
  void WaitForWiiHeader();
  void WaitForWiiLink();
  void WaitForWiiProductSent();
  void WaitForWiiShelfFade();
  void WaitForWiiStocking();
  void WaitRefusalSent();
  void WatchPartnerAtBoxChoice();
  void WatchPartnerAtShelf();
  void WatchPartnerRefusal();
};
typedef void (Control::*ControlHandler)();
typedef void (Scene::*SceneHandler)();

/* DisplayLayout (wwdiy/display.h), with typed handlers. */
struct LayoutRecord {
  short target, x, y;
  unsigned char touchWidth, touchHeight;
  short animations[4];
  int hint;
  short pressSound;
  unsigned short pad16;
  ControlHandler press, release, leave, callback84, callback64;
};

/* The overlay's member pointer constants, in the order that puts them at
 * their retail addresses. Those no table uses belong to the scene's code. */
#pragma force_active on
static const SceneHandler onRestartPartnerSearch_3 = &Scene::RestartPartnerSearch;
static const SceneHandler onStartStoreThumbDrag = &Scene::StartStoreThumbDrag;
static const SceneHandler onRestartPartnerSearch = &Scene::RestartPartnerSearch;
static const SceneHandler onPressFriendChange = &Scene::PressFriendChange;
static const SceneHandler onRequestThemeFiles = &Scene::RequestThemeFiles;
static const SceneHandler onCancelPartnerSearch = &Scene::CancelPartnerSearch;
static const SceneHandler onSelectStoreCard = &Scene::SelectStoreCard;
static const SceneHandler onRepeatStoreScrollDown = &Scene::RepeatStoreScrollDown;
static const SceneHandler onRestartPartnerSearch_2 = &Scene::RestartPartnerSearch;
static const SceneHandler onResumeCrateOwnerPage = &Scene::ResumeCrateOwnerPage;
static const SceneHandler onCancelPartnerSearch_2 = &Scene::CancelPartnerSearch;
static const unsigned callback_02204fa0[2] = {0x0, 0x1};
static const unsigned callback_02204fa8[2] = {0x8, 0x1};
static const SceneHandler onStartStoreThumbDrag_11 = &Scene::StartStoreThumbDrag;
static const SceneHandler onPressFooterButton_24 = &Scene::PressFooterButton;
static const SceneHandler onShowRefusedByPartner_2 = &Scene::ShowRefusedByPartner;
static const SceneHandler onResumeCratePageB = &Scene::ResumeCratePageB;
static const SceneHandler onLeaveStoreShelfOffline_3 = &Scene::LeaveStoreShelfOffline;
static const SceneHandler onReportWiiStockingStep = &Scene::ReportWiiStockingStep;
static const SceneHandler onReturnToWiiMenu = &Scene::ReturnToWiiMenu;
static const SceneHandler onFinishBioRequests = &Scene::FinishBioRequests;
static const SceneHandler onReturnToConnectMenuAfterWii = &Scene::ReturnToConnectMenuAfterWii;
static const SceneHandler onTryCrateItem = &Scene::TryCrateItem;
static const SceneHandler onShowWiiStockingShelf = &Scene::ShowWiiStockingShelf;
static const SceneHandler onOpenCratePlacement = &Scene::OpenCratePlacement;
static const SceneHandler onUpdateCratePage_4 = &Scene::UpdateCratePage;
static const SceneHandler onRestartPartnerSearch_9 = &Scene::RestartPartnerSearch;
static const SceneHandler onUnpackBio = &Scene::UnpackBio;
static const SceneHandler onShowWiiStockingShelfPage = &Scene::ShowWiiStockingShelfPage;
static const SceneHandler onWaitForWiiDelivery = &Scene::WaitForWiiDelivery;
static const SceneHandler onShowStorePlacement_2 = &Scene::ShowStorePlacement;
static const SceneHandler onCheckWiiProduct = &Scene::CheckWiiProduct;
static const SceneHandler onOpenWiiStockingShelf = &Scene::OpenWiiStockingShelf;
static const SceneHandler onFinishShelfThenRunSecond_2 = &Scene::FinishShelfThenRunSecond;
static const SceneHandler onReturnToCrateOwnerFromShelf = &Scene::ReturnToCrateOwnerFromShelf;
static const SceneHandler onPressWeeklyTab = &Scene::PressWeeklyTab;
static const SceneHandler onPressShipToCrate = &Scene::PressShipToCrate;
static const SceneHandler onPressFooterButton_23 = &Scene::PressFooterButton;
static const SceneHandler onRefusePartner_2 = &Scene::RefusePartner;
static const SceneHandler onUpdateStoreShelf_4 = &Scene::UpdateStoreShelf;
static const SceneHandler onReceiveWiiProduct = &Scene::ReceiveWiiProduct;
static const SceneHandler onStopWiiExchange_2 = &Scene::StopWiiExchange;
static const SceneHandler onStartCrateDoorAnimation_3 = &Scene::StartCrateDoorAnimation;
static const SceneHandler onOpenStorePlacement = &Scene::OpenStorePlacement;
static const SceneHandler onRequestCrateSlotRecord = &Scene::RequestCrateSlotRecord;
static const SceneHandler onSetUpDeliveryStep = &Scene::SetUpDeliveryStep;
static const SceneHandler onFinishCrateShip = &Scene::FinishCrateShip;
static const SceneHandler onPackCrateItem = &Scene::PackCrateItem;
static const SceneHandler onCloseDelivery = &Scene::CloseDelivery;
static const SceneHandler onEndSavingWindow = &Scene::EndSavingWindow;
static const SceneHandler onUploadCrateItem = &Scene::UploadCrateItem;
static const SceneHandler onPressGameCrate_2 = &Scene::PressGameCrate;
static const SceneHandler onRequestCrateRecordWrite = &Scene::RequestCrateRecordWrite;
static const SceneHandler onStepDeliveryLeft = &Scene::StepDeliveryLeft;
static const SceneHandler onBeginWiiDelivery_2 = &Scene::BeginWiiDelivery;
static const SceneHandler onPressCrateFriendTab_2 = &Scene::PressCrateFriendTab;
static const SceneHandler onFinishCrateShipRequests = &Scene::FinishCrateShipRequests;
static const SceneHandler onStepDeliveryRight = &Scene::StepDeliveryRight;
static const SceneHandler onFadeOutThenRunSecond_2 = &Scene::FadeOutThenRunSecond;
static const SceneHandler onCloseShelfAfterCrateError = &Scene::CloseShelfAfterCrateError;
static const SceneHandler onWaitForWiiHeader = &Scene::WaitForWiiHeader;
static const SceneHandler onOnCaseSlidOut = &Scene::OnCaseSlidOut;
static const SceneHandler onAcceptPartner_2 = &Scene::AcceptPartner;
static const SceneHandler onTryStoreGame = &Scene::TryStoreGame;
static const SceneHandler onReturnToCrateFromPlacement = &Scene::ReturnToCrateFromPlacement;
static const SceneHandler onFinishPageSlide_3 = &Scene::FinishPageSlide;
static const SceneHandler onShowCratePage_3 = &Scene::ShowCratePage;
static const SceneHandler onStartCrateDoorAnimation_2 = &Scene::StartCrateDoorAnimation;
static const SceneHandler onReceiveWiiSize = &Scene::ReceiveWiiSize;
static const SceneHandler onPressCrateShipOrReceive_2 = &Scene::PressCrateShipOrReceive;
static const SceneHandler onFinishNoteSlide_2 = &Scene::FinishNoteSlide;
static const SceneHandler onChangePageBehindBoard = &Scene::ChangePageBehindBoard;
static const SceneHandler onUpdateStoreMenu_2 = &Scene::UpdateStoreMenu;
static const SceneHandler onShowConnectMenu_6 = &Scene::ShowConnectMenu;
static const SceneHandler onStopWaitingForWii = &Scene::StopWaitingForWii;
static const SceneHandler onShowStorePlacement = &Scene::ShowStorePlacement;
static const SceneHandler onScrollTopNotice = &Scene::ScrollTopNotice;
static const SceneHandler onPressSkipStoreTry = &Scene::PressSkipStoreTry;
static const SceneHandler onReceiveWiiKind = &Scene::ReceiveWiiKind;
static const SceneHandler onPressChallengeNoticeNext_2 = &Scene::PressChallengeNoticeNext;
static const SceneHandler onGoBackInNotice_2 = &Scene::GoBackInNotice;
static const SceneHandler onPressChallengeNoticeBack_2 = &Scene::PressChallengeNoticeBack;
static const SceneHandler onLeaveCenter = &Scene::LeaveCenter;
static const SceneHandler onScrollBoardScreens_3 = &Scene::ScrollBoardScreens;
static const SceneHandler onFinishPageSlide_2 = &Scene::FinishPageSlide;
static const SceneHandler onScrollBoardScreens_2 = &Scene::ScrollBoardScreens;
static const SceneHandler onReadWiiAnswer_2 = &Scene::ReadWiiAnswer;
static const SceneHandler onSelectHost_2 = &Scene::SelectHost;
static const SceneHandler onCenterStep582_Wait = &Scene::CenterStep582_Wait;
static const SceneHandler onUpdateCasePreview = &Scene::UpdateCasePreview;
static const SceneHandler onReleaseTilemapCells = &Scene::ReleaseTilemapCells;
static const SceneHandler onFinishLeavingCenter = &Scene::FinishLeavingCenter;
static const SceneHandler onGoBackInNotice = &Scene::GoBackInNotice;
static const SceneHandler onPressFooterButton_22 = &Scene::PressFooterButton;
static const SceneHandler onCancelPartnerSearch_8 = &Scene::CancelPartnerSearch;
static const SceneHandler onCloseWirelessNotice_2 = &Scene::CloseWirelessNotice;
static const SceneHandler onShowNextNoticePage = &Scene::ShowNextNoticePage;
static const SceneHandler onCloseWirelessNotice = &Scene::CloseWirelessNotice;
static const SceneHandler onConfirmConnectMenu = &Scene::ConfirmConnectMenu;
static const SceneHandler onOpenWirelessNotice = &Scene::OpenWirelessNotice;
static const SceneHandler onShowConnectMenu_5 = &Scene::ShowConnectMenu;
static const SceneHandler onShowPartnerList = &Scene::ShowPartnerList;
static const SceneHandler onPressTryStoreGame = &Scene::PressTryStoreGame;
static const SceneHandler onReopenWirelessNotice = &Scene::ReopenWirelessNotice;
static const SceneHandler onResetConnectCards = &Scene::ResetConnectCards;
static const SceneHandler onStartWiiSearch = &Scene::StartWiiSearch;
static const SceneHandler onCancelWiiSearch = &Scene::CancelWiiSearch;
static const SceneHandler onResumeConnectMenu_2 = &Scene::ResumeConnectMenu;
static const SceneHandler onConnectToWii_3 = &Scene::ConnectToWii;
static const SceneHandler onWaitForReadySent = &Scene::WaitForReadySent;
static const SceneHandler onBeginWiiDelivery = &Scene::BeginWiiDelivery;
static const SceneHandler onSwapGameCatalogsWithWii = &Scene::SwapGameCatalogsWithWii;
static const SceneHandler onConnectToWii_2 = &Scene::ConnectToWii;
static const SceneHandler onSwapRecordCatalogsWithWii = &Scene::SwapRecordCatalogsWithWii;
static const SceneHandler onSwapComicCatalogsWithWii = &Scene::SwapComicCatalogsWithWii;
static const SceneHandler onFinishWiiSearch = &Scene::FinishWiiSearch;
static const SceneHandler onShowWiiFound = &Scene::ShowWiiFound;
static const SceneHandler onResumeConnectMenu = &Scene::ResumeConnectMenu;
static const SceneHandler onResumeStoreShelfAfterReceive = &Scene::ResumeStoreShelfAfterReceive;
static const SceneHandler onOpenWiiMenu = &Scene::OpenWiiMenu;
static const SceneHandler onShowWiiMenu_3 = &Scene::ShowWiiMenu;
static const SceneHandler onReturnToConnectMenuByButton = &Scene::ReturnToConnectMenuByButton;
static const SceneHandler onPressPartnerOk_2 = &Scene::PressPartnerOk;
static const SceneHandler onStartCatalogSwap = &Scene::StartCatalogSwap;
static const SceneHandler onCompleteCatalogSwap = &Scene::CompleteCatalogSwap;
static const SceneHandler onTellWiiReady = &Scene::TellWiiReady;
static const SceneHandler onStopWiiExchange = &Scene::StopWiiExchange;
static const SceneHandler onSwapRecordCatalogs = &Scene::SwapRecordCatalogs;
static const SceneHandler onSwapComicCatalogs = &Scene::SwapComicCatalogs;
static const SceneHandler onFinishCatalogSwap = &Scene::FinishCatalogSwap;
static const SceneHandler onOpenBoxChoiceAfterSwap = &Scene::OpenBoxChoiceAfterSwap;
static const SceneHandler onShowBoxChoice_3 = &Scene::ShowBoxChoice;
static const SceneHandler onAskEndConnection = &Scene::AskEndConnection;
static const SceneHandler onOpenExchangeShelf = &Scene::OpenExchangeShelf;
static const SceneHandler onWatchPartnerRefusal_2 = &Scene::WatchPartnerRefusal;
static const SceneHandler onWatchPartnerAtBoxChoice = &Scene::WatchPartnerAtBoxChoice;
static const SceneHandler onEndConnection = &Scene::EndConnection;
static const SceneHandler onWaitForConnectionEnd = &Scene::WaitForConnectionEnd;
static const SceneHandler onReturnAfterConnectionEnd = &Scene::ReturnAfterConnectionEnd;
static const SceneHandler onShowConnectMenu_4 = &Scene::ShowConnectMenu;
static const SceneHandler onResetBoxChoice = &Scene::ResetBoxChoice;
static const SceneHandler onLeaveStoreShelfOffline_2 = &Scene::LeaveStoreShelfOffline;
static const SceneHandler onShowWiiShipShelf = &Scene::ShowWiiShipShelf;
static const SceneHandler onLeaveExchangeShelf_2 = &Scene::LeaveExchangeShelf;
static const SceneHandler onAskSendOrRequest = &Scene::AskSendOrRequest;
static const SceneHandler onStopExchange_3 = &Scene::StopExchange;
static const SceneHandler onWatchPartnerAtShelf = &Scene::WatchPartnerAtShelf;
static const SceneHandler onStartReturnAfterLoss = &Scene::StartReturnAfterLoss;
static const SceneHandler onShowBoxChoice_2 = &Scene::ShowBoxChoice;
static const SceneHandler onStartReturnToBoxChoice = &Scene::StartReturnToBoxChoice;
static const SceneHandler onShowWiiShipShelfPage = &Scene::ShowWiiShipShelfPage;
static const SceneHandler onReturnAfterLossStep = &Scene::ReturnAfterLossStep;
static const SceneHandler onSendOrRequest = &Scene::SendOrRequest;
static const SceneHandler onContinueAfterSendRefused = &Scene::ContinueAfterSendRefused;
static const SceneHandler onHandleRequestAnswer = &Scene::HandleRequestAnswer;
static const SceneHandler onStartShelfTabChange = &Scene::StartShelfTabChange;
static const SceneHandler onLoadShelfTab = &Scene::LoadShelfTab;
static const SceneHandler onFinishShelfTabChange = &Scene::FinishShelfTabChange;
static const SceneHandler onCheckStoreGame = &Scene::CheckStoreGame;
static const SceneHandler onCenterStep511_Wait = &Scene::CenterStep511_Wait;
static const SceneHandler onStopExchange_2 = &Scene::StopExchange;
static const SceneHandler onReceiveRequestedKind = &Scene::ReceiveRequestedKind;
static const SceneHandler onSendProductKind_2 = &Scene::SendProductKind;
static const SceneHandler onSendRequestedKind = &Scene::SendRequestedKind;
static const SceneHandler onShowExchangeShelf_2 = &Scene::ShowExchangeShelf;
static const SceneHandler onSendProduct = &Scene::SendProduct;
static const SceneHandler onStartWiiShelf = &Scene::StartWiiShelf;
static const SceneHandler onReceiveNewCatalog = &Scene::ReceiveNewCatalog;
static const SceneHandler onWaitForNewCatalog = &Scene::WaitForNewCatalog;
static const SceneHandler onCenterStep55_Wait_5 = &Scene::CenterStep55_Wait;
static const SceneHandler onShowSendResult = &Scene::ShowSendResult;
static const SceneHandler onContinueAfterSend = &Scene::ContinueAfterSend;
static const SceneHandler onReopenExchangeShelf = &Scene::ReopenExchangeShelf;
static const SceneHandler onReturnToConnectMenuFromWii_2 = &Scene::ReturnToConnectMenuFromWii;
static const SceneHandler onCancelPartnerSearch_7 = &Scene::CancelPartnerSearch;
static const SceneHandler onWaitForRequestAnswer = &Scene::WaitForRequestAnswer;
static const SceneHandler onResumeExchangeShelfStep = &Scene::ResumeExchangeShelfStep;
static const SceneHandler onLoadRequestedProduct = &Scene::LoadRequestedProduct;
static const SceneHandler onWaitForRequestedProduct = &Scene::WaitForRequestedProduct;
static const SceneHandler onShowRequestedProduct = &Scene::ShowRequestedProduct;
static const SceneHandler onStartRequestQuestion = &Scene::StartRequestQuestion;
static const SceneHandler onAskToGiveProduct = &Scene::AskToGiveProduct;
static const SceneHandler onUnpackStoreGame = &Scene::UnpackStoreGame;
static const SceneHandler onRefuseRequest = &Scene::RefuseRequest;
static const SceneHandler onCenterStep55_Wait_4 = &Scene::CenterStep55_Wait;
static const SceneHandler onReturnToShelfAfterGiving = &Scene::ReturnToShelfAfterGiving;
static const SceneHandler onSendProductKind = &Scene::SendProductKind;
static const SceneHandler onWaitForRefusalSent = &Scene::WaitForRefusalSent;
static const SceneHandler onStartReturnToShelf = &Scene::StartReturnToShelf;
static const SceneHandler onResetWiiCards = &Scene::ResetWiiCards;
static const SceneHandler onEndWiiConnection = &Scene::EndWiiConnection;
static const SceneHandler onReceiveProduct = &Scene::ReceiveProduct;
static const SceneHandler onStopExchange = &Scene::StopExchange;
static const SceneHandler onCheckReceivedProduct = &Scene::CheckReceivedProduct;
static const SceneHandler onFinishStoreReceive = &Scene::FinishStoreReceive;
static const SceneHandler onShowStockingShelf = &Scene::ShowStockingShelf;
static const SceneHandler onCenterStep474_Wait = &Scene::CenterStep474_Wait;
static const SceneHandler onConfirmStocking = &Scene::ConfirmStocking;
static const SceneHandler onReturnToConnectMenuFromWii = &Scene::ReturnToConnectMenuFromWii;
static const SceneHandler onKeepStocking = &Scene::KeepStocking;
static const SceneHandler onAcceptStocking_2 = &Scene::AcceptStocking;
static const SceneHandler onSaveStocking = &Scene::SaveStocking;
static const SceneHandler onSendStockingResult = &Scene::SendStockingResult;
static const SceneHandler onSendNewCatalog = &Scene::SendNewCatalog;
static const SceneHandler onStopExchangeAfterStocking = &Scene::StopExchangeAfterStocking;
static const SceneHandler onShowStockingResult = &Scene::ShowStockingResult;
static const SceneHandler onWaitForCatalogSent = &Scene::WaitForCatalogSent;
static const SceneHandler onConfirmWiiMenu = &Scene::ConfirmWiiMenu;
static const SceneHandler onJoinStartExchange = &Scene::JoinStartExchange;
static const SceneHandler onStepStoreGameRequest = &Scene::StepStoreGameRequest;
static const SceneHandler onAskEndWiiConnection = &Scene::AskEndWiiConnection;
static const SceneHandler onLeaveExchangeShelf = &Scene::LeaveExchangeShelf;
static const SceneHandler onShowStoreMenu_5 = &Scene::ShowStoreMenu;
static const SceneHandler onReturnAfterStocking = &Scene::ReturnAfterStocking;
static const SceneHandler onLeaveStockingShelf = &Scene::LeaveStockingShelf;
static const SceneHandler onStartStoreThumbDrag_10 = &Scene::StartStoreThumbDrag;
static const SceneHandler onSelectShipCard = &Scene::SelectShipCard;
static const SceneHandler onPressFooterButton_21 = &Scene::PressFooterButton;
static const SceneHandler onShowPartnerSearchFailed_2 = &Scene::ShowPartnerSearchFailed;
static const SceneHandler onShowStoreMenu_4 = &Scene::ShowStoreMenu;
static const SceneHandler onShowWfcMenuAfterStoreShelf = &Scene::ShowWfcMenuAfterStoreShelf;
static const SceneHandler onJoinWaitForAnswer = &Scene::JoinWaitForAnswer;
static const SceneHandler onReturnToStoreMenuFromShelf = &Scene::ReturnToStoreMenuFromShelf;
static const SceneHandler onWaitForStoreShelfExit = &Scene::WaitForStoreShelfExit;
static const SceneHandler onCancelPartnerSearch_6 = &Scene::CancelPartnerSearch;
static const SceneHandler onLeaveStoreShelf = &Scene::LeaveStoreShelf;
static const SceneHandler onAcceptStocking = &Scene::AcceptStocking;
static const SceneHandler onEnableStoreShelfButtons_2 = &Scene::EnableStoreShelfButtons;
static const SceneHandler onJoinAskPartner = &Scene::JoinAskPartner;
static const SceneHandler onWaitForDelivery = &Scene::WaitForDelivery;
static const SceneHandler onHideThemeDetails = &Scene::HideThemeDetails;
static const SceneHandler onJoinExchangeNames = &Scene::JoinExchangeNames;
static const SceneHandler onShowThemeDetails = &Scene::ShowThemeDetails;
static const SceneHandler onOpenStockingShelf = &Scene::OpenStockingShelf;
static const SceneHandler onReturnToExchangeShelfStep = &Scene::ReturnToExchangeShelfStep;
static const SceneHandler onEnableStoreShelfButtons = &Scene::EnableStoreShelfButtons;
static const SceneHandler onShowPartnerSearchFailed = &Scene::ShowPartnerSearchFailed;
static const SceneHandler onCloseStoreSort = &Scene::CloseStoreSort;
static const SceneHandler onOpenBioPage = &Scene::OpenBioPage;
static const SceneHandler onStopWiiExchangeAtShelf = &Scene::StopWiiExchangeAtShelf;
static const SceneHandler onSendWiiStockingResult = &Scene::SendWiiStockingResult;
static const SceneHandler onLeaveWiiStockingShelf = &Scene::LeaveWiiStockingShelf;
static const SceneHandler onSendWiiCatalog = &Scene::SendWiiCatalog;
static const SceneHandler onWaitForWiiCatalogSent = &Scene::WaitForWiiCatalogSent;
static const SceneHandler onSendWiiDone = &Scene::SendWiiDone;
static const SceneHandler onWaitForWiiDone = &Scene::WaitForWiiDone;
static const SceneHandler onCancelPartnerSearch_5 = &Scene::CancelPartnerSearch;
static const SceneHandler onShowConnectMenuPage = &Scene::ShowConnectMenuPage;
static const SceneHandler onShowWiiMenu_2 = &Scene::ShowWiiMenu;
static const SceneHandler onReadWiiAnswer = &Scene::ReadWiiAnswer;
static const SceneHandler onShowConnectMenu_3 = &Scene::ShowConnectMenu;
static const SceneHandler onLeaveWiiShipShelf = &Scene::LeaveWiiShipShelf;
static const SceneHandler onAskShipToWii = &Scene::AskShipToWii;
static const SceneHandler onStopWiiShipping_2 = &Scene::StopWiiShipping;
static const SceneHandler onStepBioRequest = &Scene::StepBioRequest;
static const SceneHandler onReturnAfterWiiLoss = &Scene::ReturnAfterWiiLoss;
static const SceneHandler onStartLeavingWiiShelf = &Scene::StartLeavingWiiShelf;
static const SceneHandler onWaitForWiiShelfFade = &Scene::WaitForWiiShelfFade;
static const SceneHandler onGiveProduct = &Scene::GiveProduct;
static const SceneHandler onShowWiiMenu = &Scene::ShowWiiMenu;
static const SceneHandler onShowConnectMenu_2 = &Scene::ShowConnectMenu;
static const SceneHandler onShipToWiiStep = &Scene::ShipToWiiStep;
static const SceneHandler onStopWiiShipping = &Scene::StopWiiShipping;
static const SceneHandler onTellWiiProductComes = &Scene::TellWiiProductComes;
static const SceneHandler onGuardWiiShipShelf_3 = &Scene::GuardWiiShipShelf;
static const SceneHandler onSendWiiKind = &Scene::SendWiiKind;
static const SceneHandler onSendWiiSize = &Scene::SendWiiSize;
static const SceneHandler onSendWiiProduct = &Scene::SendWiiProduct;
static const SceneHandler onWaitForWiiProductSent = &Scene::WaitForWiiProductSent;
static const SceneHandler onStartStoreReceive = &Scene::StartStoreReceive;
static const SceneHandler onRefusePartner = &Scene::RefusePartner;
static const SceneHandler onShowWiiStockingResult = &Scene::ShowWiiStockingResult;
static const SceneHandler onGuardWiiShipShelf_2 = &Scene::GuardWiiShipShelf;
static const SceneHandler onFinishWiiShipping = &Scene::FinishWiiShipping;
static const SceneHandler onWaitForWiiCatalog = &Scene::WaitForWiiCatalog;
static const SceneHandler onGuardWiiShipShelf = &Scene::GuardWiiShipShelf;
static const SceneHandler onWaitForShippingEnd = &Scene::WaitForShippingEnd;
static const SceneHandler onReturnToWiiShipShelf = &Scene::ReturnToWiiShipShelf;
static const SceneHandler onUpdateStoreShelf_3 = &Scene::UpdateStoreShelf;
static const SceneHandler onReturnToConnectMenuFromWfc = &Scene::ReturnToConnectMenuFromWfc;
static const SceneHandler onConfirmWfcMenu = &Scene::ConfirmWfcMenu;
static const SceneHandler onOpenWfcService = &Scene::OpenWfcService;
static const SceneHandler onUnlockWfcMenu_2 = &Scene::UnlockWfcMenu;
static const SceneHandler onOpenWfcSettings = &Scene::OpenWfcSettings;
static const SceneHandler onShowFriendRoster_7 = &Scene::ShowFriendRoster;
static const SceneHandler onResetWfcCards = &Scene::ResetWfcCards;
static const SceneHandler onOpenCrateOwnerPage = &Scene::OpenCrateOwnerPage;
static const SceneHandler onShowCrateOwnerPage_5 = &Scene::ShowCrateOwnerPage;
static const SceneHandler onRequestContestEntries = &Scene::RequestContestEntries;
static const SceneHandler onOpenStoreAfterDownload = &Scene::OpenStoreAfterDownload;
static const SceneHandler onStopStorageService = &Scene::StopStorageService;
static const SceneHandler onStartStoreFiles = &Scene::StartStoreFiles;
static const SceneHandler onRequestClosedFlag = &Scene::RequestClosedFlag;
static const SceneHandler onReadClosedFlag = &Scene::ReadClosedFlag;
static const SceneHandler onResumeStoreShelf = &Scene::ResumeStoreShelf;
static const SceneHandler onRequestContestFile = &Scene::RequestContestFile;
static const SceneHandler onRequestContestText = &Scene::RequestContestText;
static const SceneHandler onReadContestTextStep = &Scene::ReadContestTextStep;
static const SceneHandler onRequestListFiles = &Scene::RequestListFiles;
static const SceneHandler onSelectDsCard = &Scene::SelectDsCard;
static const SceneHandler onAcceptPartner = &Scene::AcceptPartner;
static const SceneHandler onLeaveStoreShelfOffline = &Scene::LeaveStoreShelfOffline;
static const SceneHandler onRequestThemeText_2 = &Scene::RequestThemeText;
static const SceneHandler onFinishStoreDownload_2 = &Scene::FinishStoreDownload;
static const SceneHandler onReadThemeText = &Scene::ReadThemeText;
static const SceneHandler onRequestThemeText = &Scene::RequestThemeText;
static const SceneHandler onFinishStoreDownload = &Scene::FinishStoreDownload;
static const SceneHandler onClearStoreStep = &Scene::ClearStoreStep;
static const SceneHandler onUnlockWfcMenu = &Scene::UnlockWfcMenu;
static const SceneHandler onSendRequestedSlot = &Scene::SendRequestedSlot;
static const SceneHandler onLeaveClosedStore = &Scene::LeaveClosedStore;
static const SceneHandler onOpenStorePage = &Scene::OpenStorePage;
static const SceneHandler onShowStoreMenu_3 = &Scene::ShowStoreMenu;
static const SceneHandler onUnlockWfcMenuB_2 = &Scene::UnlockWfcMenuB;
static const SceneHandler onUnlockWfcMenuB = &Scene::UnlockWfcMenuB;
static const SceneHandler onStartCrateOwnerPageStep = &Scene::StartCrateOwnerPageStep;
static const SceneHandler onPressCrateOwnerBack = &Scene::PressCrateOwnerBack;
static const SceneHandler onOpenChosenCrates = &Scene::OpenChosenCrates;
static const SceneHandler onUpdateCrateOwnerPage_3 = &Scene::UpdateCrateOwnerPage;
static const SceneHandler onLeaveCrateOwnerOffline_2 = &Scene::LeaveCrateOwnerOffline;
static const SceneHandler onResumeCrateOwnerPageB = &Scene::ResumeCrateOwnerPageB;
static const SceneHandler onLeaveCrateOwnerPage = &Scene::LeaveCrateOwnerPage;
static const SceneHandler onRefreshCrateFriends = &Scene::RefreshCrateFriends;
static const SceneHandler onFinishCrateCheck = &Scene::FinishCrateCheck;
static const SceneHandler onResetCrateOwnerCards = &Scene::ResetCrateOwnerCards;
static const SceneHandler onRequestCrateRecords = &Scene::RequestCrateRecords;
static const SceneHandler onRequestFriendCratePage = &Scene::RequestFriendCratePage;
static const SceneHandler onCopyShelfHeaders_2 = &Scene::CopyShelfHeaders;
static const SceneHandler onAcceptFriendCode_2 = &Scene::AcceptFriendCode;
static const SceneHandler onLeaveCrateOwnerOffline = &Scene::LeaveCrateOwnerOffline;
static const SceneHandler onCancelFriendCode_2 = &Scene::CancelFriendCode;
static const SceneHandler onOpenCratePage_2 = &Scene::OpenCratePage;
static const SceneHandler onShowCrateFriendPage_2 = &Scene::ShowCrateFriendPage;
static const SceneHandler onContinueAfterPartnerWasFirst = &Scene::ContinueAfterPartnerWasFirst;
static const SceneHandler onShowCratePage_2 = &Scene::ShowCratePage;
static const SceneHandler onStartCrateDoorAnimation = &Scene::StartCrateDoorAnimation;
static const SceneHandler onUpdateCrateOwnerPage_2 = &Scene::UpdateCrateOwnerPage;
static const SceneHandler onReturnToWfcMenu = &Scene::ReturnToWfcMenu;
static const SceneHandler onShowWfcMenu_8 = &Scene::ShowWfcMenu;
static const SceneHandler onUpdateCrateFriendPage = &Scene::UpdateCrateFriendPage;
static const SceneHandler onPressCrateFriendBack = &Scene::PressCrateFriendBack;
static const SceneHandler onPressFooterButton_20 = &Scene::PressFooterButton;
static const SceneHandler onBackFromWirelessRegister = &Scene::BackFromWirelessRegister;
static const SceneHandler onPressCrateFriend_2 = &Scene::PressCrateFriend;
static const SceneHandler onShowCrateOwnerPage_4 = &Scene::ShowCrateOwnerPage;
static const SceneHandler onSelectWarehouseCard = &Scene::SelectWarehouseCard;
static const SceneHandler onShowCrateOwnerPage_3 = &Scene::ShowCrateOwnerPage;
static const SceneHandler onShowWfcMenu_7 = &Scene::ShowWfcMenu;
static const SceneHandler onOpenCratePage = &Scene::OpenCratePage;
static const SceneHandler onPressComicCrate_2 = &Scene::PressComicCrate;
static const SceneHandler onFinishCrateDoorAnimation = &Scene::FinishCrateDoorAnimation;
static const SceneHandler onLeaveWirelessRegister = &Scene::LeaveWirelessRegister;
static const SceneHandler onLeaveCrateOffline_3 = &Scene::LeaveCrateOffline;
static const SceneHandler onStartCrateReceive = &Scene::StartCrateReceive;
static const SceneHandler onPressCrateFriendTab = &Scene::PressCrateFriendTab;
static const SceneHandler onStartCrateDelete = &Scene::StartCrateDelete;
static const SceneHandler onPressCrateDelete = &Scene::PressCrateDelete;
static const SceneHandler onCheckNewFriend = &Scene::CheckNewFriend;
static const SceneHandler onPressCrateShipOrReceive = &Scene::PressCrateShipOrReceive;
static const SceneHandler onFinishFriendExchange = &Scene::FinishFriendExchange;
static const SceneHandler onShowWfcMenuAfterCrate_2 = &Scene::ShowWfcMenuAfterCrate;
static const SceneHandler onPressStoreSort = &Scene::PressStoreSort;
static const SceneHandler onShowCrateOwnerPage_2 = &Scene::ShowCrateOwnerPage;
static const SceneHandler onShowCrateFriendPage = &Scene::ShowCrateFriendPage;
static const SceneHandler onShowWfcMenuAfterCrate = &Scene::ShowWfcMenuAfterCrate;
static const SceneHandler onStartBioDownload = &Scene::StartBioDownload;
static const SceneHandler onReturnToCrateOwnerPage = &Scene::ReturnToCrateOwnerPage;
static const SceneHandler onShowCrateOwnerPage = &Scene::ShowCrateOwnerPage;
static const SceneHandler onShowCrateShipShelf = &Scene::ShowCrateShipShelf;
static const SceneHandler onRequestCrateDelete = &Scene::RequestCrateDelete;
static const SceneHandler onFinishCrateDelete = &Scene::FinishCrateDelete;
static const SceneHandler onPressStoreRow = &Scene::PressStoreRow;
static const SceneHandler onPressStoreSortRow = &Scene::PressStoreSortRow;
static const SceneHandler onPressShelfOk = &Scene::PressShelfOk;
static const SceneHandler onResumeWifiDialogue_5 = &Scene::ResumeWifiDialogue;
static const SceneHandler onStartStoreThumbDrag_9 = &Scene::StartStoreThumbDrag;
static const SceneHandler onUpdateCratePage_3 = &Scene::UpdateCratePage;
static const SceneHandler onRequestCrateDownload = &Scene::RequestCrateDownload;
static const SceneHandler onPressFooterButton_19 = &Scene::PressFooterButton;
static const SceneHandler onStartStockProduct_2 = &Scene::StartStockProduct;
static const SceneHandler onStartStockProduct = &Scene::StartStockProduct;
static const SceneHandler onCancelPartnerSearch_4 = &Scene::CancelPartnerSearch;
static const SceneHandler onStockProduct = &Scene::StockProduct;
static const SceneHandler onPressTryCrateItem = &Scene::PressTryCrateItem;
static const SceneHandler onPressSkipCrateTry = &Scene::PressSkipCrateTry;
static const SceneHandler onFinishStockProduct = &Scene::FinishStockProduct;
static const SceneHandler onPressFooterButton_18 = &Scene::PressFooterButton;
static const SceneHandler onFinishShelfThenRunSecond = &Scene::FinishShelfThenRunSecond;
static const SceneHandler onShowCratePlacement_2 = &Scene::ShowCratePlacement;
static const SceneHandler onReturnToCrateFromShelf = &Scene::ReturnToCrateFromShelf;
static const SceneHandler onShowWfcMenuAfterCrateShelf = &Scene::ShowWfcMenuAfterCrateShelf;
static const SceneHandler onStartStoreThumbDrag_8 = &Scene::StartStoreThumbDrag;
static const SceneHandler onPressStoreScrollDown = &Scene::PressStoreScrollDown;
static const SceneHandler onFinishShelfThenRunThird_2 = &Scene::FinishShelfThenRunThird;
static const SceneHandler onShowCratePage = &Scene::ShowCratePage;
static const SceneHandler onPressFooterButton_17 = &Scene::PressFooterButton;
static const SceneHandler onPressFooterButton_16 = &Scene::PressFooterButton;
static const SceneHandler onSelectOwnCratesCard = &Scene::SelectOwnCratesCard;
static const SceneHandler onSelectPartner = &Scene::SelectPartner;
static const SceneHandler onUpdateCratePage_2 = &Scene::UpdateCratePage;
static const SceneHandler onPressRecordCrate_2 = &Scene::PressRecordCrate;
static const SceneHandler onRequestCrateItemTime = &Scene::RequestCrateItemTime;
static const SceneHandler onSelectReceiveCard = &Scene::SelectReceiveCard;
static const SceneHandler onPressFooterButton_15 = &Scene::PressFooterButton;
static const SceneHandler onScrollBoardScreens = &Scene::ScrollBoardScreens;
static const SceneHandler onCloseShelfAfterCrateShip = &Scene::CloseShelfAfterCrateShip;
static const SceneHandler onChooseSendBox = &Scene::ChooseSendBox;
static const SceneHandler onSendFriendRecord = &Scene::SendFriendRecord;
static const SceneHandler onOpenCrateShipShelf = &Scene::OpenCrateShipShelf;
static const SceneHandler onSelectGamesTab = &Scene::SelectGamesTab;
static const SceneHandler onFinishNoteSlide = &Scene::FinishNoteSlide;
static const SceneHandler onShowCratePlacement = &Scene::ShowCratePlacement;
static const SceneHandler onPressStoreMenuOk = &Scene::PressStoreMenuOk;
static const SceneHandler onPressFooterButton_14 = &Scene::PressFooterButton;
static const SceneHandler onResumeStoreMenu = &Scene::ResumeStoreMenu;
static const SceneHandler onLeaveStore = &Scene::LeaveStore;
static const SceneHandler onOpenStoreChoice = &Scene::OpenStoreChoice;
static const SceneHandler onFinishPageSlide = &Scene::FinishPageSlide;
static const SceneHandler onShowStoreShelf_3 = &Scene::ShowStoreShelf;
static const SceneHandler onShowChallengePage_3 = &Scene::ShowChallengePage;
static const SceneHandler onUpdateStoreMenu = &Scene::UpdateStoreMenu;
static const SceneHandler onGoForwardInNotice_2 = &Scene::GoForwardInNotice;
static const SceneHandler onShowWfcMenu_6 = &Scene::ShowWfcMenu;
static const SceneHandler onUpdateChallengePage = &Scene::UpdateChallengePage;
static const SceneHandler onPressChallengeBack = &Scene::PressChallengeBack;
static const SceneHandler onShowWfcMenu_5 = &Scene::ShowWfcMenu;
static const SceneHandler onLeaveChallengeOffline = &Scene::LeaveChallengeOffline;
static const SceneHandler onReturnToStoreMenuFromChallenge = &Scene::ReturnToStoreMenuFromChallenge;
static const SceneHandler onOpenChallengeNotice = &Scene::OpenChallengeNotice;
static const SceneHandler onWaitForWiiLink = &Scene::WaitForWiiLink;
static const SceneHandler onShowStoreMenu_2 = &Scene::ShowStoreMenu;
static const SceneHandler onShowStoreMenu = &Scene::ShowStoreMenu;
static const SceneHandler onPressChallengeNoticeBack = &Scene::PressChallengeNoticeBack;
static const SceneHandler onCenterStep237_Wait = &Scene::CenterStep237_Wait;
static const SceneHandler onShowNextChallengeNotice = &Scene::ShowNextChallengeNotice;
static const SceneHandler onOpenChallengeShelf = &Scene::OpenChallengeShelf;
static const SceneHandler onShowPreviousChallengeNotice = &Scene::ShowPreviousChallengeNotice;
static const SceneHandler onReturnToConnectMenu = &Scene::ReturnToConnectMenu;
static const SceneHandler onShowChallengeShelf = &Scene::ShowChallengeShelf;
static const SceneHandler onReturnToChallengeFromShelf = &Scene::ReturnToChallengeFromShelf;
static const SceneHandler onShowWfcMenuAfterChallengeShelf = &Scene::ShowWfcMenuAfterChallengeShelf;
static const SceneHandler onEndConnectionAfterLoss = &Scene::EndConnectionAfterLoss;
static const SceneHandler onPressEnterGame = &Scene::PressEnterGame;
static const SceneHandler onStartChallengeEntry = &Scene::StartChallengeEntry;
static const SceneHandler onShowChallengePage_2 = &Scene::ShowChallengePage;
static const SceneHandler onShowExchangeShelfPage = &Scene::ShowExchangeShelfPage;
static const SceneHandler onShowChallengePage = &Scene::ShowChallengePage;
static const SceneHandler onCloseShelfAfterEntry_2 = &Scene::CloseShelfAfterEntry;
static const SceneHandler onPackChallengeGame = &Scene::PackChallengeGame;
static const SceneHandler onReturnToBoxChoiceStep = &Scene::ReturnToBoxChoiceStep;
static const SceneHandler onUploadChallengeGame = &Scene::UploadChallengeGame;
static const SceneHandler onRequestChallengeEntryWrite = &Scene::RequestChallengeEntryWrite;
static const SceneHandler onRequestChallengeMarkWrite = &Scene::RequestChallengeMarkWrite;
static const SceneHandler onShowBoxChoice = &Scene::ShowBoxChoice;
static const SceneHandler onFadeOutThenRunSecond = &Scene::FadeOutThenRunSecond;
static const SceneHandler onCloseShelfAfterEntryError = &Scene::CloseShelfAfterEntryError;
static const SceneHandler onPressStoreReceive = &Scene::PressStoreReceive;
static const SceneHandler onPressStoreShelfBack = &Scene::PressStoreShelfBack;
static const SceneHandler onWatchPartnerRefusal = &Scene::WatchPartnerRefusal;
static const SceneHandler onUpdateStoreShelf_2 = &Scene::UpdateStoreShelf;
static const SceneHandler onWaitForProductSent = &Scene::WaitForProductSent;
static const SceneHandler onCloseShelfAfterEntry = &Scene::CloseShelfAfterEntry;
static const SceneHandler onHostWaitForPartner_2 = &Scene::HostWaitForPartner;
static const SceneHandler onCopyShelfHeaders = &Scene::CopyShelfHeaders;
static const SceneHandler onHostAskPartner = &Scene::HostAskPartner;
static const SceneHandler onFinishChallengeRequests = &Scene::FinishChallengeRequests;
static const SceneHandler onHostExchangeNames = &Scene::HostExchangeNames;
static const SceneHandler onUnselectPartners = &Scene::UnselectPartners;
static const SceneHandler onFinishChallengeEntry = &Scene::FinishChallengeEntry;
static const SceneHandler onRestartPartnerSearch_8 = &Scene::RestartPartnerSearch;
static const SceneHandler onSelectWiiCard = &Scene::SelectWiiCard;
static const SceneHandler onJoinHost = &Scene::JoinHost;
static const SceneHandler onShowWfcMenu_4 = &Scene::ShowWfcMenu;
static const SceneHandler onShowExchangeShelf = &Scene::ShowExchangeShelf;
static const SceneHandler onRestartPartnerSearch_7 = &Scene::RestartPartnerSearch;
static const SceneHandler onHostWaitForPartner = &Scene::HostWaitForPartner;
static const SceneHandler onReturnToChallengeAfterEntry = &Scene::ReturnToChallengeAfterEntry;
static const SceneHandler onStartPartnerSearch = &Scene::StartPartnerSearch;
static const SceneHandler onCancelPartnerSearch_3 = &Scene::CancelPartnerSearch;
static const SceneHandler onReturnToChallengeFromNotice = &Scene::ReturnToChallengeFromNotice;
static const SceneHandler onSwapGameCatalogs = &Scene::SwapGameCatalogs;
static const SceneHandler onUpdatePartnerList = &Scene::UpdatePartnerList;
static const SceneHandler onOnCaseTurned = &Scene::OnCaseTurned;
static const SceneHandler onPressChallengeNoticeNext = &Scene::PressChallengeNoticeNext;
static const SceneHandler onCenterStep186_Wait = &Scene::CenterStep186_Wait;
static const SceneHandler onFinishCrateReceive = &Scene::FinishCrateReceive;
static const SceneHandler onStartStoreThumbDrag_7 = &Scene::StartStoreThumbDrag;
static const SceneHandler onPressThemeDetails = &Scene::PressThemeDetails;
static const SceneHandler onOnShelfLoaded = &Scene::OnShelfLoaded;
static const SceneHandler onShowWfcMenuAfterChallenge = &Scene::ShowWfcMenuAfterChallenge;
static const SceneHandler onConnectToWii = &Scene::ConnectToWii;
static const SceneHandler onOnShelfLoadStart = &Scene::OnShelfLoadStart;
static const SceneHandler onPressChallengeEnter = &Scene::PressChallengeEnter;
static const SceneHandler onResumeStoreShelfAfterBio = &Scene::ResumeStoreShelfAfterBio;
static const SceneHandler onEnterBioPage = &Scene::EnterBioPage;
static const SceneHandler onUpdateStoreShelf = &Scene::UpdateStoreShelf;
static const SceneHandler onReturnToConnectMenuFromShelf = &Scene::ReturnToConnectMenuFromShelf;
static const SceneHandler onPressBioBack = &Scene::PressBioBack;
static const SceneHandler onReturnToStoreShelfFromBio = &Scene::ReturnToStoreShelfFromBio;
static const SceneHandler onShowStoreShelf_2 = &Scene::ShowStoreShelf;
static const SceneHandler onStartReturnAfterWiiLoss = &Scene::StartReturnAfterWiiLoss;
static const SceneHandler onShowStoreShelf = &Scene::ShowStoreShelf;
static const SceneHandler onReturnToWiiMenuStep = &Scene::ReturnToWiiMenuStep;
static const SceneHandler onReleaseStoreScrollArrow_2 = &Scene::ReleaseStoreScrollArrow;
static const SceneHandler onReleaseStoreScrollArrow = &Scene::ReleaseStoreScrollArrow;
static const SceneHandler onRepeatStoreScrollUp = &Scene::RepeatStoreScrollUp;
static const SceneHandler onCallUpdateTransferRecordScrollAnimation_2 = &Scene::CallUpdateTransferRecordScrollAnimation;
static const SceneHandler onCallUpdateTransferRecordScrollAnimation = &Scene::CallUpdateTransferRecordScrollAnimation;
static const SceneHandler onWaitForWiiStocking = &Scene::WaitForWiiStocking;
static const SceneHandler onReleaseStoreThumb = &Scene::ReleaseStoreThumb;
static const SceneHandler onDragStoreThumb = &Scene::DragStoreThumb;
static const SceneHandler onReleaseStoreScrollTrack_2 = &Scene::ReleaseStoreScrollTrack;
static const SceneHandler onShowWfcMenu_3 = &Scene::ShowWfcMenu;
static const SceneHandler onRepeatStoreTrackPage = &Scene::RepeatStoreTrackPage;
static const SceneHandler onPressFriendRosterBack = &Scene::PressFriendRosterBack;
static const SceneHandler onPressRosterTab = &Scene::PressRosterTab;
static const SceneHandler onSelectFriendRow = &Scene::SelectFriendRow;
static const SceneHandler onUnselectFriendRows = &Scene::UnselectFriendRows;
static const SceneHandler onShowWfcMenu_2 = &Scene::ShowWfcMenu;
static const SceneHandler onDeleteFriend = &Scene::DeleteFriend;
static const SceneHandler onReadWeeklyEnd = &Scene::ReadWeeklyEnd;
static const SceneHandler onRunFriendNamePage_3 = &Scene::RunFriendNamePage;
static const SceneHandler onRunWirelessRegisterPage = &Scene::RunWirelessRegisterPage;
static const SceneHandler onSortListFiles = &Scene::SortListFiles;
static const SceneHandler onStartShelfSave = &Scene::StartShelfSave;
static const SceneHandler onPressFriendRegisterCode = &Scene::PressFriendRegisterCode;
static const SceneHandler onPressRegisterWireless = &Scene::PressRegisterWireless;
static const SceneHandler onUpdateOkFromKeyboard = &Scene::UpdateOkFromKeyboard;
static const SceneHandler onLeaveStoreAfterError = &Scene::LeaveStoreAfterError;
static const SceneHandler onAcceptFriendName_2 = &Scene::AcceptFriendName;
static const SceneHandler onAcceptFriendName = &Scene::AcceptFriendName;
static const SceneHandler onCancelFriendName_2 = &Scene::CancelFriendName;
static const SceneHandler onShowFriendNameKeys = &Scene::ShowFriendNameKeys;
static const SceneHandler onShowFriendRoster_6 = &Scene::ShowFriendRoster;
static const SceneHandler onShowFriendRoster_5 = &Scene::ShowFriendRoster;
static const SceneHandler onRunFriendCodePage = &Scene::RunFriendCodePage;
static const SceneHandler onCancelFriendCode = &Scene::CancelFriendCode;
static const SceneHandler onAcceptFriendCode = &Scene::AcceptFriendCode;
static const SceneHandler onTurnCase_2 = &Scene::TurnCase;
static const SceneHandler onAnswerWifiYes = &Scene::AnswerWifiYes;
static const SceneHandler onPressFooterButton_13 = &Scene::PressFooterButton;
static const SceneHandler onShowFriendRoster_4 = &Scene::ShowFriendRoster;
static const SceneHandler onRunFriendNamePage_2 = &Scene::RunFriendNamePage;
static const SceneHandler onReopenCodeKeyboard = &Scene::ReopenCodeKeyboard;
static const SceneHandler onOpenFriendCrate = &Scene::OpenFriendCrate;
static const SceneHandler onRunWifiDialogue_8 = &Scene::RunWifiDialogue;
static const SceneHandler onLeaveCrateFriendsOffline = &Scene::LeaveCrateFriendsOffline;
static const SceneHandler onStartFriendExchange = &Scene::StartFriendExchange;
static const SceneHandler onPressCrateBack = &Scene::PressCrateBack;
static const SceneHandler onShowWifiDialogueError_2 = &Scene::ShowWifiDialogueError;
static const SceneHandler onPressCrateFriend = &Scene::PressCrateFriend;
static const SceneHandler onTurnCase = &Scene::TurnCase;
static const SceneHandler onRunWifiDialogue_7 = &Scene::RunWifiDialogue;
static const SceneHandler onRunWifiDialogue_6 = &Scene::RunWifiDialogue;
static const SceneHandler onReturnToCrateChoice_2 = &Scene::ReturnToCrateChoice;
static const SceneHandler onEndFriendExchange = &Scene::EndFriendExchange;
static const SceneHandler onStartStoreThumbDrag_6 = &Scene::StartStoreThumbDrag;
static const SceneHandler onCloseWhenLinkOff = &Scene::CloseWhenLinkOff;
static const SceneHandler onShowFriendRoster_3 = &Scene::ShowFriendRoster;
static const SceneHandler onPressShelfBack = &Scene::PressShelfBack;
static const SceneHandler onResumeCratePage = &Scene::ResumeCratePage;
static const SceneHandler onRefreshCrateAfterDelete = &Scene::RefreshCrateAfterDelete;
static const SceneHandler onLeaveShelf = &Scene::LeaveShelf;
static const SceneHandler onPressBigNameTab = &Scene::PressBigNameTab;
static const SceneHandler onRunWifiDialogue_5 = &Scene::RunWifiDialogue;
static const SceneHandler onStepWifiProgress_2 = &Scene::StepWifiProgress;
static const SceneHandler onSelectFriendSettingsCard = &Scene::SelectFriendSettingsCard;
static const SceneHandler onPressFooterButton_12 = &Scene::PressFooterButton;
static const SceneHandler onFinishShelfThenRunThird = &Scene::FinishShelfThenRunThird;
static const SceneHandler onLeaveCrateOffline_2 = &Scene::LeaveCrateOffline;
static const SceneHandler onStartCrateShip = &Scene::StartCrateShip;
static const SceneHandler onPressStoreGames = &Scene::PressStoreGames;
static const SceneHandler onPressGameCrate = &Scene::PressGameCrate;
static const SceneHandler onSelectHost = &Scene::SelectHost;
static const SceneHandler onPressComicCrate = &Scene::PressComicCrate;
static const SceneHandler onPressRecordCrate = &Scene::PressRecordCrate;
static const SceneHandler onSelectRecordsTab = &Scene::SelectRecordsTab;
static const SceneHandler onChooseCatalogBox = &Scene::ChooseCatalogBox;
static const SceneHandler onPressThemeFlag_2 = &Scene::PressThemeFlag;
static const SceneHandler onPressStoreMenuBack = &Scene::PressStoreMenuBack;
static const SceneHandler onGoForwardInNotice = &Scene::GoForwardInNotice;
static const SceneHandler onRunLinkStep = &Scene::RunLinkStep;
static const SceneHandler onCloseWindowAfterDelay = &Scene::CloseWindowAfterDelay;
static const SceneHandler onShowWfcMenuAfterStore = &Scene::ShowWfcMenuAfterStore;
static const SceneHandler onShowPreviousNoticePage = &Scene::ShowPreviousNoticePage;
static const SceneHandler onShowConnectMenu = &Scene::ShowConnectMenu;
static const SceneHandler onRunWifiStep = &Scene::RunWifiStep;
static const SceneHandler onResetStoreMenuChoice = &Scene::ResetStoreMenuChoice;
static const SceneHandler onPressStoreScrollTrack = &Scene::PressStoreScrollTrack;
static const SceneHandler onRunPlainStep = &Scene::RunPlainStep;
static const SceneHandler onLeaveStoreMenuOffline = &Scene::LeaveStoreMenuOffline;
static const SceneHandler onPressThemeTab = &Scene::PressThemeTab;
static const SceneHandler onPressThemeFlag = &Scene::PressThemeFlag;
static const SceneHandler onSelectComicsTab = &Scene::SelectComicsTab;
static const SceneHandler onReturnToCrateChoice = &Scene::ReturnToCrateChoice;
static const SceneHandler onPressFooterButton_11 = &Scene::PressFooterButton;
static const SceneHandler onUpdateCratePage = &Scene::UpdateCratePage;
static const SceneHandler onStartLeaveShelf = &Scene::StartLeaveShelf;
static const SceneHandler onPressStoreChallenge = &Scene::PressStoreChallenge;
static const SceneHandler onStartStoreThumbDrag_5 = &Scene::StartStoreThumbDrag;
static const SceneHandler onPressFooterButton_10 = &Scene::PressFooterButton;
static const SceneHandler onRunWifiDialogue_4 = &Scene::RunWifiDialogue;
static const SceneHandler onStartStoreThumbDrag_4 = &Scene::StartStoreThumbDrag;
static const SceneHandler onSelectFriendCratesCard = &Scene::SelectFriendCratesCard;
static const SceneHandler onLeaveCrateOffline = &Scene::LeaveCrateOffline;
static const SceneHandler onStartStoreThumbDrag_3 = &Scene::StartStoreThumbDrag;
static const SceneHandler onPressFooterButton_9 = &Scene::PressFooterButton;
static const SceneHandler onResumeWifiDialogue_4 = &Scene::ResumeWifiDialogue;
static const SceneHandler onRunWifiDialogue_3 = &Scene::RunWifiDialogue;
static const SceneHandler onPressStoreScrollUp = &Scene::PressStoreScrollUp;
static const SceneHandler onPressFooterButton_8 = &Scene::PressFooterButton;
static const SceneHandler onPressFooterButton_7 = &Scene::PressFooterButton;
static const SceneHandler onRunWifiDialogue_2 = &Scene::RunWifiDialogue;
static const SceneHandler onReturnToFriendList = &Scene::ReturnToFriendList;
static const SceneHandler onShowWfcMenu = &Scene::ShowWfcMenu;
static const SceneHandler onCenterStep55_Wait_3 = &Scene::CenterStep55_Wait;
static const SceneHandler onPressFooterButton_6 = &Scene::PressFooterButton;
static const SceneHandler onPressFooterButton_5 = &Scene::PressFooterButton;
static const SceneHandler onShowFriendRoster_2 = &Scene::ShowFriendRoster;
static const SceneHandler onPressFooterButton_4 = &Scene::PressFooterButton;
static const SceneHandler onRunOnPartnerWhenAccepted = &Scene::RunOnPartnerWhenAccepted;
static const SceneHandler onShowBioPage = &Scene::ShowBioPage;
static const SceneHandler onWaitRefusalSent = &Scene::WaitRefusalSent;
static const SceneHandler onReturnToStoreShelfFromPlacement = &Scene::ReturnToStoreShelfFromPlacement;
static const SceneHandler onRestartPartnerSearch_6 = &Scene::RestartPartnerSearch;
static const SceneHandler onCloseRefusalWindow = &Scene::CloseRefusalWindow;
static const SceneHandler onShowRefusedByPlayer = &Scene::ShowRefusedByPlayer;
static const SceneHandler onReadWiiStocking = &Scene::ReadWiiStocking;
static const SceneHandler onCenterStep55_Wait_2 = &Scene::CenterStep55_Wait;
static const SceneHandler onReleaseStoreScrollTrack = &Scene::ReleaseStoreScrollTrack;
static const SceneHandler onRestartPartnerSearch_5 = &Scene::RestartPartnerSearch;
static const SceneHandler onShowRefusedByPartner = &Scene::ShowRefusedByPartner;
static const SceneHandler onCenterStep55_Wait = &Scene::CenterStep55_Wait;
static const SceneHandler onRunFriendNamePage = &Scene::RunFriendNamePage;
static const SceneHandler onRestartPartnerSearch_4 = &Scene::RestartPartnerSearch;
static const SceneHandler onAskDeleteFriend = &Scene::AskDeleteFriend;
static const SceneHandler onShowLinkError = &Scene::ShowLinkError;
static const SceneHandler onCancelFriendName = &Scene::CancelFriendName;
static const SceneHandler onRunWifiDialogue = &Scene::RunWifiDialogue;
static const SceneHandler onShowWifiDialogueError = &Scene::ShowWifiDialogueError;
static const SceneHandler onResumeWifiDialogue_3 = &Scene::ResumeWifiDialogue;
static const SceneHandler onResumeWifiDialogue_2 = &Scene::ResumeWifiDialogue;
static const SceneHandler onAnswerWifiOk = &Scene::AnswerWifiOk;
static const SceneHandler onPressFooterButton_3 = &Scene::PressFooterButton;
static const SceneHandler onAnswerWifiNo = &Scene::AnswerWifiNo;
static const SceneHandler onResumeWifiDialogue = &Scene::ResumeWifiDialogue;
static const SceneHandler onRegisterPartner = &Scene::RegisterPartner;
static const SceneHandler onPressPartnerOk = &Scene::PressPartnerOk;
static const SceneHandler onStepWifiProgress = &Scene::StepWifiProgress;
static const SceneHandler onShowFriendRoster = &Scene::ShowFriendRoster;
static const SceneHandler onSelectWfcCard = &Scene::SelectWfcCard;
static const SceneHandler onShowFriendCodeKeys = &Scene::ShowFriendCodeKeys;
static const SceneHandler onUpdateCrateOwnerPage = &Scene::UpdateCrateOwnerPage;
static const SceneHandler onPressFooterButton_2 = &Scene::PressFooterButton;
static const SceneHandler onPressFooterButton = &Scene::PressFooterButton;
static const SceneHandler onFinishLinkError = &Scene::FinishLinkError;
static const SceneHandler onStartStoreThumbDrag_2 = &Scene::StartStoreThumbDrag;
static const SceneHandler onSelectWfcSettingsCard = &Scene::SelectWfcSettingsCard;
#pragma force_active reset

#pragma define_section TABLE_02206c38 ".wwdata.02206c38" abs32 RW
#pragma section TABLE_02206c38 begin
extern "C" { const LayoutRecord gNoticeLayouts[] = {
  {0x20, 128, 46, 0, 0, {34, 0, 0, 0}, -1, -1, 0, 0},
  {0x20, 128, 80, 0, 0, {126, 0, 0, 0}, -1, -1, 0, 0},
  {0x20, 128, 64, 0, 0, {207, 0, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02206c38 end

#pragma define_section TABLE_02206928 ".wwdata.02206928" abs32 RW
#pragma section TABLE_02206928 begin
extern "C" { const LayoutRecord gShelfInfoLayouts[] = {
  {0x20, 25, 60, 0, 0, {51, 0, 0, 0}, -1, -1, 0, 0},
  {0x20, 25, 60, 0, 0, {203, 0, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02206928 end

#pragma define_section TABLE_02206cf8 ".wwdata.02206cf8" abs32 RW
#pragma section TABLE_02206cf8 begin
extern "C" { const LayoutRecord gTitleLayouts[] = {
  {0x10, 40, 13, 0, 0, {121, 0, 0, 0}, -1, -1, 0, 0},
  {0x10, 239, 12, 12, 8, {171, 172, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onTurnCase_2)},
  {0x10, 239, 12, 12, 8, {113, 114, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onTurnCase)},
}; }
#pragma section TABLE_02206cf8 end

#pragma define_section TABLE_02207070 ".wwdata.02207070" abs32 RW
#pragma section TABLE_02207070 begin
extern "C" { const LayoutRecord gFooterButtonLayouts[] = {
  {0x10, 16, 177, 10, 10, {44, 45, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressFooterButton_15)},
  {0x10, 32, 177, 29, 16, {55, 56, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressFooterButton_21)},
  {0x10, 224, 177, 29, 16, {59, 60, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_5)},
  {0x10, 224, 177, 29, 16, {113, 114, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_9)},
  {0x10, 224, 177, 29, 16, {115, 116, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_13)},
  {0x10, 224, 177, 29, 16, {63, 64, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_3)},
  {0x10, 224, 177, 29, 16, {61, 62, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton)},
  {0x10, 160, 177, 29, 16, {65, 66, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_6)},
  {0x10, 224, 177, 29, 16, {69, 70, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_7)},
  {0x10, 112, 177, 41, 16, {71, 72, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_23)},
  {0x10, 212, 177, 41, 16, {73, 74, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_18)},
  {0x10, 215, 177, 39, 16, {117, 118, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_17)},
  {0x10, 128, 177, 43, 16, {175, 176, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_11)},
  {0x10, 224, 177, 29, 16, {75, 76, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_4)},
  {0x10, 32, 177, 29, 16, {77, 78, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_8)},
  {0x10, 32, 177, 29, 16, {52, 53, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressFooterButton_2)},
  {0x10, 224, 177, 29, 16, {58, 59, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_12)},
  {0x10, 128, 177, 40, 16, {62, 63, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_19)},
  {0x10, 224, 177, 29, 16, {56, 57, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_16)},
  {0x10, 224, 177, 29, 16, {60, 61, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_10)},
  {0x10, 224, 177, 29, 16, {66, 67, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_24)},
  {0x10, 32, 177, 29, 16, {68, 69, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_20)},
  {0x10, 215, 177, 39, 16, {64, 65, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressFooterButton_22)},
}; }
#pragma section TABLE_02207070 end

#pragma define_section TABLE_02207c30 ".wwdata.02207c30" abs32 RW
#pragma section TABLE_02207c30 begin
extern "C" { const LayoutRecord gCardLayouts[] = {
  {0x10, 128, 30, 0, 0, {112, 0, 0, 0}, -1, -1, 0, 0},
  {0x10, 128, 50, 0, 0, {0, 0, 0, 0}, -1, -1, 0, 0},
  {0x10, 70, 96, 24, 32, {85, 86, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectWiiCard)},
  {0x10, 128, 96, 24, 32, {87, 88, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectDsCard)},
  {0x10, 186, 96, 24, 32, {89, 90, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectWfcCard)},
  {0x10, 167, 96, 24, 32, {105, 106, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectShipCard)},
  {0x10, 89, 96, 24, 32, {103, 104, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectReceiveCard)},
  {0x10, 63, 96, 24, 32, {95, 96, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectWarehouseCard)},
  {0x10, 120, 96, 24, 32, {101, 102, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectStoreCard)},
  {0x10, 183, 113, 32, 13, {93, 94, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectWfcSettingsCard)},
  {0x10, 183, 79, 32, 13, {91, 92, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectFriendSettingsCard)},
  {0x10, 128, 80, 80, 16, {97, 98, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectOwnCratesCard)},
  {0x10, 128, 120, 80, 16, {99, 100, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectFriendCratesCard)},
  {0x10, 9, 9, 0, 0, {133, 134, 0, 0}, -1, -1, 0, 0},
  {0x10, 56, 66, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressGameCrate)},
  {0x10, 128, 66, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRecordCrate)},
  {0x10, 200, 66, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressComicCrate_2)},
  {0x10, 56, 126, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressGameCrate_2)},
  {0x10, 128, 126, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRecordCrate_2)},
  {0x10, 200, 126, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressComicCrate)},
  {0x10, 66, 92, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 138, 92, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 210, 92, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 66, 152, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 138, 152, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 210, 152, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02207c30 end

#pragma define_section TABLE_022069a8 ".wwdata.022069a8" abs32 RW
#pragma section TABLE_022069a8 begin
extern "C" { const LayoutRecord gPartnerRowLayouts[] = {
  {0x10, 128, 70, 60, 8, {109, 109, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectPartner)},
  {0x10, 128, 70, 60, 8, {110, 110, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectHost)},
}; }
#pragma section TABLE_022069a8 end

#pragma define_section TABLE_02206794 ".wwdata.02206794" abs32 RW
#pragma section TABLE_02206794 begin
extern "C" { const LayoutRecord gCenterFriendRowLayout[] = {
  {0x10, 96, 64, 36, 8, {160, 159, 170, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressCrateFriend)},
}; }
#pragma section TABLE_02206794 end

#pragma define_section TABLE_022067d4 ".wwdata.022067d4" abs32 RW
#pragma section TABLE_022067d4 begin
extern "C" { const LayoutRecord gCenterFriendTabLayout[] = {
  {0x10, 42, 147, 10, 10, {144, 145, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressCrateFriendTab)},
}; }
#pragma section TABLE_022067d4 end

#pragma define_section TABLE_02206a28 ".wwdata.02206a28" abs32 RW
#pragma section TABLE_02206a28 begin
extern "C" { const LayoutRecord gChoiceLayouts[] = {
  {0x10, 79, 91, 40, 28, {120, 120, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onChooseSendBox)},
  {0x10, 186, 91, 40, 28, {119, 119, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onChooseCatalogBox)},
}; }
#pragma section TABLE_02206a28 end

#pragma define_section TABLE_02206814 ".wwdata.02206814" abs32 RW
#pragma section TABLE_02206814 begin
extern "C" { const LayoutRecord gCenterFriendTabNumberLayout[] = {
  {0x10, 42, 147, 0, 0, {146, 0, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02206814 end

#pragma define_section TABLE_02206db8 ".wwdata.02206db8" abs32 RW
#pragma section TABLE_02206db8 begin
extern "C" { const LayoutRecord gKindTabLayouts[] = {
  {0x10, 103, 11, 24, 10, {124, 126, 125, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectGamesTab)},
  {0x10, 152, 11, 24, 10, {127, 129, 128, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectRecordsTab)},
  {0x10, 201, 11, 24, 10, {130, 132, 131, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectComicsTab)},
}; }
#pragma section TABLE_02206db8 end

#pragma define_section TABLE_02207630 ".wwdata.02207630" abs32 RW
#pragma section TABLE_02207630 begin
extern "C" { const LayoutRecord gStoreSpriteLayouts[] = {
  {0x10, 128, 74, 80, 16, {98, 99, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressStoreGames)},
  {0x10, 128, 128, 80, 16, {100, 101, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressStoreChallenge)},
  {0x10, 76, 48, 16, 12, {70, 71, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressThemeFlag)},
  {0x10, 33, 48, 16, 12, {70, 71, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressThemeFlag_2)},
  {0x10, 36, 42, 24, 9, {72, 73, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressStoreSort)},
  {0x10, 212, 71, 36, 8, {74, 75, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressThemeDetails)},
  {0x10, 48, 26, 39, 8, {78, 79, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressWeeklyTab)},
  {0x10, 133, 26, 47, 8, {80, 81, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBigNameTab)},
  {0x10, 213, 26, 34, 8, {82, 83, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressThemeTab)},
  {0x10, 105, 43, 0, 0, {84, 84, 0, 0}, -1, -1, 0, 0},
  {0x10, 242, 116, 11, 36, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPressStoreScrollTrack)},
  {0x10, 242, 63, 11, 11, {103, 104, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onPressStoreScrollUp)},
  {0x10, 242, 156, 11, 11, {105, 106, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onPressStoreScrollDown)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_6)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_10)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_2)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_11)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_7)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_4)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_5)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_9)},
  {0x10, 242, 84, 11, 5, {107, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_3)},
  {0x10, 242, 88, 11, 5, {109, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartStoreThumbDrag_8)},
}; }
#pragma section TABLE_02207630 end

#pragma define_section TABLE_02206854 ".wwdata.02206854" abs32 RW
#pragma section TABLE_02206854 begin
extern "C" { const LayoutRecord gStoreRowLayouts[] = {
  {0x10, 0, 0, 0, 20, {95, 95, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressStoreRow)},
}; }
#pragma section TABLE_02206854 end

#pragma define_section TABLE_02206894 ".wwdata.02206894" abs32 RW
#pragma section TABLE_02206894 begin
extern "C" { const LayoutRecord gSortRowLayouts[] = {
  {0x10, 0, 0, 43, 7, {89, 89, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressStoreSortRow)},
}; }
#pragma section TABLE_02206894 end
