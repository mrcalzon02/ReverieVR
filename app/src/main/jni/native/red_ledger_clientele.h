#ifndef REVERIE_RED_LEDGER_CLIENTELE_H
#define REVERIE_RED_LEDGER_CLIENTELE_H
#include "red_ledger_trade.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace reverie { namespace redledger { namespace clientele {
// Provisional author-requested service/cleanliness progression. No trash,
// cleaning minigame or cosmetic test: each successful sale changes the venue
// and builds a durable supplier-specific clientele history.
class State {
public:
    static constexpr size_t kSerializedSize=40u;
    int32_t cleanliness()const{return cleanliness_;}
    int32_t services()const{return services_;}
    int32_t last_disorder_day()const{return last_disorder_day_;}
    int disorder_risk(PatronKind patron,int drink,int comfort_tier)const {
        const int faction=trade::FactionFor(patron);
        if(faction<0||drink<0||drink>=trade::kDrinks)return 0;
        const auto env=trade::EnvironmentFor(patron);
        const int deficit=std::max(0,env.cleanliness_required-cleanliness_);
        const bool rival=drink>0&&trade::kDrinkCatalog[drink].faction!=faction;
        const bool spirits=drink>0&&(drink-1)%3==2;
        const int comfort=std::max(0,std::min(20,comfort_tier));
        return std::max(0,std::min(45,env.fight_risk+deficit/3+
            (rival?8:0)+(spirits?8:0)-comfort*2));
    }
    bool disorder_due(int day,int remaining,PatronKind patron,int drink,int comfort_tier)const {
        if(day<=7||day>1000000||day<=last_disorder_day_||remaining<1||remaining>4)return false;
        uint32_t seed=static_cast<uint32_t>(day)*0x9e3779b9u ^
            (static_cast<uint32_t>(remaining)*0x85ebca6bu) ^
            (static_cast<uint32_t>(patron)*0xc2b2ae35u);
        seed^=seed>>16;seed*=0x7feb352du;seed^=seed>>15;
        seed*=0x846ca68bu;seed^=seed>>16;
        return static_cast<int>(seed%100u)<disorder_risk(patron,drink,comfort_tier);
    }
    bool record_disorder(int day,PatronKind patron,int comfort_tier) {
        const int faction=trade::FactionFor(patron);
        if(day<=7||day>1000000||day<=last_disorder_day_||faction<0||services_==0)return false;
        last_disorder_day_=day;
        const int mitigation=std::max(0,std::min(6,comfort_tier));
        cleanliness_=trade::ClampCleanliness(cleanliness_-(8-mitigation));
        affinity_[static_cast<size_t>(faction)]=std::max(-100000,affinity(faction)-3);
        return true;
    }
    int32_t affinity(int faction)const{
        return faction>=0&&faction<trade::kFactions?affinity_[faction]:0;
    }
    bool comfortable(PatronKind patron)const{
        return trade::AcceptsCleanliness(patron,cleanliness_);
    }
    // Returns bounded reputation premium to apply BEFORE the committed sale.
    // Customers below cleanliness expectations still pay; their repeat-
    // clientele reputation bonus is reduced, not their already-taken cash.
    int reputation_premium(PatronKind patron,int raw)const{
        return comfortable(patron)?raw:0;
    }
    void served(PatronKind patron,int drink,int snack,int comfort_tier){
        if(services_<1000000)++services_;
        cleanliness_=trade::CleanlinessAfterService(
            cleanliness_,patron,comfort_tier);
        const int faction=trade::FactionFor(patron);
        if(faction<0||faction>=trade::kFactions)return;
        const bool liked=drink==trade::FavoriteDrink(patron)
            ||snack==trade::FavoriteSnack(patron);
        const int change=liked?2:-1;
        int32_t &value=affinity_[static_cast<size_t>(faction)];
        value=value+change>100000?100000:
              value+change< -100000?-100000:value+change;
    }
    // Refusal changes future custom, not service counts or room condition.
    void turned_away(PatronKind patron) {
        const int faction=trade::FactionFor(patron);
        if(faction>=0&&faction<trade::kFactions) {
            auto& value=affinity_[static_cast<size_t>(faction)];
            value=std::max(-100000,value-2);
        }
    }
    // Real paid interiors provide modest between-day recovery; zero tiers
    // do not magically clean a poor starter bar.
    void next_day(int total_comfort_tiers){
        const int tiers=total_comfort_tiers<0?0:
            total_comfort_tiers>20?20:total_comfort_tiers;
        cleanliness_=trade::ClampCleanliness(cleanliness_+tiers);
    }
    // Bounded daily demand: four distinct visitors, weighted without
    // replacement. A nonzero floor keeps every supplier recoverable.
    int demand(PatronKind patron,const trade::Trade& market) const {
        const int f=trade::FactionFor(patron);
        const int relation=std::max(-30,std::min(30,affinity(f)));
        const int deficit=std::max(0,trade::EnvironmentFor(patron).cleanliness_required-cleanliness_);
        const int stocked=(market.stock_drink(trade::FavoriteDrink(patron))>0?8:0)
                         +(market.stock_snack(trade::FavoriteSnack(patron))>0?4:0);
        // Poor conditions can displace even loyal demanding customers.
        const int comfort_factor=100-std::min(85,deficit*3/2);
        return std::max(4,(40+relation+stocked)*comfort_factor/100);
    }
    std::array<PatronKind,4> arrivals(int day,const trade::Trade& market) const {
        std::array<PatronKind,4> result{};
        std::array<int,6> weights{};
        for(unsigned i=0;i<weights.size();++i)
            weights[i]=demand(static_cast<PatronKind>(i),market);
        uint32_t rng=static_cast<uint32_t>(day)*0x9e3779b9u+0x85ebca6bu;
        if(!rng) rng=1;
        for(auto& patron:result) {
            int total=0;for(int w:weights)total+=w;
            rng^=rng<<13; rng^=rng>>17; rng^=rng<<5;
            int draw=static_cast<int>(rng%static_cast<uint32_t>(total));
            for(unsigned i=0;i<weights.size();++i) {
                if(draw<weights[i]) {
                    patron=static_cast<PatronKind>(i);
                    weights[i]=0;
                    break;
                }
                draw-=weights[i];
            }
        }
        return result;
    }
    bool serialize(uint8_t* out,size_t size)const{
        if(!out||size<kSerializedSize)return false;
        out[0]='C';out[1]='L';out[2]='I';out[3]=last_disorder_day_?'2':'1';
        // CLI2 uses previously unused high bits of the condition word.
        const int32_t condition=cleanliness_+(last_disorder_day_<<7);
        const int32_t values[8]={
            condition,services_,
            affinity_[0],affinity_[1],affinity_[2],
            affinity_[3],affinity_[4],affinity_[5]};
        for(size_t i=0;i<8;++i)
            for(int b=0;b<4;++b)
                out[4u+i*4u+static_cast<size_t>(b)]=
                    static_cast<uint8_t>(static_cast<uint32_t>(values[i])>>(b*8));
        uint32_t digest=2166136261u;
        for(size_t i=0;i<36u;++i)digest=(digest^out[i])*16777619u;
        for(int b=0;b<4;++b)
            out[36u+static_cast<size_t>(b)]=static_cast<uint8_t>(digest>>(b*8));
        return true;
    }
    bool deserialize(const uint8_t* data,size_t size){
        if(!data||size!=kSerializedSize||
           data[0]!='C'||data[1]!='L'||data[2]!='I'||(data[3]!='1'&&data[3]!='2'))return false;
        uint32_t digest=2166136261u;
        for(size_t i=0;i<36u;++i)digest=(digest^data[i])*16777619u;
        for(int b=0;b<4;++b)
            if(data[36u+static_cast<size_t>(b)]!=static_cast<uint8_t>(digest>>(b*8)))
                return false;
        int32_t values[8]={};
        for(size_t i=0;i<8;++i){
            uint32_t raw=0;
            for(int b=0;b<4;++b)
                raw|=static_cast<uint32_t>(data[4u+i*4u+static_cast<size_t>(b)])<<(b*8);
            values[i]=static_cast<int32_t>(raw);
        }
        if(values[0]<0)return false;
        const int day=data[3]=='2'?values[0]>>7:0;
        const int condition=data[3]=='2'?values[0]&127:values[0];
        if(condition>100||values[1]<0||values[1]>1000000||
           (data[3]=='2'&&(day<=7||day>1000000||values[1]==0)))return false;
        for(size_t i=2;i<8;++i)
            if(values[i]<-100000||values[i]>100000)return false;
        State candidate;
        candidate.cleanliness_=condition;
        candidate.last_disorder_day_=day;
        candidate.services_=values[1];
        for(int i=0;i<trade::kFactions;++i)
            candidate.affinity_[static_cast<size_t>(i)]=values[i+2];
        *this=candidate;
        return true;
    }
private:
    int32_t cleanliness_=trade::StartingCleanliness();
    int32_t services_=0;
    int32_t last_disorder_day_=0;
    std::array<int32_t,trade::kFactions> affinity_{};
};
}}}
#endif
