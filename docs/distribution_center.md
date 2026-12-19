# The Distribution Center (ov005)

Scene mode 7, class `CCenter`: sending creations to a friend's DS or a Wii
and receiving theirs, the Warehouse's Storage Crates, the NinSoft Store with
its design challenges, and the friend roster. Nintendo's servers for the last
three closed in 2014. Texts are bank 7, `MesgCenterW`
(`python scripts/messages.py bank 7`), graphics `Menu/Center`.

Types: [center.h](../include/wwdiy/center.h) (`CenterScene`, the steps and
the work data), [center_calls.h](../include/wwdiy/center_calls.h) (shared
routines), [center_exchange.h](../include/wwdiy/center_exchange.h) (the link
and Wi-Fi side) and
[transfer_worker.h](../include/wwdiy/transfer_worker.h) (the network worker).
All of this was read from the code and texts; the online parts cannot be
watched running.

## Screens

Top screen: the Center's hall (CenterRoom) with the sign, the girl in the yellow shirt who says what a card does, a lorry, the signal strength; the case of the product chosen; a notice board. During a transfer it shows a street and a river (CenterBldg2) which a carrier crosses with a box.
Touch screen: a clipboard with cards; `cards[26]`, the red frame `selectionMarks`, 23 footer buttons (enum CenterButton).

1. **Wireless Communication Notice** (`ShowWirelessNotice`): 2 pages, 0x0700B0/B1. Opens by itself until read (gSaveRecord2000 + 0xB1F = 2), later from its button.
2. **First menu** "Connect with...?" (`ShowConnectMenu`): Wii, DS, WFC.
3. **DS** (`ShowPartnerList`): three names and "Be the Host"; both sides swap the headers of all products (3 x 0x5B00 bytes); friendConnections +1. **Box choice** (`ShowBoxChoice`): the box "Send" or the partner's catalog "View". **Exchange shelf** (`ShowExchangeShelf`): own products -> "Send {11}?", his -> "Request {11}?".
4. **Wii** (WarioWare: D.I.Y. Showcase; `SearchForWii`, `ShowWiiMenu`): Ship or Receive, wiiConnections +1.
5. **WFC** (`ShowWfcMenu`): Warehouse, NinSoft Store (both connect first), WFC Settings (scene mode 8, returns with gCenterEntry 2), Friend Settings (`ShowFriendRoster`).
6. **Warehouse menu** (`ShowCrateOwnerPage`): Your Crates / Friend Crates. The rest is in i_center2_notes.md.

### How it runs
- Pages are routines (scene, show, enter, moving), see center_calls.h. `SetPage` (021fbcd8) changes behind a fade, `SlideToPage` (021fbd50) by sliding.
- `requestStep` is what an exchange waits for; `StartLinkStep` (021fc26c) installs it. `WatchLink` (021fff34) says what happens when the partner is lost. `linkFailed` is set on anything unexpected.
- Commands are one byte (enum CenterLinkCommand) on handle pair commandOut/commandIn, port 12; data goes over dataOut/dataIn.

Sender: SEND -> partner YES -> `SendProductKind` -> `SendProduct` (checksums, whole product) -> `WaitForProductSent` -> `ReceiveNewCatalog` (first `accepted`) -> `WaitForNewCatalog` -> `ShowSendResult` (productsSentToFriends +1).
Receiver: `BeginReceiving` -> `ReceiveProduct` -> `CheckReceivedProduct` -> `WaitForDelivery` -> `ShowStockingShelf` -> `ConfirmStocking` (keep, swap out, return) -> `SaveStocking` -> `SendStockingResult` -> `SendNewCatalog` -> `WaitForCatalogSent` -> `ShowStockingResult`.
Request: REQUEST -> YES (arrived), slot, kind -> `LoadRequestedProduct` -> `AskToGiveProduct` "{0} wants this product!" -> YES/NO.
Both at once: the host's command wins; the other is told "...just one step ahead!" (partnerWasFirst, tellRequestWasFirst).
Receive from Wii: 6 -> SEND or NO -> kind, size -> product -> shelf -> 7 kept / 8 returned / 9 kept, the last two followed by the own catalog.
Ship to Wii: SEND, kind, size (0x10000, 0x2000, 0x3800), product -> "Place the product on the shelf on the Wii." -> 7/8/9.
Store download: order in `BeginStoreDownload` (files closed, w_end, c, head, t and CTnnn.txt).

