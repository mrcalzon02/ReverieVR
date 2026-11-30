#include "red_ledger_module.cpp"
#include "featured_module_test_host.h"
using Checkpoint=reverie::redledger::save::Checkpoint;
static void Tap(ModuleState* state,WorkTarget target,const char *plaque=nullptr){
    const TargetBounds* bounds=nullptr;for(const auto& b:kWorkTargets)if(b.target==target)bounds=&b;
    audit::Check(bounds!=nullptr,"target exists");
    auto input=audit::Pointer(bounds->center[0],bounds->center[1],bounds->center[2]);
    if(plaque){
        bool found=false;
        for(const auto &sign:signs::kSigns)if(sign.room==static_cast<int>(state->market.room())&&
                                                std::strcmp(sign.text,plaque)==0){
            input=audit::Pointer(sign.x,sign.y,sign.z);found=true;break;
        }
        audit::Check(found,"room has the visible target plaque");
    }
    Update(state,&input);
    if(state->hovered_target!=target)std::cerr<<"Tried "<<WorkTargetName(target)<<" but focused "<<WorkTargetName(state->hovered_target)<<"\n";
    audit::Check(state->hovered_target==target,"actual ray focuses intended target");
    input.primary_down=1u;Update(state,&input);input.primary_down=0u;Update(state,&input);
}
static void Click(ModuleState* state){auto in=audit::Input();Update(state,&in);in.primary_down=1;Update(state,&in);in.primary_down=0;Update(state,&in);}
static void Service(ModuleState* state){Tap(state,WorkTarget::CupStack);Tap(state,WorkTarget::Tap);Tap(state,WorkTarget::Patron);}
// Native module regression: a served premium drink/snack and its unpaid
// receipt persist together across Create/Destroy; collection stays exactly once.
static void PlayPremiumPendingReceipt(const ReverieNativeHostV1 &host) {
    audit::saves.clear();
    auto *state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1,"premium receipt: initial GLES2 module");
    const int cash=state->simulation.cash_cents(), beer=state->simulation.beer_units();
    const int drink=state->market.stock_drink(1), snack=state->market.stock_snack(0);
    audit::Check(drink>0&&snack>0,"premium receipt: real stocked inventory");
    // The two choice knobs sit behind the nearer cup stack from a centered
    // origin ray. Aim from a reachable tracked-controller position instead.
    const auto choose=[&](WorkTarget target){
        const auto bounds=std::find_if(std::begin(kWorkTargets),std::end(kWorkTargets),
            [target](const TargetBounds& b){return b.target==target;});
        audit::Check(bounds!=std::end(kWorkTargets),"premium choice target exists");
        auto input=audit::Input();
        input.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
        input.pointer_origin[0]=bounds->center[0];
        input.pointer_origin[1]=bounds->center[1];
        input.pointer_origin[2]=bounds->center[2]+0.45f;
        input.pointer_direction[2]=-1.f;
        Update(state,&input);
        audit::Check(state->hovered_target==target,"premium choice ray focuses intended knob");
        input.primary_down=1u;Update(state,&input);
        input.primary_down=0u;Update(state,&input);
    };
    choose(WorkTarget::DrinkChoice);choose(WorkTarget::SnackChoice);
    audit::Check(state->market.drink()==1&&state->market.snack()==0,
                 "premium receipt: pointer selects branded products");
    Service(state);
    const int owed=state->simulation.pending_payment_cents();
    audit::Check(owed>0&&state->simulation.cash_cents()==cash&&
                 state->market.stock_drink(1)==drink-1&&state->market.stock_snack(0)==snack-1&&
                 state->simulation.beer_units()==beer&&state->simulation.patrons_remaining()==4,
                 "premium receipt: exactly one drink and snack consumed without early payment");
    audit::Check(!IsTargetAvailable(state,WorkTarget::DoorStock)&&
                 !IsTargetAvailable(state,WorkTarget::Patron)&&
                 IsTargetAvailable(state,WorkTarget::Payment),
                 "premium receipt: no second service or stockroom while payment owed");
    const auto unpaid=audit::saves.at(kSaveSlot);
    audit::Check(PrepareExit(state)==1,"premium receipt: unpaid checkpoint durable");
    ReleaseGlContext(state);Destroy(state);

    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1&&!state->load_blocked&&
                 state->simulation.cash_cents()==cash&&
                 state->simulation.pending_payment_cents()==owed&&
                 state->market.stock_drink(1)==drink-1&&state->market.stock_snack(0)==snack-1&&
                 state->simulation.beer_units()==beer&&state->simulation.patrons_remaining()==4&&
                 audit::saves.at(kSaveSlot)==unpaid,
                 "premium receipt: reload retains exactly the unpaid stock and balance");
    audit::Capture(RenderEye,state,"red-ledger-premium-owed",1.2f,-.12f);
    Tap(state,WorkTarget::Payment);
    audit::Check(state->simulation.cash_cents()==cash+owed&&
                 state->simulation.pending_payment_cents()==0&&
                 state->simulation.patrons_remaining()==3,
                 "premium receipt: first collection credits one receipt and advances patron");
    const auto paid=audit::saves.at(kSaveSlot);
    const auto target=std::find_if(std::begin(kWorkTargets),std::end(kWorkTargets),
        [](const TargetBounds& b){return b.target==WorkTarget::Payment;});
    audit::Check(target!=std::end(kWorkTargets),"premium receipt: physical till target");
    auto input=audit::Pointer(target->center[0],target->center[1],target->center[2]);
    Update(state,&input);input.primary_down=1;Update(state,&input);
    input.primary_down=0;Update(state,&input);
    audit::Check(!IsTargetAvailable(state,WorkTarget::Payment)&&
                 state->simulation.cash_cents()==cash+owed&&
                 state->simulation.pending_payment_cents()==0&&audit::saves.at(kSaveSlot)==paid,
                 "premium receipt: second physical till press cannot pay again");
    Tap(state,WorkTarget::DoorStock,"STOCK");Tap(state,WorkTarget::StockNext);
    audit::Check(state->market.offer()==1&&state->market.stock_drink(1)==drink-1&&
                 state->market.stock_snack(0)==snack-1,
                 "premium receipt: stockroom displays depleted branded SKU");
    audit::Capture(RenderEye,state,"red-ledger-premium-stock",1.2f,-.12f);
    audit::Check(PrepareExit(state)==1,"premium receipt: paid stockroom save durable");
    ReleaseGlContext(state);Destroy(state);

    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1&&!state->load_blocked&&
                 state->market.room()==trade::Room::Stockroom&&state->market.offer()==1&&
                 state->simulation.cash_cents()==cash+owed&&state->simulation.pending_payment_cents()==0&&
                 state->simulation.patrons_remaining()==3&&
                 state->market.stock_drink(1)==drink-1&&state->market.stock_snack(0)==snack-1&&
                 state->simulation.beer_units()==beer,
                 "premium receipt: paid amount, depleted stock and room survive second recreate");
    std::printf("PASS_RED_PREMIUM_PENDING paid=%d cash=%d stock=%d snack=%d patrons=3\n",
                owed,state->simulation.cash_cents(),state->market.stock_drink(1),
                state->market.stock_snack(0));
    ReleaseGlContext(state);Destroy(state);audit::saves.clear();
}
// Patron-facing no-stock boundary: finish the last branded drink/snack,
// reject a second attempted patron sale without a prepared product, and
// preserve the deliberately declined customer's cost across restart.
static void PlayDepletedPatronOffer(const ReverieNativeHostV1 &host) {
    audit::saves.clear();
    auto *state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1 && !state->load_blocked,
                 "depleted offer: real opening module");
    const auto choose=[&](WorkTarget target) {
        const auto bounds=std::find_if(std::begin(kWorkTargets),std::end(kWorkTargets),
            [target](const TargetBounds& b){return b.target==target;});
        audit::Check(bounds!=std::end(kWorkTargets),"depleted offer: choice exists");
        auto input=audit::Input();
        input.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
        input.pointer_origin[0]=bounds->center[0];
        input.pointer_origin[1]=bounds->center[1];
        input.pointer_origin[2]=bounds->center[2]+0.45f;
        input.pointer_direction[2]=-1.f;
        Update(state,&input);
        audit::Check(state->hovered_target==target,"depleted offer: tracked ray focuses choice");
        input.primary_down=1u;Update(state,&input);
        input.primary_down=0u;Update(state,&input);
    };
    const int opening_cash=state->simulation.cash_cents();
    choose(WorkTarget::DrinkChoice);choose(WorkTarget::SnackChoice);
    audit::Check(state->market.drink()==1 && state->market.snack()==0 &&
                 state->market.stock_drink(1)==1 && state->market.stock_snack(0)==1,
                 "depleted offer: exactly one unit left of both chosen products");
    Service(state);
    const int owed=state->simulation.pending_payment_cents();
    audit::Check(owed>0 && state->simulation.cash_cents()==opening_cash &&
                 state->market.stock_drink(1)==0 && state->market.stock_snack(0)==0 &&
                 state->simulation.patrons_remaining()==4 && state->clientele.services()==1,
                 "depleted offer: final stock sold once, payment still owed");
    Tap(state,WorkTarget::Payment);
    const int settled_cash=opening_cash+owed;
    audit::Check(state->simulation.cash_cents()==settled_cash &&
                 state->simulation.pending_payment_cents()==0 &&
                 state->simulation.patrons_remaining()==3,
                 "depleted offer: single completed charge");
    // The physical product selectors must skip now-empty SKUs rather
    // than manufacturing a second sale against an exhausted shelf.
    choose(WorkTarget::DrinkChoice);choose(WorkTarget::SnackChoice);
    audit::Check(state->market.drink()==4 && state->market.snack()==2 &&
                 state->market.stock_drink(1)==0 && state->market.stock_snack(0)==0,
                 "depleted offer: choices bypass the unavailable branded stock");
    const int reputation=state->simulation.reputation();
    const int pressure=state->simulation.pressure();
    const int cleanliness=state->clientele.cleanliness();
    const int service_count=state->clientele.services();
    const auto saved_before_rejection=audit::saves.at(kSaveSlot);
    const auto writes_before_rejection=audit::writes;
    const auto patron=std::find_if(std::begin(kWorkTargets),std::end(kWorkTargets),
        [](const TargetBounds& b){return b.target==WorkTarget::Patron;});
    audit::Check(patron!=std::end(kWorkTargets),"depleted offer: physical patron exists");
    auto invalid=audit::Pointer(patron->center[0],patron->center[1],patron->center[2]);
    Update(state,&invalid);
    audit::Check(state->hovered_target!=WorkTarget::Patron,
                 "depleted offer: no patron sale target without a stocked prepared drink");
    invalid.primary_down=1u;Update(state,&invalid);
    invalid.primary_down=0u;Update(state,&invalid);
    audit::Check(state->simulation.cash_cents()==settled_cash &&
                 state->simulation.pending_payment_cents()==0 &&
                 state->simulation.reputation()==reputation &&
                 state->simulation.pressure()==pressure &&
                 state->clientele.cleanliness()==cleanliness &&
                 state->clientele.services()==service_count &&
                 state->market.stock_drink(1)==0 && state->market.stock_snack(0)==0 &&
                 state->simulation.patrons_remaining()==3 &&
                 audit::saves.at(kSaveSlot)==saved_before_rejection &&
                 audit::writes==writes_before_rejection,
                 "depleted offer: rejected physical sale leaves inventory, cash, conditions and checkpoint untouched");
    // A deliberate turn-away is an actual lost customer: unlike an invalid
    // click it may reduce reputation and increase pressure, but not cleanliness.
    Tap(state,WorkTarget::ExitDoor);
    audit::Check(state->simulation.reputation()==reputation-1 &&
                 state->simulation.pressure()==pressure+1 &&
                 state->simulation.patrons_remaining()==2 &&
                 state->simulation.cash_cents()==settled_cash &&
                 state->clientele.cleanliness()==cleanliness &&
                 state->clientele.services()==service_count &&
                 state->simulation.pending_payment_cents()==0,
                 "depleted offer: declined patron has only documented lost-customer effects");
    const auto declined_checkpoint=audit::saves.at(kSaveSlot);
    audit::Check(PrepareExit(state)==1,"depleted offer: saved decline may exit");
    ReleaseGlContext(state);Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1 && !state->load_blocked &&
                 state->simulation.cash_cents()==settled_cash &&
                 state->simulation.pending_payment_cents()==0 &&
                 state->simulation.patrons_remaining()==2 &&
                 state->simulation.reputation()==reputation-1 &&
                 state->simulation.pressure()==pressure+1 &&
                 state->clientele.cleanliness()==cleanliness &&
                 state->clientele.services()==service_count &&
                 state->market.stock_drink(1)==0 && state->market.stock_snack(0)==0 &&
                 audit::saves.at(kSaveSlot)==declined_checkpoint,
                 "depleted offer: restart retains one sale, one decline and exhausted inventory");
    audit::Check(!IsTargetAvailable(state,WorkTarget::Payment),
                 "depleted offer: restart cannot collect a settled receipt twice");
    std::printf("PASS_RED_DEPLETED_PATRON cash=%d stock1=0 snack0=0 served=%d remaining=2\n",
                state->simulation.cash_cents(),state->clientele.services());
    ReleaseGlContext(state);Destroy(state);audit::saves.clear();
}

