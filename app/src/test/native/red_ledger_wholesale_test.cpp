#include "red_ledger_wholesale.h"
#include "red_ledger_save.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>

using namespace reverie::redledger;
static void Put32(uint8_t* p,uint32_t value){
    for(unsigned i=0;i<4;++i)p[i]=static_cast<uint8_t>(value>>(8u*i));
}
static void Seal(uint8_t* p,size_t count) {
    uint64_t hash=14695981039346656037ull;
    for(size_t i=0;i<count-8;++i)hash=(hash^p[i])*1099511628211ull;
    for(unsigned i=0;i<8;++i)p[count-8+i]=static_cast<uint8_t>(hash>>(8u*i));
}
static void RenovationAccounts() {
    using save::Checkpoint;
    save::State game;
    const int start=game.simulation.cash_cents();
    assert(game.market.SelectOffer(trade::kDrinks+1)); // 500 cents
    assert(trade::BuyWholesale(&game.simulation,&game.market));
    assert(game.renovations.buy(&game.simulation,game.market)); // 1,600 cents
    assert(game.simulation.cash_cents()==start-2100);
    assert(game.simulation.renovation_spend_cents()==1600);
    assert(!game.renovations.buy(&game.simulation,game.market));
    assert(game.renovations.tier(property::Walls)==1);
    assert(game.simulation.renovation_spend_cents()==1600);
    Checkpoint::Bytes original{},same{};
    assert(Checkpoint::Encode(game,&original));
    save::State loaded;
    assert(Checkpoint::Decode(&loaded,original.data(),original.size())==Checkpoint::Format::Checked);
    assert(loaded.simulation.renovation_spend_cents()==1600);
    assert(loaded.simulation.last_ledger().renovation_spend_cents==0);
    assert(Checkpoint::Encode(loaded,&same)&&same==original);
    auto invalid=original;
    Put32(invalid.data()+Checkpoint::kHeaderSize+Checkpoint::kDistrictPayloadSize,2101u);
    Seal(invalid.data(),invalid.size());
    assert(Checkpoint::Decode(&loaded,invalid.data(),invalid.size())==Checkpoint::Format::Invalid);
    assert(Checkpoint::Encode(loaded,&same)&&same==original);

    // Reconstruct the exact old checked envelope around the retained v6
    // payload. Mixed history cannot be guessed even with valid checksums.
    constexpr size_t old_size=Checkpoint::kHeaderSize+Checkpoint::kDistrictPayloadSize+8;
    std::array<uint8_t,old_size> old{};
    std::copy_n(original.begin(),old.size()-8,old.begin());
    old[7]='6';Put32(old.data()+8,6u);Put32(old.data()+12,Checkpoint::kDistrictPayloadSize);
    Seal(old.data(),old.size());
    save::State legacy;
    assert(Checkpoint::Decode(&legacy,old.data(),old.size())==Checkpoint::Format::Legacy);
    assert(legacy.simulation.renovation_spend_cents()==-1);
    assert(legacy.simulation.cash_cents()==start-2100);
    assert(legacy.renovations.tier(property::Walls)==1);

    for(auto *state:{&loaded,&legacy}){
        while(state->simulation.patrons_remaining()){
            assert(state->simulation.TakeCleanCup() || (state->simulation.WashOneCup()&&state->simulation.TakeCleanCup()));
            assert(state->simulation.FillHeldCup()&&state->simulation.ServeHeldCup()
                   &&state->simulation.CollectPayment());
        }
        const auto book=state->simulation.CloseDay();
        assert(book.day==1&&book.supply_spend_cents==2100);
        assert(book.renovation_spend_cents==(state==&legacy?-1:1600));
        assert(book.opening_cash_cents+book.sales_cents-book.supply_spend_cents-
               book.protection_spend_cents-book.inspection_fines_cents-book.debt_service_cents==
               book.closing_cash_cents);
        assert(state->simulation.renovation_spend_cents()==0);
        assert(Checkpoint::Encode(*state,&same));
        save::State resumed;
        assert(Checkpoint::Decode(&resumed,same.data(),same.size())==Checkpoint::Format::Checked);
        assert(resumed.simulation.last_ledger().renovation_spend_cents==book.renovation_spend_cents);
        assert(resumed.simulation.last_ledger().closing_cash_cents==book.closing_cash_cents);
    }
    std::cout<<"PASS Red Ledger stock 500c / renovation 1600c, atomic reload and honest old-save accounts.\n";
}
int main() {
    RenovationAccounts();
    Simulation sim;
    trade::Trade market;
    const int32_t cash=sim.cash_cents();
    assert(!trade::BuyWholesale(nullptr,&market));
    assert(!trade::BuyWholesale(&sim,nullptr));
    assert(!trade::BuyWholesale(&sim,&market)); // house lager uses legacy crate
    assert(sim.cash_cents()==cash);
    assert(market.SelectOffer(1));
    const int initial=market.stock_drink(1);
    assert(trade::BuyWholesale(&sim,&market));
    assert(sim.cash_cents()==cash-trade::kDrinkCatalog[1].wholesale_cents);
    assert(market.stock_drink(1)==initial+8);
    const int32_t after_purchase=sim.cash_cents();
    assert(market.SelectOffer(3)); // original Concordant whiskey is costly
    const int whiskey_before=market.stock_drink(3);
    assert(!trade::BuyWholesale(&sim,&market));
    assert(sim.cash_cents()==after_purchase);
    assert(market.stock_drink(3)==whiskey_before);

    // The live checkout uses a two-party wallet/inventory transaction.
    // A checked whole-game restart must preserve both halves, including an
    // unaffordable offer (no charge), one purchased lot, and no free replay.
    {
        save::State original{};
        assert(original.market.SelectOffer(1));
        save::Checkpoint::Bytes opening{};
        assert(save::Checkpoint::Encode(original,&opening));
        save::State resumed{};
        assert(save::Checkpoint::Decode(
            &resumed,opening.data(),opening.size())==save::Checkpoint::Format::Checked);
        const int32_t opening_cash=resumed.simulation.cash_cents();
        const int opening_stock=resumed.market.stock_drink(1);
        const int lot=trade::kDrinkCatalog[1].units;
        assert(opening_cash>=resumed.market.offer_cost());

        // An expensive offer must reject without debiting any of the checked
        // gameplay state, not merely leave the selected SKU's stock unchanged.
        assert(resumed.market.SelectOffer(3));
        save::Checkpoint::Bytes expensive_before{},expensive_after{};
        assert(save::Checkpoint::Encode(resumed,&expensive_before));
        assert(!trade::BuyWholesale(&resumed.simulation,&resumed.market));
        assert(save::Checkpoint::Encode(resumed,&expensive_after));
        assert(expensive_after==expensive_before);
        assert(resumed.market.SelectOffer(1));
        const int price=resumed.market.offer_cost();
        assert(trade::BuyWholesale(&resumed.simulation,&resumed.market));
        assert(resumed.simulation.cash_cents()==opening_cash-price);
        assert(resumed.market.stock_drink(1)==opening_stock+lot);

        save::Checkpoint::Bytes purchased{},roundtrip{};
        assert(save::Checkpoint::Encode(resumed,&purchased));
        save::State reopened{};
        assert(save::Checkpoint::Decode(
            &reopened,purchased.data(),purchased.size())==save::Checkpoint::Format::Checked);
        assert(save::Checkpoint::Encode(reopened,&roundtrip));
        assert(roundtrip==purchased);
        assert(reopened.simulation.cash_cents()==opening_cash-price);
        assert(reopened.market.stock_drink(1)==opening_stock+lot);
        assert(reopened.market.SelectOffer(3));
        save::Checkpoint::Bytes failed_before{},failed_after{};
        assert(save::Checkpoint::Encode(reopened,&failed_before));
        assert(!trade::BuyWholesale(&reopened.simulation,&reopened.market));
        assert(save::Checkpoint::Encode(reopened,&failed_after));
        assert(failed_before==failed_after);
        assert(reopened.simulation.cash_cents()==opening_cash-price);
        assert(reopened.market.stock_drink(1)==opening_stock+lot);
    }

    // A full SKU restored from a checked checkpoint must not collect money,
    // even when the buyer has enough cash for the displayed price.
    {
        save::State full{};
        assert(full.market.SelectOffer(1));
        while(full.market.CanAcceptStock())assert(full.market.AcceptStock());
        assert(full.simulation.cash_cents()>=full.market.offer_cost());
        save::Checkpoint::Bytes capped{},after{};
        assert(save::Checkpoint::Encode(full,&capped));
        save::State restored_full{};
        assert(save::Checkpoint::Decode(
            &restored_full,capped.data(),capped.size())==save::Checkpoint::Format::Checked);
        assert(!trade::BuyWholesale(&restored_full.simulation,&restored_full.market));
        assert(save::Checkpoint::Encode(restored_full,&after));
        assert(capped==after);
    }

    // Real day transitions: the tutorial closures remain global, then six
    // disruptions rotate through all six branded suppliers. Every SKU
    // belonging to a blocked supplier stays byte-for-byte unchanged;
    // an open alternative still charges and receives exactly one lot.
    {
        save::State campaign{};
        for(int day=1;day<=24;++day){
            assert(campaign.simulation.day()==day);
            if(day%3==0){
                save::Checkpoint::Bytes before{};
                assert(save::Checkpoint::Encode(campaign,&before));
                int open_buys=0;
                for(int sku=1;sku<trade::kOffers;++sku){
                    save::State reopened{};
                    assert(save::Checkpoint::Decode(&reopened,before.data(),before.size())
                        ==save::Checkpoint::Format::Checked);
                    assert(reopened.market.SelectOffer(sku));
                    const bool drink=sku<trade::kDrinks;
                    const auto &product=drink?trade::kDrinkCatalog[sku]:
                        trade::kSnackCatalog[sku-trade::kDrinks];
                    const int stock=drink?reopened.market.stock_drink(sku):
                        reopened.market.stock_snack(sku-trade::kDrinks);
                    const int cost=reopened.market.offer_cost();
                    const int start_cash=reopened.simulation.cash_cents();
                    const bool available=day>=9&&product.faction!=(day/3-3)%trade::kFactions;
                    assert(reopened.simulation.BrandedSupplierAvailable(product.faction)==available);
                    const bool expected=available&&start_cash>=cost;
                    open_buys+=expected?1:0;
                    save::Checkpoint::Bytes selected{},after{};
                    assert(save::Checkpoint::Encode(reopened,&selected));
                    assert(trade::BuyWholesale(&reopened.simulation,&reopened.market)==expected);
                    assert(save::Checkpoint::Encode(reopened,&after));
                    if(!expected)assert(selected==after);
                    assert(reopened.simulation.cash_cents()==start_cash-(expected?cost:0));
                    assert((drink?reopened.market.stock_drink(sku):
                        reopened.market.stock_snack(sku-trade::kDrinks))==
                        stock+(expected?product.units:0));
                }
                // Contractor purchases must respect the same faction
                // closures and preserve the exact capital ledger.
                for(int faction=0;faction<trade::kFactions;++faction){
                    save::State contractor{};
                    assert(save::Checkpoint::Decode(&contractor,before.data(),before.size())
                        ==save::Checkpoint::Format::Checked);
                    assert(contractor.market.SelectOffer(1+faction*3));
                    const int cost=contractor.renovations.cost(contractor.market);
                    const int cash=contractor.simulation.cash_cents();
                    const int capital=contractor.simulation.renovation_spend_cents();
                    const bool expected=contractor.simulation.BrandedSupplierAvailable(faction)&&cash>=cost;
                    save::Checkpoint::Bytes selected{},after{};
                    assert(save::Checkpoint::Encode(contractor,&selected));
                    assert(contractor.renovations.buy(&contractor.simulation,contractor.market)==expected);
                    assert(save::Checkpoint::Encode(contractor,&after));
                    if(!expected)assert(selected==after);
                    assert(contractor.simulation.cash_cents()==cash-(expected?cost:0));
                    assert(contractor.simulation.renovation_spend_cents()==capital+(expected?cost:0));
                    assert(contractor.renovations.tier(property::Walls)==(expected?1:0));
                }
                assert((open_buys>0)==(day>=9));
                assert(!campaign.simulation.BuySupply(SupplierItem::BeerCrate));
                assert(!campaign.simulation.BuySupply(SupplierItem::CupSet));
            }
            if(day%3!=0 && campaign.simulation.beer_units()<(day%3==2?8:4))
                assert(campaign.simulation.BuySupply(SupplierItem::BeerCrate));
            while(campaign.simulation.patrons_remaining()){
                if(campaign.simulation.clean_cups()==0)assert(campaign.simulation.WashOneCup());
                assert(campaign.simulation.TakeCleanCup());
                assert(campaign.simulation.FillHeldCup());
                assert(campaign.simulation.ServeHeldCup());
                assert(campaign.simulation.CollectPayment());
            }
            assert(campaign.simulation.CloseDay().day==day);
        }
    }
    // Force each of 24 source products to its exact max capacity without
    // altering cash. No stock overflow or partial money debits are allowed.
    for(int offer=1;offer<trade::kOffers;++offer){
        Simulation wallet;
        trade::Trade inventory;
        assert(inventory.SelectOffer(offer));
        while(inventory.CanAcceptStock())assert(inventory.AcceptStock());
        const int32_t before=wallet.cash_cents();
        const int stock_before=offer<trade::kDrinks?
            inventory.stock_drink(offer):
            inventory.stock_snack(offer-trade::kDrinks);
        assert(!trade::BuyWholesale(&wallet,&inventory));
        assert(wallet.cash_cents()==before);
        assert((offer<trade::kDrinks?
            inventory.stock_drink(offer):
            inventory.stock_snack(offer-trade::kDrinks))==stock_before);
    }
    // The live checkout derives the lot limit from the purchased category,
    // not the serialization safety ceiling. All 24 branded products must
    // gain exactly one usable lot when their own storage is improved.
    for(int offer=1;offer<trade::kOffers;++offer){
        property::Renovations storage;
        Simulation investor;
        trade::Trade inventory;
        assert(inventory.SelectOffer(offer));
        const int category=offer>=trade::kDrinks?property::Snacks:
            ((offer-1)%3)==0?property::Draft:((offer-1)%3)==1?property::Bottles:property::Spirits;
        const int lot=offer>=trade::kDrinks?trade::kSnackCatalog[offer-trade::kDrinks].units:
            trade::kDrinkCatalog[offer].units;
        const int cap=storage.stock_capacity(offer);
        assert(cap==2*lot);
        while(inventory.CanAcceptStock(cap))assert(inventory.AcceptStock(cap));
        const int before=investor.cash_cents();
        assert(!trade::BuyWholesale(&investor,&inventory,cap));
        assert(investor.cash_cents()==before);
        for(int i=0;i<category;++i)assert(storage.next());
        assert(storage.buy(&investor,inventory));
        assert(investor.cash_cents()==before-1600);
        assert(storage.stock_capacity(offer)==cap+lot);
        assert(inventory.CanAcceptStock(storage.stock_capacity(offer)));
        assert(inventory.AcceptStock(storage.stock_capacity(offer)));
        assert(!inventory.CanAcceptStock(storage.stock_capacity(offer)));
        assert(storage.stock_capacity(0)==(category==property::Draft?24:16));
        save::State checkpoint{};
        checkpoint.simulation=investor;
        checkpoint.market=inventory;
        checkpoint.renovations=storage;
        save::Checkpoint::Bytes bytes{};
        assert(save::Checkpoint::Encode(checkpoint,&bytes));
        save::State loaded{};
        assert(save::Checkpoint::Decode(&loaded,bytes.data(),bytes.size())==save::Checkpoint::Format::Checked);
        assert(loaded.renovations.stock_capacity(offer)==cap+lot);
        assert(!loaded.market.CanAcceptStock(loaded.renovations.stock_capacity(offer)));
    }
    std::cout<<"Red Ledger wholesale: 24 atomic wallet/inventory capacity rejections and paid storage expansions OK\n";
}
