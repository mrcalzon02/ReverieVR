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
    State demanding, restoredVenue;
    for(int i=0;i<20;++i)demanding.served(PatronKind::NightClerk,
        trade::FavoriteDrink(PatronKind::NightClerk),-1,0);
    restoredVenue=demanding;
    for(int i=0;i<5;++i)restoredVenue.next_day(20);
    trade::Trade venueMarket;
    assert(restoredVenue.demand(PatronKind::NightClerk,venueMarket)>
        demanding.demand(PatronKind::NightClerk,venueMarket)*2);
    State incidents;
    assert(incidents.disorder_risk(PatronKind::SalihorskHauler,12,0)>
        incidents.disorder_risk(PatronKind::SalihorskHauler,10,10));
    assert(!incidents.disorder_due(7,4,PatronKind::SalihorskHauler,12,0));
    int incidentDay=8;
    while(incidentDay<200&&!incidents.disorder_due(incidentDay,4,PatronKind::SalihorskHauler,12,0))++incidentDay;
    assert(incidentDay<200);
    incidents.served(PatronKind::SalihorskHauler,12,-1,0);
    const int beforeDisorder=incidents.cleanliness();
    const int beforeAffinity=incidents.affinity(3);
    assert(incidents.record_disorder(incidentDay,PatronKind::SalihorskHauler,0));
    assert(incidents.cleanliness()==std::max(0,beforeDisorder-8)&&incidents.affinity(3)==beforeAffinity-3);
    assert(!incidents.record_disorder(incidentDay,PatronKind::SalihorskHauler,0));
    assert(!incidents.disorder_due(incidentDay,3,PatronKind::SalihorskHauler,12,0));
    std::array<uint8_t,State::kSerializedSize> incidentBytes{};
    assert(incidents.serialize(incidentBytes.data(),incidentBytes.size())&&incidentBytes[3]=='2');
    State reloadedIncident;
    assert(reloadedIncident.deserialize(incidentBytes.data(),incidentBytes.size()));
    assert(reloadedIncident.last_disorder_day()==incidentDay);
    assert(!reloadedIncident.disorder_due(incidentDay,3,PatronKind::SalihorskHauler,12,0));
    assert(reloadedIncident.affinity(3)==incidents.affinity(3));
    std::cout<<"PASS venue displacement, disorder risk and durable daily incident guard\n";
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
