#include "red_ledger_simulation.h"
#include "red_ledger_trade.h"

#include <algorithm>

namespace reverie {
namespace redledger {

namespace {

const std::array<PatronDefinition, 6> kPatrons = {{
    {PatronKind::RailWorker, "Union rail worker", 280, 1},
    {PatronKind::NightClerk, "Concordant clerk", 240, 1},
    {PatronKind::MilitiaVeteran, "Mazr veteran", 330, 2},
    {PatronKind::Mechanic, "Mozoli mechanic", 300, 1},
    {PatronKind::DirectorateCourier, "UED courier", 290, 1},
    {PatronKind::SalihorskHauler, "Salihorsk hauler", 310, 1}
}};

const std::array<SupplierOffer, 2> kSupplies = {{
    {SupplierItem::BeerCrate, "Eight-bottle beer crate", 900, 8, 0},
    {SupplierItem::CupSet, "Four mismatched cups", 320, 0, 4}
}};

EventType EventForDay(int32_t day) {
    const int32_t phase =
        (std::max(day, 1) - 1) % 3;
    switch (phase) {
        case 0:
            return EventType::ProtectionDemand;
        case 1:
            return EventType::Inspection;
        case 2:
        default:
            return EventType::SupplyInterruption;
    }
}

constexpr uint32_t kSaveMagic = 0x31534c52u;
constexpr uint32_t kSaveVersion = 3u;
constexpr uint32_t kQueueSaveVersion = 4u;

void WriteU32(
    uint8_t *buffer,
    size_t *offset,
    uint32_t value
) {
    buffer[*offset + 0u] =
        static_cast<uint8_t>(
            value & 0xffu
        );
    buffer[*offset + 1u] =
        static_cast<uint8_t>(
            (value >> 8u) & 0xffu
        );
    buffer[*offset + 2u] =
        static_cast<uint8_t>(
            (value >> 16u) & 0xffu
        );
    buffer[*offset + 3u] =
        static_cast<uint8_t>(
            (value >> 24u) & 0xffu
        );
    *offset += 4u;
}

bool ReadU32(
    const uint8_t *buffer,
    size_t size,
    size_t *offset,
    uint32_t *value
) {
    if (buffer == nullptr
        || offset == nullptr
        || value == nullptr
        || *offset > size
        || size - *offset < 4u) {
        return false;
    }

    *value =
        static_cast<uint32_t>(
            buffer[*offset + 0u]
        )
        | (
            static_cast<uint32_t>(
                buffer[*offset + 1u]
            ) << 8u
        )
        | (
            static_cast<uint32_t>(
                buffer[*offset + 2u]
            ) << 16u
        )
        | (
            static_cast<uint32_t>(
                buffer[*offset + 3u]
            ) << 24u
        );
    *offset += 4u;
    return true;
}

bool InRange(
    int32_t value,
    int32_t minimum,
    int32_t maximum
) {
    return value >= minimum
        && value <= maximum;
}

}  // namespace

Simulation::Simulation() {
    Reset();
}

void Simulation::Reset() {
    day_ = 1;
    cash_cents_ = 2200;
    debt_cents_ = 20000;
    beer_units_ = 6;
    clean_cups_ = 3;
    dirty_cups_ = 0;
    reputation_ = 0;
    pressure_ = 0;
    pending_payment_cents_ = 0;
    work_drink_state_ = DrinkState::None;
    last_ledger_ = {};
    OpenDay();
}

int32_t Simulation::day() const {
    return day_;
}

int32_t Simulation::cash_cents() const {
    return cash_cents_;
}

int32_t Simulation::debt_cents() const {
    return debt_cents_;
}

int32_t Simulation::beer_units() const {
    return beer_units_;
}

int32_t Simulation::clean_cups() const {
    return clean_cups_;
}

int32_t Simulation::dirty_cups() const {
    return dirty_cups_;
}

int32_t Simulation::reputation() const {
    return reputation_;
}

int32_t Simulation::pressure() const {
    return pressure_;
}

int32_t Simulation::patrons_remaining() const {
    return std::max(
        0,
        kPatronsPerDay
            - next_patron_index_
    );
}

int32_t Simulation::pending_payment_cents() const {
    return pending_payment_cents_;
}

bool Simulation::day_open() const {
    return day_open_;
}

EventType Simulation::current_event() const {
    return event_;
}

DrinkState Simulation::work_drink_state() const {
    return work_drink_state_;
}

bool Simulation::protection_paid() const {
    return protection_paid_;
}

const PatronDefinition *Simulation::current_patron() const {
    if (!day_open_
        || next_patron_index_
            >= kPatronsPerDay) {
        return nullptr;
    }

    const PatronKind kind =
        patron_queue_[next_patron_index_];

    for (const PatronDefinition &patron
         : kPatrons) {
        if (patron.kind == kind) {
            return &patron;
        }
    }
    return nullptr;
}

const DayLedger &Simulation::last_ledger() const {
    return last_ledger_;
}

bool Simulation::Serialize(
    uint8_t *buffer,
    size_t capacity,
    size_t *out_size
) const {
    if (out_size == nullptr) {
        return false;
    }

    *out_size = kSerializedSize;
    if (buffer == nullptr
        || capacity < kSerializedSize) {
        return false;
    }

    size_t offset = 0u;
    auto write_int =
        [&](int32_t value) {
            WriteU32(
                buffer,
                &offset,
                static_cast<uint32_t>(
                    value
                )
            );
        };

    WriteU32(
        buffer,
        &offset,
        kSaveMagic
    );
    WriteU32(
        buffer,
        &offset,
        custom_queue_ ? kQueueSaveVersion : kSaveVersion
    );

    write_int(day_);
    write_int(cash_cents_);
    write_int(debt_cents_);
    write_int(beer_units_);
    write_int(clean_cups_);
    write_int(dirty_cups_);
    write_int(reputation_);
    write_int(pressure_);
    write_int(
        static_cast<int32_t>(
            event_
        )
    );
    write_int(day_open_ ? 1 : 0);
    write_int(
        protection_paid_ ? 1 : 0
    );
    write_int(opening_cash_cents_);
    write_int(sales_cents_);
    write_int(supply_spend_cents_);
    write_int(protection_spend_cents_);
    write_int(inspection_fines_cents_);
    write_int(served_today_);
    write_int(lost_today_);
    write_int(day_reputation_delta_);
    write_int(day_pressure_delta_);
    // V4 uses the existing cursor word: 3 cursor bits + 4 x 3 patron bits.
    // The composite size and all other field offsets are unchanged.
    uint32_t queue_word=static_cast<uint32_t>(next_patron_index_);
    if(custom_queue_)
        for(size_t i=0;i<patron_queue_.size();++i)
            queue_word |= static_cast<uint32_t>(patron_queue_[i]) << (3u+3u*i);
    write_int(static_cast<int32_t>(queue_word));
    write_int(
        static_cast<int32_t>(
            work_drink_state_
        )
    );
    write_int(pending_payment_cents_);

    write_int(last_ledger_.day);
    write_int(
        last_ledger_.opening_cash_cents
    );
    write_int(last_ledger_.sales_cents);
    write_int(
        last_ledger_.supply_spend_cents
    );
    write_int(
        last_ledger_.protection_spend_cents
    );
    write_int(
        last_ledger_.inspection_fines_cents
    );
    write_int(
        last_ledger_.debt_service_cents
    );
    write_int(
        last_ledger_.closing_cash_cents
    );
    write_int(
        last_ledger_.patrons_served
    );
    write_int(last_ledger_.patrons_lost);
    write_int(
        last_ledger_.ending_beer_units
    );
    write_int(
        last_ledger_.ending_clean_cups
    );
    write_int(
        last_ledger_.ending_dirty_cups
    );
    write_int(
        last_ledger_.reputation_delta
    );
    write_int(
        last_ledger_.pressure_delta
    );

    return offset == kSerializedSize;
}

bool Simulation::Deserialize(
    const uint8_t *buffer,
    size_t size,
    bool allow_trade_prices
) {
    if (buffer == nullptr
        || size != kSerializedSize) {
        return false;
    }

    size_t offset = 0u;
    uint32_t magic = 0u;
    uint32_t version = 0u;

    if (!ReadU32(
            buffer,
            size,
            &offset,
            &magic
        )
        || !ReadU32(
            buffer,
            size,
            &offset,
            &version
        )
        || magic != kSaveMagic
        || (version != kSaveVersion && version != kQueueSaveVersion)) {
        return false;
    }

    auto read_int =
        [&](int32_t *value) {
            uint32_t raw = 0u;
            if (!ReadU32(
                    buffer,
                    size,
                    &offset,
                    &raw
                )) {
                return false;
            }
            *value =
                static_cast<int32_t>(raw);
            return true;
        };

    int32_t day = 0;
    int32_t cash = 0;
    int32_t debt = 0;
    int32_t beer = 0;
    int32_t clean = 0;
    int32_t dirty = 0;
    int32_t reputation = 0;
    int32_t pressure = 0;
    int32_t event = 0;
    int32_t day_open = 0;
    int32_t protection_paid = 0;
    int32_t opening_cash = 0;
    int32_t sales = 0;
    int32_t supply_spend = 0;
    int32_t protection_spend = 0;
    int32_t inspection_fines = 0;
    int32_t served = 0;
    int32_t lost = 0;
    int32_t reputation_delta = 0;
    int32_t pressure_delta = 0;
    int32_t next_patron = 0;
    int32_t drink_state = 0;
    int32_t pending_payment = 0;

    DayLedger ledger = {};

    if (!read_int(&day)
        || !read_int(&cash)
        || !read_int(&debt)
        || !read_int(&beer)
        || !read_int(&clean)
        || !read_int(&dirty)
        || !read_int(&reputation)
        || !read_int(&pressure)
        || !read_int(&event)
        || !read_int(&day_open)
        || !read_int(&protection_paid)
        || !read_int(&opening_cash)
        || !read_int(&sales)
        || !read_int(&supply_spend)
        || !read_int(&protection_spend)
        || !read_int(&inspection_fines)
        || !read_int(&served)
        || !read_int(&lost)
        || !read_int(&reputation_delta)
        || !read_int(&pressure_delta)
        || !read_int(&next_patron)
        || !read_int(&drink_state)
        || !read_int(&pending_payment)
        || !read_int(&ledger.day)
        || !read_int(
            &ledger.opening_cash_cents
        )
        || !read_int(&ledger.sales_cents)
        || !read_int(
            &ledger.supply_spend_cents
        )
        || !read_int(
            &ledger.protection_spend_cents
        )
        || !read_int(
            &ledger.inspection_fines_cents
        )
        || !read_int(
            &ledger.debt_service_cents
        )
        || !read_int(
            &ledger.closing_cash_cents
        )
        || !read_int(
            &ledger.patrons_served
        )
        || !read_int(
            &ledger.patrons_lost
        )
        || !read_int(
            &ledger.ending_beer_units
        )
        || !read_int(
            &ledger.ending_clean_cups
        )
        || !read_int(
            &ledger.ending_dirty_cups
        )
        || !read_int(
            &ledger.reputation_delta
        )
        || !read_int(
            &ledger.pressure_delta
        )
        || offset != kSerializedSize) {
        return false;
    }

    // Decode the exact saved queue before validating the pending receipt.
    std::array<PatronKind, kPatronsPerDay> restored_queue{};
    if(version==kQueueSaveVersion) {
        const uint32_t packed=static_cast<uint32_t>(next_patron);
        if(packed>>15u) return false;
        next_patron=static_cast<int32_t>(packed&7u);
        unsigned seen=0;
        for(size_t i=0;i<restored_queue.size();++i) {
            const unsigned kind=(packed>>(3u+3u*i))&7u;
            if(kind>=kPatrons.size() || (seen&(1u<<kind))) return false;
            seen|=1u<<kind;
            restored_queue[i]=static_cast<PatronKind>(kind);
        }
    } else {
        if(day<1) return false;
        for(size_t i=0;i<restored_queue.size();++i)
            restored_queue[i]=kPatrons[(static_cast<size_t>(day-1)+i)%kPatrons.size()].kind;
    }

    const int32_t outstanding_service =
        pending_payment > 0
            ? 1
            : 0;

    if (!InRange(day, 1, 1000000)
        || !InRange(
            cash,
            0,
            1000000000
        )
        || !InRange(
            debt,
            0,
            1000000000
        )
        || !InRange(beer, 0, kMaxStockUnits)
        || !InRange(clean, 0, kMaxStockUnits)
        || !InRange(dirty, 0, kMaxStockUnits)
        || !InRange(
            reputation,
            -100000,
            100000
        )
        || !InRange(
            pressure,
            0,
            100000
        )
        || !InRange(
            event,
            static_cast<int32_t>(
                EventType::None
            ),
            static_cast<int32_t>(
                EventType::SupplyInterruption
            )
        )
        || day_open != 1
        || !InRange(
            protection_paid,
            0,
            1
        )
        || !InRange(
            opening_cash,
            0,
            1000000000
        )
        || !InRange(
            sales,
            0,
            1000000000
        )
        || !InRange(
            supply_spend,
            0,
            1000000000
        )
        || !InRange(
            protection_spend,
            0,
            1000000000
        )
        || !InRange(
            inspection_fines,
            0,
            1000000000
        )
        || !InRange(
            served,
            0,
            kPatronsPerDay
        )
        || !InRange(
            lost,
            0,
            kPatronsPerDay
        )
        || !InRange(
            reputation_delta,
            -100000,
            100000
        )
        || !InRange(
            pressure_delta,
            -100000,
            100000
        )
        || !InRange(
            next_patron,
            0,
            kPatronsPerDay
        )
        || !InRange(
            drink_state,
            static_cast<int32_t>(
                DrinkState::None
            ),
            static_cast<int32_t>(
                DrinkState::FilledCup
            )
        )
        || !InRange(
            pending_payment,
            0,
            1000
        )
        || event
            != static_cast<int32_t>(
                EventForDay(day)
            )
        || (
            protection_paid != 0
            && event
                != static_cast<int32_t>(
                    EventType::ProtectionDemand
                )
        )
        || served + lost
            != next_patron
                + outstanding_service
        || (
            pending_payment > 0
            && (
                next_patron
                    >= kPatronsPerDay
                || drink_state
                    != static_cast<int32_t>(
                        DrinkState::None
                    )
            )
        )
        || (
            drink_state
                != static_cast<int32_t>(
                    DrinkState::None
                )
            && (
                pending_payment != 0
                || next_patron
                    >= kPatronsPerDay
            )
        )) {
        return false;
    }

    if (!InRange(
            ledger.day,
            0,
            day
        )
        || !InRange(
            ledger.opening_cash_cents,
            0,
            1000000000
        )
        || !InRange(
            ledger.sales_cents,
            0,
            1000000000
        )
        || !InRange(
            ledger.supply_spend_cents,
            0,
            1000000000
        )
        || !InRange(
            ledger.protection_spend_cents,
            0,
            1000000000
        )
        || !InRange(
            ledger.inspection_fines_cents,
            0,
            1000000000
        )
        || !InRange(
            ledger.debt_service_cents,
            0,
            1000000000
        )
        || !InRange(
            ledger.closing_cash_cents,
            0,
            1000000000
        )
        || !InRange(
            ledger.patrons_served,
            0,
            kPatronsPerDay
        )
        || !InRange(
            ledger.patrons_lost,
            0,
            kPatronsPerDay
        )
        || !InRange(
            ledger.ending_beer_units,
            0,
            100000
        )
        || !InRange(
            ledger.ending_clean_cups,
            0,
            100000
        )
        || !InRange(
            ledger.ending_dirty_cups,
            0,
            100000
        )
        || !InRange(
            ledger.reputation_delta,
            -100000,
            100000
        )
        || !InRange(
            ledger.pressure_delta,
            -100000,
            100000
        )) {
        return false;
    }

    // Validate the outstanding payment against the deterministic patron
    // queue BEFORE mutating the current simulation. Failed loads are atomic.
    if (pending_payment > 0) {
        if(next_patron<0 || next_patron>=kPatronsPerDay) return false;
        const int32_t base_price =
            kPatrons[static_cast<size_t>(restored_queue[static_cast<size_t>(next_patron)])].drink_price_cents;
        if ((allow_trade_prices
                ? (pending_payment < base_price
                   || pending_payment > base_price + 700)
                : pending_payment != base_price)) {
            return false;
        }
    }

    day_ = day;
    cash_cents_ = cash;
    debt_cents_ = debt;
    beer_units_ = beer;
    clean_cups_ = clean;
    dirty_cups_ = dirty;
    reputation_ = reputation;
    pressure_ = pressure;
    event_ =
        static_cast<EventType>(event);
    day_open_ = true;
    protection_paid_ =
        protection_paid != 0;
    opening_cash_cents_ = opening_cash;
    sales_cents_ = sales;
    supply_spend_cents_ = supply_spend;
    renovation_spend_cents_ = supply_spend ? -1 : 0;
    ledger.renovation_spend_cents = ledger.supply_spend_cents ? -1 : 0;
    protection_spend_cents_ =
        protection_spend;
    inspection_fines_cents_ =
        inspection_fines;
    served_today_ = served;
    lost_today_ = lost;
    day_reputation_delta_ =
        reputation_delta;
    day_pressure_delta_ =
        pressure_delta;
    next_patron_index_ = next_patron;
    work_drink_state_ =
        static_cast<DrinkState>(
            drink_state
        );
    pending_payment_cents_ =
        pending_payment;
    last_ledger_ = ledger;
    patron_queue_=restored_queue;
    custom_queue_=version==kQueueSaveVersion;

    return true;
}

bool Simulation::TakeCleanCup() {
    if (!day_open_
        || current_patron() == nullptr
        || pending_payment_cents_ != 0
        || work_drink_state_
            != DrinkState::None
        || clean_cups_ <= 0) {
        return false;
    }

    --clean_cups_;
    work_drink_state_ =
        DrinkState::EmptyCup;
    return true;
}

bool Simulation::ReturnHeldCup() {
    if (!day_open_
        || work_drink_state_
            != DrinkState::EmptyCup
        || pending_payment_cents_ != 0
        || clean_cups_ >= kMaxStockUnits) {
        return false;
    }

    ++clean_cups_;
    work_drink_state_ =
        DrinkState::None;
    return true;
}

// Drain and clean the held cup without refunding the poured product.
bool Simulation::DiscardHeldDrink() {
    if (!day_open_ || work_drink_state_ != DrinkState::FilledCup
        || pending_payment_cents_ != 0 || clean_cups_ >= kMaxStockUnits)
        return false;
    ++clean_cups_;
    work_drink_state_ = DrinkState::None;
    return true;
}

bool Simulation::FillHeldCup() {
    if (!day_open_
        || work_drink_state_
            != DrinkState::EmptyCup
        || pending_payment_cents_ != 0
        || beer_units_ <= 0) {
        return false;
    }

    --beer_units_;
    work_drink_state_ =
        DrinkState::FilledCup;
    return true;
}

bool Simulation::FillSpecialDrink() {
    if (!day_open_ || current_patron() == nullptr
        || pending_payment_cents_ != 0
        || work_drink_state_ != DrinkState::EmptyCup) return false;
    // Other beers and spirits use separate faction stock, not house lager.
    work_drink_state_ = DrinkState::FilledCup;
    return true;
}

bool Simulation::RecordGrocerySale(int32_t cents) {
    if (!day_open_ || pending_payment_cents_ || work_drink_state_ != DrinkState::None ||
        cents <= 0 || cents > 1000 || cash_cents_ > 1000000000-cents ||
        sales_cents_ > 1000000000-cents) return false;
    cash_cents_ += cents;
    sales_cents_ += cents;
    return true;
}

bool Simulation::BrandedSupplierAvailable(int32_t faction) const {
    if (!day_open_ || faction < 0 || faction >= trade::kFactions)
        return false;
    if (event_ != EventType::SupplyInterruption)
        return true;
    // Keep the opening-week story intact. From day 9 on, a disruption
    // closes one branded supplier, rotating in catalog order. The saved
    // day is the only input: reopening the save cannot reshuffle it.
    return day_ >= 9 && faction != ((day_ / 3) - 3) % trade::kFactions;
}

bool Simulation::SpendBrandedStock(int32_t faction, int32_t cents) {
    return BrandedSupplierAvailable(faction) && DebitStock(cents);
}

bool Simulation::SpendSpecialStock(int32_t cents) {
    return day_open_ && event_ != EventType::SupplyInterruption && DebitStock(cents);
}

bool Simulation::SpendRenovation(int32_t cents,int32_t faction) {
    // Named contractors obey the same individual supply availability as
    // their faction's merchandise; independent purchases retain the old rule.
    if(faction<-1||faction>=trade::kFactions)return false;
    if (!(faction<0?SpendSpecialStock(cents):SpendBrandedStock(faction,cents))) return false;
    // If a legacy save began with mixed spend, finish this shift without
    // guessing its split; the next full shift starts with exact books.
    if (renovation_spend_cents_ >= 0) renovation_spend_cents_ += cents;
    return true;
}

bool Simulation::RestoreRenovationSplit(int32_t open, int32_t closed) {
    const auto valid=[](int32_t value, int32_t total) {
        return value>=-1 && value<=total && (value!=-1 || total>0);
    };
    if (!valid(open,supply_spend_cents_) || !valid(closed,last_ledger_.supply_spend_cents))
        return false;
    renovation_spend_cents_=open;
    last_ledger_.renovation_spend_cents=closed;
    return true;
}

bool Simulation::DebitStock(int32_t cents) {
    if (cents <= 0 || cents > 100000
        || cash_cents_ < cents || supply_spend_cents_ > 999900000)
        return false;
    cash_cents_ -= cents;
    supply_spend_cents_ += cents;
    return true;
}

bool Simulation::ApplyServicePremium(int32_t cents,
                                     int32_t reputation_points) {
    if (!day_open_ || current_patron() == nullptr
        || work_drink_state_ != DrinkState::None
        || pending_payment_cents_ <= 0 || cents < 0 || cents > 700
        || reputation_points < 0 || reputation_points > 4
        || pending_payment_cents_ > 1000-cents)
        return false;
    pending_payment_cents_ += cents;
    reputation_ += reputation_points;
    day_reputation_delta_ += reputation_points;
    return true;
}

bool Simulation::ApplyServiceDisorder() {
    if(!day_open_||day_<=7||pending_payment_cents_<=0||
       work_drink_state_!=DrinkState::None)return false;
    const int rep_loss=std::min(2,std::max(0,reputation_+100000));
    const int pressure_gain=std::min(3,std::max(0,100000-pressure_));
    reputation_-=rep_loss;day_reputation_delta_-=rep_loss;
    pressure_+=pressure_gain;day_pressure_delta_+=pressure_gain;
    return true;
}

bool Simulation::ServeHeldCup() {
    const PatronDefinition *patron =
        current_patron();

    if (!day_open_
        || patron == nullptr
        || work_drink_state_
            != DrinkState::FilledCup
        || pending_payment_cents_ != 0
        || dirty_cups_ >= kMaxStockUnits) {
        return false;
    }

    work_drink_state_ =
        DrinkState::None;
    ++dirty_cups_;
    pending_payment_cents_ =
        patron->drink_price_cents;
    ++served_today_;
    reputation_ +=
        patron->reputation_on_service;
    day_reputation_delta_ +=
        patron->reputation_on_service;
    return true;
}

bool Simulation::CollectPayment() {
    if (!day_open_
        || current_patron() == nullptr
        || pending_payment_cents_ <= 0
        || work_drink_state_
            != DrinkState::None) {
        return false;
    }

    cash_cents_ +=
        pending_payment_cents_;
    sales_cents_ +=
        pending_payment_cents_;
    pending_payment_cents_ = 0;
    ++next_patron_index_;
    return true;
}

bool Simulation::TurnAwayCurrentPatron() {
    if (!day_open_
        || current_patron() == nullptr
        || pending_payment_cents_ != 0
        || work_drink_state_
            != DrinkState::None) {
        return false;
    }

    ++lost_today_;
    --reputation_;
    --day_reputation_delta_;
    ++pressure_;
    ++day_pressure_delta_;
    ++next_patron_index_;
    return true;
}

bool Simulation::WashOneCup() {
    if (!day_open_
        || dirty_cups_ <= 0
        || clean_cups_ >= kMaxStockUnits) {
        return false;
    }

    --dirty_cups_;
    ++clean_cups_;
    return true;
}

bool Simulation::BuySupply(
    SupplierItem item
) {
    if (!day_open_
        || event_
            == EventType::SupplyInterruption) {
        return false;
    }

    const SupplierOffer *offer =
        FindOffer(item);
    // Cups are clean, dirty, or in hand. Existing saves check each count;
    // prevent new cup sets from overfilling their combined physical pool.
    const int64_t all_cups=static_cast<int64_t>(clean_cups_)+dirty_cups_
        +(work_drink_state_==DrinkState::None?0:1);

    if (offer == nullptr
        || cash_cents_ < offer->cost_cents
        || offer->beer_units < 0 || offer->clean_cups < 0
        || beer_units_ > kMaxStockUnits - offer->beer_units
        || clean_cups_ > kMaxStockUnits - offer->clean_cups
        || (offer->clean_cups>0 && all_cups+offer->clean_cups>kMaxStockUnits)
        // The day-ledger's supply spending is also checked on load.
        // Reject overflow before debiting a legitimate player's cash.
        || supply_spend_cents_ > 1000000000 - offer->cost_cents) {
        return false;
    }

    cash_cents_ -= offer->cost_cents;
    supply_spend_cents_ +=
        offer->cost_cents;
    beer_units_ += offer->beer_units;
    clean_cups_ += offer->clean_cups;
    return true;
}

bool Simulation::PayProtection() {
    if (!day_open_
        || event_
            != EventType::ProtectionDemand
        || protection_paid_
        || cash_cents_
            < kProtectionCostCents) {
        return false;
    }

    cash_cents_ -= kProtectionCostCents;
    protection_spend_cents_ +=
        kProtectionCostCents;
    protection_paid_ = true;

    if (pressure_ > 0) {
        --pressure_;
        --day_pressure_delta_;
    }
    return true;
}

DayLedger Simulation::CloseDay() {
    if (!day_open_
        || patrons_remaining() != 0
        || pending_payment_cents_ != 0
        || work_drink_state_
            != DrinkState::None) {
        return last_ledger_;
    }

    if (event_
            == EventType::ProtectionDemand
        && !protection_paid_) {
        pressure_ += 3;
        day_pressure_delta_ += 3;
        --reputation_;
        --day_reputation_delta_;
    }

    if (event_
            == EventType::Inspection
        && dirty_cups_ > clean_cups_) {
        const int32_t fine =
            std::min(
                cash_cents_,
                kInspectionFineCents
            );
        cash_cents_ -= fine;
        inspection_fines_cents_ += fine;
        ++pressure_;
        ++day_pressure_delta_;
    }

    const int32_t debt_payment=std::min({cash_cents_,debt_cents_,kDailyDebtServiceCents});
    cash_cents_-=debt_payment;
    debt_cents_-=debt_payment;

    last_ledger_.day = day_;
    last_ledger_.opening_cash_cents =
        opening_cash_cents_;
    last_ledger_.sales_cents =
        sales_cents_;
    last_ledger_.supply_spend_cents =
        supply_spend_cents_;
    last_ledger_.renovation_spend_cents = renovation_spend_cents_;
    last_ledger_.protection_spend_cents =
        protection_spend_cents_;
    last_ledger_.inspection_fines_cents =
        inspection_fines_cents_;
    last_ledger_.debt_service_cents =
        debt_payment;
    last_ledger_.closing_cash_cents =
        cash_cents_;
    last_ledger_.patrons_served =
        served_today_;
    last_ledger_.patrons_lost =
        lost_today_;
    last_ledger_.ending_beer_units =
        beer_units_;
    last_ledger_.ending_clean_cups =
        clean_cups_;
    last_ledger_.ending_dirty_cups =
        dirty_cups_;
    last_ledger_.reputation_delta =
        day_reputation_delta_;
    last_ledger_.pressure_delta =
        day_pressure_delta_;

    day_open_ = false;
    ++day_;
    OpenDay();
    return last_ledger_;
}

const std::array<PatronDefinition, 6> &
Simulation::PatronCatalog() {
    return kPatrons;
}

const std::array<SupplierOffer, 2> &
Simulation::SupplierCatalog() {
    return kSupplies;
}

void Simulation::OpenDay() {
    day_open_ = true;
    event_ = EventForDay(day_);
    protection_paid_ = false;
    pending_payment_cents_ = 0;
    work_drink_state_ =
        DrinkState::None;
    opening_cash_cents_ =
        cash_cents_;
    sales_cents_ = 0;
    supply_spend_cents_ = 0;
    renovation_spend_cents_ = 0;
    protection_spend_cents_ = 0;
    inspection_fines_cents_ = 0;
    served_today_ = 0;
    lost_today_ = 0;
    day_reputation_delta_ = 0;
    day_pressure_delta_ = 0;
    next_patron_index_ = 0;
    BuildPatronQueue();
}

bool Simulation::SetPatronQueue(const std::array<PatronKind,4>& queue) {
    if(!day_open_ || next_patron_index_!=0 || served_today_ || lost_today_ ||
       pending_payment_cents_ || work_drink_state_!=DrinkState::None) return false;
    unsigned seen=0;
    for(auto patron:queue) {
        const unsigned kind=static_cast<unsigned>(patron);
        if(kind>=kPatrons.size() || (seen&(1u<<kind))) return false;
        seen|=1u<<kind;
    }
    patron_queue_=queue;
    custom_queue_=true;
    return true;
}

void Simulation::BuildPatronQueue() {
    custom_queue_=false;
    const int32_t rotation =
        (day_ - 1)
        % static_cast<int32_t>(
            kPatrons.size()
        );

    for (int32_t index = 0;
         index < kPatronsPerDay;
         ++index) {
        patron_queue_[index] =
            kPatrons[
                static_cast<size_t>(
                    (rotation + index)
                    % static_cast<int32_t>(
                        kPatrons.size()
                    )
                )
            ].kind;
    }
}

const SupplierOffer *Simulation::FindOffer(
    SupplierItem item
) const {
    for (const SupplierOffer &offer
         : kSupplies) {
        if (offer.item == item) {
            return &offer;
        }
    }
    return nullptr;
}

}  // namespace redledger
}  // namespace reverie