### Main fields of CenterScene (0x4BBC0 bytes)
| Offset | Field | Meaning |
| --- | --- | --- |
| 0x2544 | nextPage | page being changed to |
| 0x2588 | requestStep | step of an exchange or download |
| 0x25AA | sending | own shelf (1) or partner's catalog (0) |
| 0x25AD-B4 | requestOpen ... answeringRequest | state of a question to the partner |
| 0x25B8-C4 | productKind, productSpace, productSlot, accepted | sent as they are, 4 bytes each |
| 0x25E4-F0 | connection, wiiChoice, wfcChoice, storeChoice | the menus' choices |
| 0x25FC-2621 | deliveryRoute ... | the carrier on the top screen |
| 0x28D54 | footerCallbacks[23] | what the footer buttons do |
| 0x28E7C | link | CenterLink, 0x128 bytes |
| 0x28EA4 | catalogs | the partner's headers, 3 x 0x5B00 |
Constructor, LoadCenterScreen and the destructor name every member; CCenter's vtable slots: 2 first entry, 5 update, 9 draw, 12 exit, 13 return.

## Warehouse and NinSoft Store

### How pages work (shared by the whole screen)
- A page is a function (scene, show, first, prepare): show 1 enters, 0 leaves; `first` = entered from the page above (nothing selected yet), else returned to. SetPage / SlideToPage switch pages through `nextPage`.
- A page's step runs from base.control.step (SetCenterStep). Steps watch the connection with ShowWifiErrorWhenClosed(offline, retry).
- A request is a "please wait" window (StartWifiStep) with `requestStep`, a chain of steps that each set the next; the window's callback (ShowPendingWifiError first) ends it. A step that finds bad data sets CenterWork.failed.
- Buttons, steps and pages are entries of one table of member pointers at 0x02204fa0 (2-660): enum CenterStep and gCenterStep* in center.h.

### Warehouse (Storage Crates)
1. Choice "Your Crates" / "Friends' Crates" -> OpenChosenCrates: "Checking contents of the Storage Crates..." (0x070047). Own: one search for the player's records. Friends: five owners per search, up to 50 friends. Results are kept, so it is asked once per visit (ownCrateChecked, friendCratesChecked).
2. Friends: ShowCrateFriendPage, five a page. A friend who has not registered the player cannot be chosen (0x070042/44).
3. ShowCratePage: 2 slots each for games, records, comics; the doors open with an animation. A balloon shows the upload date (server time, US Pacific). Own crate: Ship (empty slot), Receive (not on the shelf any more), Delete; "#Shipped" shows the number of downloads. Friend's crate: Receive.
   Hidden: in a friend's crate SELECT+Down+L+R+X shows the product's record and file numbers.
4. Ship: shelf -> "Ship {11} to the Storage Crate?" -> search the slot's record, pack, upload the file, write the record (update or create), ask for the file's time. Gives medal 104 "Shipped to Storage Crate!".
5. Receive: download, unpack on a thread, header and checksums -> "Try this out?" -> yes plays it (the Center comes back by gCenterEntry), no puts it on the shelf by hand.
6. Delete: the record stays; m_enable = 0, m_file_id = 0.

### NinSoft Store
1. ShowStoreMenu: "Games" / "Design Challenge", with news of the last 7 days (0x0700aa-ad) or "Currently closed.".
2. ShowStoreShelf: tabs Weekly Games (100), Big Name Games (30), Theme Games (2 themes x 48). StepStoreDownload fetches a tab's list file on first view and checks two games a frame ("Now Loading" marks). "NEW" for 7 days; "Out of Stock" for a bad header, a date not come or a last day passed. Sort window: Newest, Oldest, By Title/Big Name (key columns made from Center_Sort.txt). Own scroll bar code (arrows, track, thumb).
3. Receive: file WBnnn, FBnnn or TBnnn_nnn (RequestStoreGame), then as with crates.
4. Big Name Bio: the same FB file; its first 0x11F4 bytes are portrait (7x8 tiles, 256 colours), palette at 0xE00, text at 0x1000 (nine lines).
5. Design challenge: theme, dates, time left (ShowChallengePage) -> a two-page notice (0x07009b/9c) -> shelf of games -> "Enter {11} in the design challenge?" -> upload, entry record and mark in "contest_us". One entry per theme: the mark, or SaveRecord 0x2D7F (theme number). Counts challengesEntered (0x2CC8).
6. Closing the shelf waits a second behind "Please wait!".

### Friend roster
ShowFriendRoster (021f78ac): the list and the player's own friend code on the top screen; works offline (worker storage without its thread).

## Pages, partner search, roster, delivery