static void PlayOpeningShift(const ReverieNativeHostV1 &host){
    auto *state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1,"fresh opening shift");
    const int opening=state->simulation.cash_cents();
    Tap(state,WorkTarget::DoorStock,"STOCK");
    Tap(state,WorkTarget::StockBuy);
    const int cost=opening-state->simulation.cash_cents();
    audit::Check(cost>0,"purchase wholesale stock");
    Tap(state,WorkTarget::ToBar,"TO BAR");
    int sales=0;
    for(int n=0;n<4;++n){
        if(!state->simulation.clean_cups())Tap(state,WorkTarget::WashStation);
        Service(state);sales+=state->simulation.pending_payment_cents();
        Tap(state,WorkTarget::Payment);
    }
    Tap(state,WorkTarget::DoorLiving,"ROOM");
    Tap(state,WorkTarget::Bed,"SLEEP");
    const auto &book=state->simulation.last_ledger();
    audit::Check(state->ledger_page==LedgerPage::Accounts&&state->simulation.day()==2&&book.day==1&&
                book.patrons_served==4&&book.supply_spend_cents==cost&&book.sales_cents==sales&&
                book.closing_cash_cents==opening+sales-cost-book.debt_service_cents,"reconcile day one");
    const int closing=book.closing_cash_cents;
    audit::Check(PrepareExit(state)==1,"save closed shift");ReleaseGlContext(state);Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1&&state->market.room()==trade::Room::Living&&
                state->simulation.cash_cents()==closing,"reopen in living quarters with exact balance");
    Tap(state,WorkTarget::Ledger);
    audit::Check(state->ledger_page==LedgerPage::Accounts&&state->simulation.last_ledger().sales_cents==sales,
                "last closed accounts accessible after restart");
    audit::Capture(RenderEye,state,"red-ledger-closed-shift",1.2f,-.12f);
    audit::Check(!IsTargetAvailable(state,WorkTarget::UpgradeBuy)&&
                 !ActivateWorkTarget(state,WorkTarget::UpgradeBuy)&&state->simulation.cash_cents()==closing,
                 "read-only accounts cannot spend cash on hidden upgrades");
    Tap(state,WorkTarget::Ledger);audit::Check(state->ledger_page==LedgerPage::Factions,"read faction accounts");
    audit::Check(!IsTargetAvailable(state,WorkTarget::UpgradeBuy)&&
                 !ActivateWorkTarget(state,WorkTarget::UpgradeBuy)&&state->simulation.cash_cents()==closing,
                 "read-only faction ledger cannot spend cash on hidden upgrades");
    Tap(state,WorkTarget::Ledger);audit::Check(state->ledger_page==LedgerPage::District,"read district record");
    Tap(state,WorkTarget::Ledger);audit::Check(state->ledger_page==LedgerPage::Renovations,"return to renovations");
    std::printf("PASS_RED_SHIFT open=%d supplies=%d sales=%d close=%d served=4\n",opening,cost,sales,closing);
    ReleaseGlContext(state);Destroy(state);audit::saves.clear();
}
static void GroceryPage(ModuleState *state) {
    for (int i=0; i<4 && state->ledger_page!=LedgerPage::District; ++i)
        Tap(state,WorkTarget::Ledger);
    audit::Check(state->ledger_page==LedgerPage::District,"open district book");
}
static void Shift(ModuleState *state, bool pay) {
    int day=state->simulation.day();
    if (state->market.room()==trade::Room::Living) Tap(state,WorkTarget::ToBar,"TO BAR");
    if (day<=7 && pay && state->simulation.current_event()==EventType::ProtectionDemand)
        Tap(state,WorkTarget::ProtectionEnvelope);
    if (state->simulation.current_event()!=EventType::SupplyInterruption &&
        state->simulation.beer_units()<8) {
        Tap(state,WorkTarget::DoorStock,"STOCK");
        Tap(state,WorkTarget::BeerOrder);
        Tap(state,WorkTarget::ToBar,"TO BAR");
    }
    for (int i=0;i<4;++i) {
        if (!state->simulation.clean_cups()) Tap(state,WorkTarget::WashStation);
        const int priorIncident=state->clientele.last_disorder_day();
        const int pressureBefore=state->simulation.pressure(),cashBefore=state->simulation.cash_cents();
        Service(state);
        if(state->clientele.last_disorder_day()!=priorIncident) {
            audit::Check(state->clientele.last_disorder_day()==day&&
                state->simulation.pressure()==pressureBefore+3&&
                state->simulation.cash_cents()==cashBefore&&state->simulation.pending_payment_cents()>0,
                "disorder applies to live service without prematurely collecting receipt");
        }
        Tap(state,WorkTarget::Payment);
    }
    Tap(state,WorkTarget::DoorLiving,"ROOM");
    Tap(state,WorkTarget::Bed,"SLEEP");
    audit::Check(state->simulation.day()==day+1,"close a full worked shift");
}
static void PlayDistrictAccount(const ReverieNativeHostV1 &host) {
    auto *state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1,"fresh district campaign");
    while (state->simulation.day()<=6) Shift(state,true);
    const auto beforeSeventhDay=audit::saves;
    Shift(state,true);
    audit::Check(state->ledger_page==LedgerPage::District && state->grocery.envelopes_paid==3 &&
                 state->grocery.first_fee()==0,"Grigory honors all three first-week envelopes");
    audit::Capture(RenderEye,state,"red-ledger-grigory",1.2f,-.12f);
    const auto dayEightQueue=state->clientele.arrivals(8,state->market);
    auto inspectQueue=[&](const Simulation& source) {
        Simulation cursor=source;
        for(auto expected:dayEightQueue) {
            audit::Check(cursor.current_patron()&&cursor.current_patron()->kind==expected,
                         "real day-eight arrivals match customer demand in order");
            audit::Check(cursor.TurnAwayCurrentPatron(),"advance copied queue");
        }
        audit::Check(!cursor.current_patron(),"exactly four saved arrivals");
    };
    inspectQueue(state->simulation);
    ReleaseGlContext(state); Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1&&state->simulation.day()==8,
                 "reload actual adaptive shift");
    inspectQueue(state->simulation);
    Tap(state,WorkTarget::ToBar,"TO BAR");
    const auto* departing=state->simulation.current_patron();
    audit::Check(departing!=nullptr,"adaptive patron available");
    const int refusedFaction=trade::FactionFor(departing->kind);
    const int oldAffinity=state->clientele.affinity(refusedFaction);
    const int oldCondition=state->clientele.cleanliness();
    const int oldServices=state->clientele.services();
    audit::Check(ActivateWorkTarget(state,WorkTarget::ExitDoor),"real refusal action");
    audit::Check(state->simulation.patrons_remaining()==3&&
                 state->clientele.affinity(refusedFaction)==oldAffinity-2&&
                 state->clientele.cleanliness()==oldCondition&&
                 state->clientele.services()==oldServices,"refusal changes only customer history");
    audit::Check(PrepareExit(state)==1,"refusal checkpoint durable");
    ReleaseGlContext(state); Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1&&state->simulation.patrons_remaining()==3&&
                 state->clientele.affinity(refusedFaction)==oldAffinity-2&&
                 state->simulation.current_patron()&&state->simulation.current_patron()->kind==dayEightQueue[1],"refusal and next patron reload");
    std::printf("PASS_RED_ADAPTIVE_REFUSAL day=8 affinity=%d->%d patrons=3\n",oldAffinity,oldAffinity-2);
    ReleaseGlContext(state); Destroy(state); audit::saves=beforeSeventhDay;
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1 && state->simulation.day()==7,"reopen earlier week");
    Shift(state,false);
    audit::Check(state->grocery.envelopes_paid==2 && state->grocery.first_fee()==100,
                 "missed protection receipt changes first district settlement");
    while(state->simulation.day()<GroceryAccount::kOpeningDay&&!state->clientele.last_disorder_day()) Shift(state,false);
    const int incidentDay=state->clientele.last_disorder_day();
    audit::Check(incidentDay>7&&incidentDay<state->simulation.day(),"actual district replay produced disorder");
    const int incidentPressure=state->simulation.pressure(),incidentCondition=state->clientele.cleanliness();
    audit::Check(PrepareExit(state)==1,"incident checkpoint durable");
    ReleaseGlContext(state); Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&OnGlContextCreated(state)==1&&state->clientele.last_disorder_day()==incidentDay&&
                 state->simulation.pressure()==incidentPressure&&state->clientele.cleanliness()==incidentCondition,
                 "incident and consequences restored");
    std::printf("PASS_RED_DISORDER day=%d pressure=%d condition=%d\n",incidentDay,incidentPressure,incidentCondition);
    while (state->simulation.day()<GroceryAccount::kOpeningDay) Shift(state,false);
    audit::Check(state->ledger_page==LedgerPage::District && state->clientele.services()==240,
                 "sixty staffed shifts lead to Mininska");
    const int faction=2;
    Tap(state,WorkTarget::ToStock,"TO STOCK");
    for (int i=0; i<trade::kOffers && state->market.offer()!=trade::kDrinks+faction; ++i)
        Tap(state,WorkTarget::StockNext);
    audit::Check(state->market.offer()==trade::kDrinks+faction,"selected Union snack crate");
    Tap(state,WorkTarget::StockBuy); Tap(state,WorkTarget::ToBar,"TO BAR");
    Tap(state,WorkTarget::DoorLiving,"ROOM"); GroceryPage(state);
    for (int i=0;i<faction;++i) Tap(state,WorkTarget::UpgradeNext);
    const int before=state->simulation.cash_cents();
    const int stock=state->market.stock_snack(faction);
    Tap(state,WorkTarget::UpgradeBuy);
    audit::Check(!state->grocery.deliveries && state->simulation.cash_cents()==before &&
                 state->market.stock_snack(faction)==stock,"unimproved bar cannot dispatch a grocery invoice");
    Tap(state,WorkTarget::Ledger); Tap(state,WorkTarget::UpgradeBuy);
    audit::Check(state->renovations.tier(property::Walls)==1,"purchase real interior improvement");
    GroceryPage(state);
    int cash=state->simulation.cash_cents(),favor=state->market.favor(faction);
    int cents=state->grocery.proceeds(faction,true);
    const auto beforeDispatch=audit::saves;
    audit::reject_writes=true;
    Tap(state,WorkTarget::UpgradeBuy);
    audit::Check(state->grocery.deliveries==1 && state->simulation.cash_cents()==cash+cents &&
                 state->market.stock_snack(faction)==stock-3 && state->market.favor(faction)==favor+1 &&
                 !IsTargetAvailable(state,WorkTarget::UpgradeBuy),"invoice pays once from physical stock");
    audit::Check(PrepareExit(state)==0 && audit::saves==beforeDispatch,"failed dispatch write retains last good books");
    audit::reject_writes=false; Pause(state); audit::Check(PrepareExit(state)==1,"retry saves invoice");
    ReleaseGlContext(state); Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1 && state->ledger_page==LedgerPage::District &&
                 state->grocery.last_dispatch==61 && state->grocery.last_supplier==faction &&
                 state->market.stock_snack(faction)==stock-3 && state->simulation.cash_cents()==cash+cents &&
                 !IsTargetAvailable(state,WorkTarget::UpgradeBuy),"reopen with one receipt and next order dated");
    audit::Capture(RenderEye,state,"red-ledger-mininska-grocery",1.2f,-.12f);
    Shift(state,false);
    const auto &book=state->simulation.last_ledger();
    audit::Check(book.closing_cash_cents==book.opening_cash_cents+book.sales_cents-book.supply_spend_cents-
                book.protection_spend_cents-book.inspection_fines_cents-book.debt_service_cents,
                "wholesale and grocery proceeds reconcile in shift accounts");
    while (state->simulation.day()<68) Shift(state,false);
    GroceryPage(state);
    int day68Cash=state->simulation.cash_cents();
    Tap(state,WorkTarget::UpgradeBuy);
    int nextPayment=state->simulation.cash_cents()-day68Cash;
    audit::Check(state->grocery.deliveries==2 && nextPayment==cents+100 && state->grocery.next_day()==75,
                 "week two order restores full price; first deduction never recurs");
    std::printf("PASS_RED_DISTRICT day=68 full_shifts=67 services=%d week_one_paid=2/3 supplier=%d orders=2 first=%d next=%d remaining_stock=%d next_day=75\n",
                state->clientele.services(),faction,cents,nextPayment,state->market.stock_snack(faction));
    ReleaseGlContext(state); Destroy(state); audit::saves.clear();
}
static void ReadPreviousBooks(const ReverieNativeHostV1 &host) {
    // Written by Phone Test #2028's native module after 60 staffed shifts and a wall purchase.
    std::ifstream file("app/src/test/native/fixtures/red_ledger_v5_day61.bin",std::ios::binary);
    std::vector<uint8_t> old{std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>()};
    audit::Check(old.size()==396,"original checked v5 day 61 checkpoint");
    audit::saves[kSaveSlot]=old;
    audit::saves[kSaveSlot].back()^=1;
    auto *state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && state->load_blocked && PrepareExit(state)==0,
                 "damaged prior envelope never imports");
    Destroy(state);
    audit::saves[kSaveSlot]=old;
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && !state->load_blocked && state->save_dirty &&
                 state->simulation.day()==61 && state->simulation.cash_cents()==23800 &&
                 state->clientele.services()==240 && state->renovations.tier(property::Walls)==1 &&
                 state->market.room()==trade::Room::Living && state->grocery.incomplete_books &&
                 state->grocery.first_fee()==0 && state->ledger_page==LedgerPage::District,
                 "old checked dates, cash, service count, building and room survive import");
    audit::reject_writes=true; Pause(state);
    audit::Check(audit::saves[kSaveSlot]==old && PrepareExit(state)==0,
                 "failed upgrade keeps the old file byte for byte");
    audit::reject_writes=false; Pause(state); Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && !state->save_dirty && state->grocery.incomplete_books &&
                 state->simulation.cash_cents()==23800,"new checked books remember historical uncertainty");
    Destroy(state); audit::saves.clear();
}
static void PlayDiscardRecovery(const ReverieNativeHostV1 &host) {
    audit::saves.clear();
    auto *state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1 && !state->load_blocked,"discard: opening module");
    const int cash=state->simulation.cash_cents(), beer=state->simulation.beer_units();
    const int cups=state->simulation.clean_cups(), patrons=state->simulation.patrons_remaining();
    Tap(state,WorkTarget::CupStack);
    Tap(state,WorkTarget::Tap);
    audit::Check(state->simulation.work_drink_state()==DrinkState::FilledCup &&
                 state->simulation.beer_units()==beer-1 &&
                 IsTargetAvailable(state,WorkTarget::WashStation),"discard: sink available");
    audit::Check(PrepareExit(state)==1,"discard: filled cup persisted");
    ReleaseGlContext(state);Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1 && !state->load_blocked &&
                 state->simulation.work_drink_state()==DrinkState::FilledCup,"discard: restored filled cup");
    Tap(state,WorkTarget::WashStation);
    audit::Check(state->simulation.work_drink_state()==DrinkState::None &&
                 state->simulation.clean_cups()==cups && state->simulation.beer_units()==beer-1 &&
                 state->simulation.cash_cents()==cash && state->simulation.pending_payment_cents()==0 &&
                 state->simulation.patrons_remaining()==patrons && state->clientele.services()==0 &&
                 !IsTargetAvailable(state,WorkTarget::WashStation) &&
                 IsTargetAvailable(state,WorkTarget::DrinkChoice),"discard: no refund, sale or duplication");
    audit::Check(PrepareExit(state)==1,"discard: recovery saved");
    ReleaseGlContext(state);Destroy(state);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state && OnGlContextCreated(state)==1 && !state->load_blocked &&
                 state->simulation.work_drink_state()==DrinkState::None &&
                 state->simulation.clean_cups()==cups && state->simulation.beer_units()==beer-1 &&
                 state->simulation.patrons_remaining()==patrons,"discard: recovery survives relaunch");
    Service(state);Tap(state,WorkTarget::Payment);
    audit::Check(state->simulation.patrons_remaining()==patrons-1,"discard: normal service resumes");
    ReleaseGlContext(state);Destroy(state);audit::saves.clear();
}
int main(int argc,char** argv){
    std::setvbuf(stdout,nullptr,_IONBF,0);
    audit::Check(argc==2,"capture directory argument");audit::output=argv[1];audit::GL context;auto host=audit::Host();
    ReadPreviousBooks(host);
    PlayPremiumPendingReceipt(host);
    PlayDiscardRecovery(host);
    PlayDepletedPatronOffer(host);
    PlayOpeningShift(host);
    PlayDistrictAccount(host);
    auto* state=static_cast<ModuleState*>(Create(&host));audit::Check(state&&!state->load_blocked,"fresh game");
    audit::Check(OnGlContextCreated(state)==1,"Red Ledger real GL");
    audit::Capture(RenderEye,state,"red-ledger-after-bar",1.2f,-.12f);
    const auto cup=std::find_if(std::begin(kWorkTargets),std::end(kWorkTargets),
        [](const TargetBounds& target){return target.target==WorkTarget::CupStack;});
    audit::Check(cup!=std::end(kWorkTargets),"cup stack exists");
    auto held=audit::Pointer(cup->center[0],cup->center[1],cup->center[2]);
    const int cups=state->simulation.clean_cups();
    Update(state,&held);held.primary_down=1;Update(state,&held);
    audit::Check(state->simulation.clean_cups()==cups-1,"first press takes one cup");
    Pause(state);Resume(state);Update(state,&held);
    audit::Check(state->simulation.clean_cups()==cups-1,"held Select across Pause/Resume cannot trigger a second bar action");
    held.primary_down=0;Update(state,&held);
    Tap(state,WorkTarget::CupStack);
    audit::Check(state->simulation.clean_cups()==cups,"fresh press can return the held cup");
    const int cash=state->simulation.cash_cents();Service(state);
    const int payment=state->simulation.pending_payment_cents();const auto prior=audit::saves;
    audit::reject_writes=true;Tap(state,WorkTarget::Payment);
    audit::Check(state->simulation.cash_cents()==cash+payment&&state->save_failed&&state->save_dirty,"failed payment is explicit and retained");
    audit::Check(audit::saves==prior&&PrepareExit(state)==0,"failed save cannot destroy live instance or overwrite prior bytes");
    audit::Capture(RenderEye,state,"red-ledger-after-save-warning",1.2f,-.12f);
    const auto attempts=audit::writes;audit::reject_writes=false;
    auto input=audit::Input();for(int i=0;i<40;++i)Update(state,&input);
    audit::Check(!state->save_dirty&&!state->save_failed&&audit::writes==attempts+1,"one bounded recovery retry commits current state");
    audit::Check(PrepareExit(state)==1,"clean ordinary exit permitted");
    ReleaseGlContext(state);Destroy(state);state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state&&!state->load_blocked&&state->simulation.cash_cents()==cash+payment
        &&state->simulation.pending_payment_cents()==0,"recreate preserves recovered collection exactly once");
    std::printf("PASS_RED_IDLE_RECOVERY cash=%d pending=%d bytes=%zu\n",state->simulation.cash_cents(),state->simulation.pending_payment_cents(),audit::saves[kSaveSlot].size());
    Service(state);audit::reject_writes=true;Tap(state,WorkTarget::Payment);Pause(state);
    audit::Check(state->save_dirty&&PrepareExit(state)==0,"pause failure retains live changes");
    audit::reject_writes=false;Pause(state);audit::Check(!state->save_dirty&&PrepareExit(state)==1,"Pause retries recovered storage");
    const int latestCash=state->simulation.cash_cents();const auto valid=audit::saves;
    Destroy(state);
    // Corrupt the former unchecked base currency, not only metadata.
    audit::saves[kSaveSlot][Checkpoint::kHeaderSize+12]^=1u;const auto damaged=audit::saves;
    const auto beforeReadFailureWrites=audit::writes;
    state=static_cast<ModuleState*>(Create(&host));audit::Check(state&&state->load_blocked,"corrupt economic checkpoint blocked");
    audit::Check(OnGlContextCreated(state)==1,"recovery screen GL");
    Click(state);for(int i=0;i<40;++i)Update(state,&input);Pause(state);
    audit::Check(PrepareExit(state)==0&&audit::saves==damaged&&audit::writes==beforeReadFailureWrites,"corrupt save never silently overwritten");
    audit::Capture(RenderEye,state,"red-ledger-save-recovery",1.2f,-.12f);
    audit::saves=valid;Click(state);
    audit::Check(!state->load_blocked&&state->simulation.cash_cents()==latestCash,"actual Retry reloads externally recovered original");
    const auto frame=audit::Capture(RenderEye,state,"red-ledger-recovered",1.2f,-.12f);
    ReleaseGlContext(state);context.Recreate();audit::Check(OnGlContextCreated(state)==1,"context recreation");
    audit::Check(frame==audit::Capture(RenderEye,state,"red-ledger-recovered-context",1.2f,-.12f),"both eye frames exact after GL recreation");
    ReleaseGlContext(state);Destroy(state);
    audit::read_error_slots.insert(kSaveSlot);state=static_cast<ModuleState*>(Create(&host));
    audit::Check(state->load_blocked&&PrepareExit(state)==0,"I/O read fault protected");
    audit::read_error_slots.clear();Resume(state);
    audit::Check(!state->load_blocked&&state->simulation.cash_cents()==latestCash,"Resume retries failed read without default overwrite");Destroy(state);
    const auto& checked=valid.at(kSaveSlot);
    audit::saves[kSaveSlot]=std::vector<uint8_t>(checked.begin()+Checkpoint::kHeaderSize,
        checked.begin()+Checkpoint::kHeaderSize+Checkpoint::kPreviousPayloadSize);
    state=static_cast<ModuleState*>(Create(&host));
    audit::Check(!state->load_blocked&&state->save_dirty&&state->simulation.cash_cents()==latestCash,"supported old composite imported");
    Pause(state);audit::Check(audit::saves[kSaveSlot].size()==Checkpoint::kBytes&&!state->save_dirty,"legacy upgrade committed only after validation");
    Service(state);audit::ambiguous_writes=true;const int pending=state->simulation.pending_payment_cents();
    const int beforeCash=state->simulation.cash_cents();Tap(state,WorkTarget::Payment);
    const auto unacknowledged=audit::saves;
    audit::Check(state->simulation.cash_cents()==beforeCash+pending&&state->save_dirty&&PrepareExit(state)==0,
        "visible but unacknowledged write retains current live state and exit guard");
    audit::ambiguous_writes=false;Pause(state);
    audit::Check(!state->save_dirty&&audit::saves==unacknowledged&&state->simulation.pending_payment_cents()==0,
        "durability retry writes identical economic state without duplicate payment");Destroy(state);
    auto unavailable=host;unavailable.read_save=nullptr;
    state=static_cast<ModuleState*>(Create(&unavailable));
    audit::Check(state==nullptr,"missing save service cannot create unprotected progress");Destroy(state);
    std::puts("PASS actual Red Ledger payment failure/retry, Pause, prepare_exit, corruption/read protection, legacy import and real stereo recovery");
}
