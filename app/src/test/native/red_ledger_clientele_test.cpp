#include "red_ledger_clientele.h"
#include <cassert>
#include <array>
#include <cstdint>
#include <iostream>
using namespace reverie::redledger;
int main(){
    using clientele::State;
    State rough;
    assert(rough.cleanliness()==20&&rough.services()==0);
    assert(rough.comfortable(PatronKind::SalihorskHauler));
    assert(!rough.comfortable(PatronKind::NightClerk));
    assert(rough.reputation_premium(PatronKind::NightClerk,3)==0);
    assert(rough.reputation_premium(PatronKind::SalihorskHauler,2)==2);
    // Successful rough-client service makes the bar progressively dirtier
    // while the preferred supplier attracts repeat business.
    rough.served(PatronKind::SalihorskHauler,
        trade::FavoriteDrink(PatronKind::SalihorskHauler),
        trade::FavoriteSnack(PatronKind::SalihorskHauler),0);
    assert(rough.cleanliness()==13);
    assert(rough.services()==1);
    assert(rough.affinity(trade::FactionFor(PatronKind::SalihorskHauler))==2);
    rough.served(PatronKind::SalihorskHauler,0,-1,0);
    assert(rough.cleanliness()==6);
    assert(rough.affinity(trade::FactionFor(PatronKind::SalihorskHauler))==1);
    for(int i=0;i<500;++i)
        rough.served(PatronKind::RailWorker,0,-1,0);
    assert(rough.cleanliness()==0);
    // Paid renovations help but never instantly create a perfect bar.
    rough.next_day(9);
    assert(rough.cleanliness()==9);
    rough.next_day(0);
    assert(rough.cleanliness()==9);
    State upgraded;
    upgraded.served(PatronKind::SalihorskHauler,
        trade::FavoriteDrink(PatronKind::SalihorskHauler),-1,5);
    assert(upgraded.cleanliness()==18); // seven dirt minus five resistance
    for(int day=0;day<5;++day)upgraded.next_day(20);
    assert(upgraded.cleanliness()==100);
    assert(upgraded.comfortable(PatronKind::NightClerk));
    // Preserve all six distinct patron/supplier trajectories and data.
    const PatronKind kinds[6]={PatronKind::RailWorker,PatronKind::NightClerk,
        PatronKind::MilitiaVeteran,PatronKind::Mechanic,
        PatronKind::DirectorateCourier,PatronKind::SalihorskHauler};
    for(PatronKind kind:kinds){
        const int faction=trade::FactionFor(kind);
        assert(faction>=0&&faction<trade::kFactions);
        const int before=upgraded.affinity(faction);
        upgraded.served(kind,trade::FavoriteDrink(kind),
                        trade::FavoriteSnack(kind),5);
        assert(upgraded.affinity(faction)==before+2);
    }
    std::array<uint8_t,State::kSerializedSize> bytes{};
    assert(!upgraded.serialize(nullptr,bytes.size()));
    assert(!upgraded.serialize(bytes.data(),bytes.size()-1));
    assert(upgraded.serialize(bytes.data(),bytes.size()));
    State restored;
    assert(restored.deserialize(bytes.data(),bytes.size()));
    assert(restored.cleanliness()==upgraded.cleanliness());
    assert(restored.services()==upgraded.services());
    for(int i=0;i<trade::kFactions;++i)
        assert(restored.affinity(i)==upgraded.affinity(i));
    assert(!restored.deserialize(bytes.data(),bytes.size()-1));
    auto corrupt=bytes;
    corrupt[9]^=0x4u;
    assert(!restored.deserialize(corrupt.data(),corrupt.size()));
    assert(restored.cleanliness()==upgraded.cleanliness());
    auto invalid=bytes;
    // impossible cleanliness value: recompute legitimate hash to prove
    // semantic validation, not just checksum comparison.
    invalid[4]=255;invalid[5]=invalid[6]=invalid[7]=0;
    uint32_t hash=2166136261u;
    for(size_t i=0;i<36;++i)hash=(hash^invalid[i])*16777619u;
    for(int i=0;i<4;++i)invalid[36+i]=static_cast<uint8_t>(hash>>(i*8));
    assert(!restored.deserialize(invalid.data(),invalid.size()));
    assert(restored.services()==upgraded.services());
    // Refusal is a distinct choice: it changes affinity, not service or condition.
    State refused;
    const int refusedFaction=trade::FactionFor(PatronKind::NightClerk);
    refused.turned_away(PatronKind::NightClerk);
    assert(refused.affinity(refusedFaction)==-2);
    assert(refused.services()==0&&refused.cleanliness()==20);
    for(int i=0;i<60000;++i)refused.turned_away(PatronKind::NightClerk);
    assert(refused.affinity(refusedFaction)==-100000);
    for(int i=0;i<trade::kFactions;++i)if(i!=refusedFaction)assert(refused.affinity(i)==0);
    // Real service histories change demand, not merely a displayed meter.
    trade::Trade market;
    State loyal, rejected;
    for(int i=0;i<24;++i) {
        loyal.served(PatronKind::SalihorskHauler,trade::FavoriteDrink(PatronKind::SalihorskHauler),-1,0);
        rejected.served(PatronKind::SalihorskHauler,0,-1,0);
    }
    assert(loyal.cleanliness()==rejected.cleanliness());
    assert(loyal.demand(PatronKind::SalihorskHauler,market)>rejected.demand(PatronKind::SalihorskHauler,market));
    int loyalVisits=0,rejectedVisits=0;
    for(int day=8;day<608;++day) {
        auto q=loyal.arrivals(day,market);
        assert(q==loyal.arrivals(day,market));
        unsigned seen=0;
        for(auto k:q) {
            unsigned bit=1u<<static_cast<unsigned>(k);
            assert(!(seen&bit));seen|=bit;
            loyalVisits+=(k==PatronKind::SalihorskHauler);
        }
        for(auto k:rejected.arrivals(day,market))rejectedVisits+=(k==PatronKind::SalihorskHauler);
    }
    assert(loyalVisits>rejectedVisits);
    assert(upgraded.demand(PatronKind::NightClerk,market)>rough.demand(PatronKind::NightClerk,market));
    std::array<uint8_t,State::kSerializedSize> demandBytes{};
    assert(loyal.serialize(demandBytes.data(),demandBytes.size()));
    State restoredDemand;
    assert(restoredDemand.deserialize(demandBytes.data(),demandBytes.size()));
    assert(loyal.arrivals(42,market)==restoredDemand.arrivals(42,market));
    std::cout<<"PASS deterministic demand and repeat-client preference "<<loyalVisits<<" vs "<<rejectedVisits<<"\\n";
    std::cout<<"PASS Red Ledger actual patron preference, venue condition, upgrades, durable checked state\n";
}