- **Pages.** A page is a member function (show, first, prepare) in `page`/`nextPage`. `SlideToPage` slides the board out, `ChangePage` calls the old page with show 0 and the new one with show 1, the board slides in and `onPageShown` runs. `SetPage` does it at once. One step at a time runs each frame (`SetCenterStep`); steps wait while a page change is pending (`CanRunStep`).
- **Waiting windows.** `StartPlainStep`, `StartLinkStep`, `StartWifiStep` run `requestStep` each frame until it clears itself; the window stays at least 60 frames. The last two also stop for errors of the wireless link / of Nintendo WFC.
- **Friend roster** (Nintendo WFC > friend settings): 10 tabs of 5 entries. Ring = the friend registered this player too, "?" = not yet, "NEW" = empty. A friend: Delete, Change (name, then back). Empty: by code (name page, 12-digit code page, `AcceptFriendCode`) or wirelessly. Stored in the save record at 0x5C (user data), 0x9C (own record), 0xA8 (friends), 0x300 (names).
- **Registering wirelessly**: partner search, then both send name, exchange token, friend record and their result (0 new, 4 known). `RegisterPartner` adds, refreshes or removes double entries: "Registered to friend roster!" or "{0} was already registered as #{1}".
- **Partner search** (`OpenPartnerSearch`; catalogs and registration): lists up to three hosts by the name in their beacon, and "Be the Host". Host: "Searching for someone to connect with..."; child: "Please wait!". Names cross, the question is asked ("Exchange catalogs with {0}?"), the answers are commands 3 yes / 4 no. A refusal or an error returns to the search.
- **Shelf page** (`RunShelfPage`): choose a product to ship to a crate, or stock a received one: it waits in the extra slot and is dragged to the shelf; "The product in the hand will be deleted. Is this OK?" if it is still in the hand on OK.
- **Delivery**: top screen, street; a carrier walks as far as deliveryDone/deliveryTotal says. 8 routes in `gCenterDeliveries`. An error makes it fall.
- **Wi-Fi dialogue** (`RunWifiDialogue`): shows the worker's events: OK notice, yes/no question or progress window; texts 0x70052-0x7005d are event codes 1-12; "user data changed" is answered by saving. Then onOnline or onOffline. Errors: 0x7005d + class 1-14 with "(Error Code: ...)"; fatal ones have no button.
- **Wi-Fi settings**: scene mode 8 runs the DS's own Wi-Fi setup utility (`RunWfcSettings`).
- **Try this out?** plays the received product from the receive buffer: games in play mode 7, one game, tempo 120.

## How a creation travels between two systems

1. `OpenLink`: local wireless (WM through CMpMgr), one partner, GGID 0x401056 (DS) or 0x401057 (Wii). The beacon holds a key (1 Wii, 2 DS exchange, 3 friend registration) and the player's name, so only systems on the same screen meet.
2. Data blocks go one at a time through a pair of handles on port 0 (`SendToPartner`, `ReceiveFromPartner`), one-byte commands (CENTER_LINK_*) through a second pair on port 12 (`SendLinkCommand`). `AreHandlesDone` waits; an idle or failed handle sets linkFailed and the error is shown.
3. Both send their names (0x20 bytes), then the catalogs: 0x5B00 bytes (91 headers) per kind, kept in catalogs[kind]. The shelf page shows the partner's from there.
4. Send: command 1; request: command 2 and the slot. The other player answers 3 or 4. If both ask at once the host's request wins.
5. The sender loads the creation from its card into save work buffer 0 and sends the kind, then the whole creation uncompressed at full size: 0x10000 game, 0x2000 record, 0x3800 comic. The Wii is also told the size.
6. The receiver takes it into work buffer 1, checks version, header and body checksum (`IsReceivedCreationValid`), then `StampReceivedCreation`: copies + 1, addedDay today, sales and scores cleared, new checksums. The player stocks it or discards it.
7. The receiver reports whether it was kept and sends its changed catalog of that kind. "The product reached its destination!" or "The product was returned."
Over Nintendo WFC creations are packed (LZ77, pack thread) and uploaded as files.

## The network worker and its data

- "Operation C" of TransferWorker is a record and file storage service, not a ranking library: tables "box_us_eu", "contest_us", typed fields laid out and numbered as GameSpy SAKE's SAKEField. "Operation B" is the download library (CenterNdFile = DWCNdFileInfo).
- List files: name[2..4] number, name[10..] date, TH: second date at 21. Each list is stored column by column (offsets in center.h at CENTER_WEEKLY_BYTES).
- A bug: GetBigNameSortKey adds the index twice; only called with 0.
- CenterWork (0x15DCC bytes or more): crates and store share 0xF64 (union).
- Operation C is GameSpy Sake storage, not rankings: ov030 has "sakeCreateRecord failed" etc.; tables "box_us_eu" (crates), "contest_us". The 12 commands are enum TransferCommand.
- config +0/+4 allocate/free, +0x68 the Sake game id (0x802); 0xFFC-0x1004 the result of "my record ids"; 0x1028-0x103C the download of a record's file.
- Notice byte 2 / 0x31F8 = "user data must be saved"; 0x31C8 own profile id; 0x31C4 has a profile; linkState 0-10, event kinds, notices and answers are enums now.
- Still unknown: config 0x6C (0, only copied), 0xFC8 and 0x31A0-0x31A2 (only cleared).
