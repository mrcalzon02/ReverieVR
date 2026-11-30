// Actual module Update route with a synthetic walkable harbor fixture.
// This does not certify real Sitka geography, packaged startup or headset input.
#define REVERIE_SITKA_INTEGRATION_RANGE 1
#include "../../main/jni/native/sitka_terrain_module.cpp"
#include <cassert>
#include <cstring>
#include <iostream>
using namespace reverie::sitka;
namespace {
std::string saved;
bool fail_write=false;
int32_t Read(const char*,void* buffer,uint32_t capacity,uint32_t* size){
    if(saved.empty())return REVERIE_NATIVE_SAVE_NOT_FOUND;
    *size=static_cast<uint32_t>(saved.size());
    if(!buffer)return REVERIE_NATIVE_SAVE_OK;
    if(capacity<saved.size())return REVERIE_NATIVE_SAVE_BUFFER_TOO_SMALL;
    std::memcpy(buffer,saved.data(),saved.size());return REVERIE_NATIVE_SAVE_OK;
}
int32_t Write(const char*,const void* data,uint32_t size){
    if(fail_write)return -1;
    saved.assign(static_cast<const char*>(data),size);return REVERIE_NATIVE_SAVE_OK;
}
}
int main(){
    ReverieNativeHostV1 host{};
    host.struct_size=sizeof(host);host.abi_version=REVERIE_NATIVE_MODULE_ABI_VERSION;
    host.read_save=Read;host.write_save=Write;
    State world;world.host=&host;
    world.terrain.vertices={
        {-20,0,-20,0,0,0},{20,0,-20,0,0,0},
        {20,0,20,0,0,0},{-20,0,20,0,0,0}};
    world.terrain.indices={0,1,2,0,2,3};
    world.walk_session.reset(new FreeRoamSession(
        world.terrain,world.waters,world.shore_colliders,true,0.,0.));
    world.harbor_sites.push_back({"crescent","fixture_desk",HarborLocationKind::ServiceDesk,6,0});
    assert(world.fishing.Load(Store(&world))==FishingLoad::Fresh);
    auto& j=world.fishing.fishing.journal;
    assert(j.hull_tier==0u&&j.gear==0u&&j.reel_level==0u&&j.line_level==0u);
    assert(j.lure_level==0u&&j.shore_kit_level==0u);
    assert(j.fish_inventory[1]==1u&&j.shellfish_inventory==1u&&j.starter_tokens==1u);
    assert(kStarterGearInfiniteDurability&&kBasicBaitInfinite);
    assert(world.fishing.Flush(Store(&world)));
    ReverieNativeInputV1 in{};
    in.struct_size=sizeof(in);in.delta_seconds=.05f;
    in.listener_valid=1u;in.listener_right[0]=1.f;
    // VrShellRenderer supplies resting head Y=0 and hand Y=-0.34 m.
    in.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;in.pointer_origin[1]=-.34f;in.pointer_direction[0]=1.f;
    // Out of reach cannot open the office or consume the stock fish.
    in.primary_down=1u;Update(&world,&in);assert(!world.harbor_shop.open());
    in.primary_down=0u;in.move_x=1.f;
    for(int n=0;n<30;++n)Update(&world,&in);
    in.move_x=0.f;
    assert(world.walk_session->pose().x>4.f);
    in.primary_down=1u;Update(&world,&in);
    assert(world.harbor_shop.open());
    assert(world.harbor_shop.selected()==kPurchaseItems);
    const auto pose=world.walk_session->pose();
    // Opening press and holding it cannot sell or cast.
    in.move_x=1.f;Update(&world,&in);in.move_x=0.f;
    assert(world.walk_session->pose().x==pose.x&&j.fish_inventory[1]==1u);
    assert(world.fishing.fishing.phase==FishingPhase::Ready);
    // Exercise the ACTUAL Sitka module, not just the pure focus helper:
    // Quick Menu must withdraw the full pointer without paying or walking.
    const std::string shopBeforeLoss=SaveJournal(j);
    auto withdrawn=in;withdrawn.pointer_kind=REVERIE_NATIVE_POINTER_NONE;
    withdrawn.primary_down=withdrawn.secondary_down=1u;
    withdrawn.move_y=-1.f;
    for(int frame=0;frame<35;++frame)Update(&world,&withdrawn);
    assert(world.harbor_shop.open()&&SaveJournal(j)==shopBeforeLoss);
    assert(world.walk_session->pose().x==pose.x);
    in.primary_down=in.secondary_down=1u;in.move_y=-1.f;
    Update(&world,&in); // pointer returned; old held controls still blocked
    assert(SaveJournal(j)==shopBeforeLoss);
    in.primary_down=in.secondary_down=0u;in.move_y=0.f;
    Update(&world,&in); // only an all-neutral frame re-arms gameplay
    assert(SaveJournal(j)==shopBeforeLoss);
    auto release=[&]{in.primary_down=0u;in.move_y=0.f;Update(&world,&in);};
    auto select=[&]{release();in.primary_down=1u;Update(&world,&in);};
    auto next=[&]{release();in.move_y=-1.f;Update(&world,&in);in.move_y=0.f;};
    select();assert(j.credits==100u&&j.fish_inventory[1]==0u);
    select();assert(j.credits==100u); // empty sale rejected
    next();select();assert(j.credits==125u&&j.shellfish_inventory==0u);
    next();select();assert(j.starter_tokens==0u&&RegisteredFindCount(j)==1u);
    select();assert(RegisteredFindCount(j)==1u&&j.credits==125u);
    // First rod level is row 17. Scroll the same live UI, do not call purchase directly.
    while(world.harbor_shop.selected()!=17u)next();
    assert(HarborOffer(j,17u).unlocked);
    select();assert(j.gear==1u&&j.credits==90u);
    assert(!NextEquipment(j,Equipment::Rod).unlocked);
    const auto panel=HarborShopPanel(world.harbor_shop,world.fishing);
    assert(panel[2].find("INFINITE")!=std::string::npos);
    Journal check;assert(LoadJournal(saved,check)&&check.gear==1u&&check.credits==90u);
    // New finds are pending until registration. Live animals/cultural sites remain records.
    assert(world.fishing.Discover(7u,BeachFind::Shell));
    assert(!NextEquipment(j,Equipment::Rod).unlocked);
    while(world.harbor_shop.selected()!=kPurchaseItems+2u)next();
    fail_write=true;select();assert(j.submitted_beach_sites==(uint64_t(1)<<7u));
    assert(world.fishing.dirty&&world.fishing.write_failed);
    assert(HarborShopPanel(world.harbor_shop,world.fishing)[4].find("SAVE FAILED")!=std::string::npos);
    fail_write=false;Pause(&world);assert(!world.fishing.dirty);
    assert(LoadJournal(saved,check)&&NextEquipment(check,Equipment::Rod).unlocked);
    // Reopen from the same host slot without replenishing sold supplies.
    FishingSession restored;assert(restored.Load(Store(&world))==FishingLoad::Restored);
    assert(restored.fishing.journal.fish_inventory[1]==0u);
    assert(restored.fishing.journal.shellfish_inventory==0u);
    assert(restored.fishing.journal.starter_tokens==0u);
    // Starter supplies stay available after repeated casts and cancellations.
    Fishing fallback;fallback.journal=StarterJournal();
    for(unsigned n=0;n<2000u;++n){
        assert(fallback.Cast(true,2.f));fallback.Step(.016f,false,true);
    }
    assert(fallback.journal.gear==0u&&fallback.journal.lure_level==0u);
    assert(fallback.journal.fish_inventory[1]==1u&&fallback.journal.starter_tokens==1u);
    auto corrupt=SaveJournal(check);corrupt+="1\n";
    const auto unchanged=SaveJournal(check);
    assert(!LoadJournal(corrupt,check)&&SaveJournal(check)==unchanged);
    // Separate fully native Update route: an authored inert shellfish bundle,
    // aimed once on grounded shore, enters the same saved inventory and can
    // then be sold at the existing shop. No made-up world source is shipped.
    State harvest;harvest.host=&host;harvest.terrain=world.terrain;
    harvest.walk_session.reset(new FreeRoamSession(
        harvest.terrain,harvest.waters,harvest.shore_colliders,true,0.,0.));
    harvest.harbor_sites=world.harbor_sites;
    harvest.beach_sites=ParseBeachSites(
        std::string("SITKA-BEACH-1\nP|fixture|")+std::string(64,'a')+
        "|EPSG32608|reviewed\nO|0|0\n"
        "D|2|shellfish_bundle|1|0|gravel\n"
        "D|3|shellfish_bundle|1.3|0|gravel\n",0.,0.);
    assert(harvest.fishing.Load(Store(&harvest))==FishingLoad::Restored);
    auto& haul=harvest.fishing.fishing.journal;
    assert(haul.credits==90u&&haul.shellfish_inventory==0u);
    ReverieNativeInputV1 hand{};
    hand.struct_size=sizeof(hand);hand.delta_seconds=.05f;
    hand.listener_valid=1u;
    hand.listener_right[0]=1.f;
    hand.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
    hand.pointer_origin[1]=-.34f;
    hand.pointer_direction[0]=.637f;hand.pointer_direction[1]=-.771f;
    hand.primary_down=1u;Update(&harvest,&hand);
    assert(haul.shellfish_inventory==1u);
    assert((haul.beach_sites&(uint64_t(1)<<2u))!=0u);
    assert(!harvest.fishing.dirty);
    Update(&harvest,&hand); // held Select cannot duplicate pickup
    assert(haul.shellfish_inventory==1u);
    hand.primary_down=0u;Update(&harvest,&hand);
    hand.primary_down=1u;Update(&harvest,&hand); // fresh Select at old site
    assert(haul.shellfish_inventory==1u);
    // A second valid aimed cache must NOT be consumed at inventory cap.
    haul.shellfish_inventory=1000000u;
    hand.primary_down=0u;Update(&harvest,&hand);
    hand.pointer_direction[0]=.732f;hand.pointer_direction[1]=-.681f;
    hand.primary_down=1u;Update(&harvest,&hand);
    assert(haul.shellfish_inventory==1000000u);
    assert((haul.beach_sites&(uint64_t(1)<<3u))==0u);
    haul.shellfish_inventory=1u; // restore saved value after cap probe
    hand.primary_down=0u;Update(&harvest,&hand);
    hand.pointer_direction[0]=1.f;hand.pointer_direction[1]=0.f;
    hand.move_x=1.f;
    for(int n=0;n<30;++n)Update(&harvest,&hand);
    hand.move_x=0.f;
    assert(harvest.walk_session->pose().x>4.f);
    hand.primary_down=1u;Update(&harvest,&hand);
    assert(harvest.harbor_shop.open());
    hand.primary_down=0u;Update(&harvest,&hand);
    hand.move_y=-1.f;Update(&harvest,&hand);
    hand.move_y=0.f;Update(&harvest,&hand);
    assert(harvest.harbor_shop.selected()==kPurchaseItems+1u);
    hand.primary_down=1u;Update(&harvest,&hand);
    assert(haul.shellfish_inventory==0u&&haul.credits==115u);
    assert(!harvest.fishing.dirty);
    Journal persisted;
    assert(LoadJournal(saved,persisted));
    assert(persisted.credits==115u&&persisted.shellfish_inventory==0u);
    assert((persisted.beach_sites&(uint64_t(1)<<2u))!=0u);
    FishingSession reopened;
    assert(reopened.Load(Store(&harvest))==FishingLoad::Restored);
    assert(reopened.fishing.journal.credits==115u);
    assert(reopened.fishing.journal.shellfish_inventory==0u);
    assert(!reopened.CollectShellfishBundle(2u)); // duplicate after reopen
    assert(!reopened.dirty);
    // Exercise the ACTUAL module Update route, not just the dynamics helper.
    // This is a synthetic game basin, not sourced geographic/navigational data.
    {
        State boat;boat.host=&host;
        boat.terrain.origin_east=500000.;
        boat.terrain.origin_north=6200000.;
        Water basin;
        basin.id="fixture-water";basin.shape="SQUARE";
        basin.x=200.f;basin.z=400.f;
        basin.width=600.f;basin.depth=300.f;
        boat.waters.push_back(basin);
        const uint32_t datum=BathyDatumId("NAVD88");
        const auto directory=ParseBathyStreamIndex(
            "SITKA-BATHY-INDEX-2\n"
            "datum NAVD88\n"
            "tiles 1\n"
            "bathymetry-r00-c00.sitkab 900000 7000500 100 100 3 3\n");
        boat.stream.reset(new BathyStreamCache(directory));
        SeabedGeneration settings;
        settings.datum_id=datum;
        settings.water_reference_m=0.;
        settings.seed=44556677u;
        settings.influence_radius_m=1000.;
        boat.generated.reset(new ProceduralSeabed(settings));
        SkiffLaunch berth;
        berth.datum_id=datum;berth.water_id="fixture-water";
        berth.east=500190.;berth.north=6200400.;
        berth.heading=1.5707963267948966;
        boat.skiff.reset(new SitkaSkiffSession(berth));
        ReverieNativeInputV1 touch{};
        touch.struct_size=sizeof(touch);touch.delta_seconds=.05f;
        touch.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
        touch.pointer_direction[2]=-1.f;
        touch.listener_valid=1u;
        touch.listener_position[0]=190.f;
        touch.listener_position[2]=400.f;
        touch.primary_down=1u;touch.secondary_down=1u;
        Update(&boat,&touch);
        assert(boat.skiff->Active());
        // Actual module focus-loss regression while a vessel is launched.
        // A held throttle + dock chord cannot advance the boat during menu.
        const auto beforeMenu=boat.skiff->Pose();
        auto missingBoat=touch;
        missingBoat.pointer_kind=REVERIE_NATIVE_POINTER_NONE;
        missingBoat.move_y=-1.f;
        for(int i=0;i<35;++i)Update(&boat,&missingBoat);
        assert(boat.skiff->Pose().east==beforeMenu.east);
        assert(boat.skiff->Pose().speed_mps==beforeMenu.speed_mps);
        touch.move_y=-1.f;Update(&boat,&touch); // held chord still blocked
        assert(boat.skiff->Active()&&boat.skiff->Pose().east==beforeMenu.east);
        touch.primary_down=touch.secondary_down=0u;
        touch.move_y=0.f;Update(&boat,&touch); // neutral rearm
        // Touchpad up sends NEGATIVE Y, exactly as walking already uses.
        touch.move_y=-1.f;
        for(int n=0;n<80;++n)Update(&boat,&touch);
        assert(boat.skiff->Pose().speed_mps>.4);
        assert(boat.skiff->Pose().east>berth.east+1.);
        assert(boat.instruments.rpm>2000.);
        const double powered=boat.skiff->Pose().speed_mps;
        touch.move_y=0.f; // ACTION_UP / lost touch returns to idle
        for(int n=0;n<20;++n)Update(&boat,&touch);
        assert(boat.instruments.rpm==0.);
        assert(boat.skiff->Pose().speed_mps<powered);
        const double coasting=boat.skiff->Pose().speed_mps;
        touch.move_y=-.08f; // center jitter must not add thrust
        for(int n=0;n<20;++n)Update(&boat,&touch);
        assert(boat.instruments.rpm==0.);
        assert(boat.skiff->Pose().speed_mps<coasting);
        touch.move_y=1.f; // backwards gesture cannot accelerate skiff
        for(int n=0;n<20;++n)Update(&boat,&touch);
        assert(boat.instruments.rpm==0.);
        assert(boat.skiff->Pose().speed_mps<=coasting);
    }
    // Verify the real guest Create() route, not a separately constructed
    // lookalike of the test-range State. A missing geographic asset must
    // create a playable non-geographic test range and retain a checked save.
    saved.clear();
    host.log=+[](int32_t,const char*,const char*){};
    host.read_asset=+[](const char*,void*,uint32_t,uint32_t* out)->int32_t {
        if(out)*out=0u;
        return REVERIE_NATIVE_SAVE_NOT_FOUND;
    };
    auto* range=static_cast<State*>(Create(&host));
    assert(range&&range->integration_range);
    assert(range->walk_session&&range->skiff&&range->stream&&range->generated);
    assert(range->walk_session->GroundAt(-6.f,0.f).valid);
    assert(range->fishing_spots.size()==1u&&range->harbor_sites.size()==1u);
    assert(range->fishing.fishing.journal.fish_inventory[1]==1u);
    // The office and net loft block walking through their walls. The public
    // desk, service awning and approaches still use the original dry ground.
    for(const auto& building:kPracticeBuildings)
        assert(!range->walk_session->GroundAt(building.x,building.z).valid);
    assert(range->walk_session->GroundAt(-5.f,0.f).valid);
    assert(range->walk_session->GroundAt(-5.7f,-2.55f).valid);
    // Walk the production practice course with the real pad and hand inputs.
    // Returning to the desk is necessary to turn a logged find into a qualification.
    ReverieNativeInputV1 scout{};
    scout.struct_size=sizeof(scout);scout.delta_seconds=.05f;
    scout.listener_valid=1u;scout.listener_right[0]=1.f;
    scout.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
    scout.pointer_origin[1]=-.34f;
    scout.pointer_direction[2]=-1.f; // live ray even during walking
    auto walk=[&](float x,float z){
        for(int tick=0;tick<200;++tick){
            const auto pose=range->walk_session->pose();
            const float dx=x-pose.x,dz=z-pose.z,d=std::hypot(dx,dz);
            if(d<.09f){scout.move_x=scout.move_y=0;return;}
            scout.move_x=dx/d;scout.move_y=dz/d;Update(range,&scout);
        }
        assert(false&&"normal walking could not reach the field station");
    };
    auto& training=range->fishing.fishing.journal;
    assert(range->beach_sites.size()==12&&range->city_sites.size()==6);
    for(const auto& site:range->beach_sites){
        walk(site.x-.20f,site.z);
        const auto pose=range->walk_session->pose();
        const float dx=site.x-pose.x,dz=site.z-pose.z,dy=.04f-pose.EyeY()+.34f;
        const float length=std::sqrt(dx*dx+dz*dz+dy*dy);
        scout.pointer_direction[0]=dx/length;scout.pointer_direction[1]=dy/length;
        scout.pointer_direction[2]=dz/length;
        scout.primary_down=1;Update(range,&scout);
        assert(training.practice_finds&(1u<<site.id));
        const auto recorded=saved;Update(range,&scout);assert(saved==recorded);
        scout.primary_down=0;Update(range,&scout);
    }
    assert(training.practice_finds==4095&&training.practice_checkpoints==63);
    assert(training.beach_sites==0&&training.city_sites==0); // real sites remain independent
    assert(training.practice_submitted==0&&RegisteredFindCount(training)==0);
    walk(-6.f,0.f);
    const auto at_office=range->walk_session->pose();
    const float dx=-5.f-at_office.x,dz=-at_office.z;
    const float d=std::hypot(dx,dz);
    scout.pointer_direction[0]=dx/d;scout.pointer_direction[1]=0;
    scout.pointer_direction[2]=dz/d;
    scout.primary_down=1;Update(range,&scout);assert(range->harbor_shop.open());
    scout.primary_down=0;Update(range,&scout);
    scout.primary_down=1;Update(range,&scout); // sell the starter coho for 100 credits
    scout.primary_down=0;Update(range,&scout);assert(training.credits==100);
    for(int press=0;press<2;++press){
        scout.move_y=-1;Update(range,&scout);scout.move_y=0;Update(range,&scout);
    }
    scout.primary_down=1;Update(range,&scout);assert(RegisteredFindCount(training)==13);
    assert(TrainingVisitCount(training)==6&&HarborShopUnlocked(training,2u));
    assert((RegisteredKinds(training)&FindPrerequisites(12))==FindPrerequisites(12));
    const unsigned line_row=1u+unsigned(kParts.size())+unsigned(Equipment::Line);
    scout.primary_down=0;Update(range,&scout);
    for(unsigned n=0;n<kShopItems&&range->harbor_shop.selected()!=line_row;++n){
        scout.move_y=-1;Update(range,&scout);scout.move_y=0;Update(range,&scout);
    }
    for(unsigned level=1;level<=2;++level){
        scout.primary_down=1;Update(range,&scout);
        assert(training.line_level==level);
        scout.primary_down=0;Update(range,&scout);
    }
    assert(training.credits==8u); // shop charged 23 then 69 for line levels 1 and 2
    scout.primary_down=0;scout.secondary_down=1;Update(range,&scout);
    assert(!range->harbor_shop.open()&&PrepareExit(range));
    Destroy(range);range=static_cast<State*>(Create(&host));assert(range);
    assert(range->fishing.fishing.journal.practice_submitted==4095);
    assert(range->fishing.fishing.journal.practice_checkpoints==63);
    ReverieNativeInputV1 player{};
    player.struct_size=sizeof(player);player.delta_seconds=.05f;
    player.listener_valid=1u;player.listener_right[0]=1.f;
    player.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
    player.pointer_origin[1]=-.34f;
    player.pointer_direction[0]=1.f; // forward toward the berth; also used by cast test
    player.move_x=1.f;
    for(int n=0;n<35;++n)Update(range,&player);
    player.move_x=0.f;
    const auto onshore=range->walk_session->pose();
    assert(range->harbor_last_text.find("BOARD HERE")!=std::string::npos);
    // Real host hand height and a downward-pointed ray must reach the cove.
    player.pointer_direction[0]=1.f;player.pointer_direction[1]=-.12f;
    player.primary_down=1u;Update(range,&player);
    assert(range->fishing.fishing.phase==FishingPhase::Waiting);
    player.primary_down=0u;player.secondary_down=1u;Update(range,&player);
    assert(range->fishing.fishing.phase==FishingPhase::Ready);
    player.primary_down=1u;Update(range,&player);
    assert(range->skiff->Active());
    // The actual hosted Sitka module must send the berth cue to its
    // existing Lato panel, not merely expose a standalone CPU helper.
    assert(range->last_boat_text.find("BERTH HERE / SELECT+VOL UP")!=
           std::string::npos);
    // Independent renderer wiring check: a controlled refusal caption
    // replaces the same Lato rod line and does not enter save state.
    assert(range->boat_notice.Observe(
        SkiffSessionEvent::BlockedLand,.05));
    player.primary_down=player.secondary_down=0u;
    Update(range,&player);
    assert(range->last_boat_text.find("BLOCKED: SHORE/WATER EDGE")!=
           std::string::npos);
    range->boat_notice.Reset();
    player.move_y=-1.f;
    // Trackpad throttle drag and even a depressed Select during that drag
    // belong to the skiff; neither is a fresh fishing cast.
    for(int n=0;n<52;++n){
        player.primary_down=(n>=8&&n<16)?1u:0u;
        Update(range,&player);
        assert(range->fishing.fishing.phase==FishingPhase::Ready);
    }
    player.primary_down=0u;
    assert(range->skiff->Pose().east>range->skiff->LaunchPoint().east+1.);
    assert(range->skiff->Pose().heading==range->skiff->LaunchPoint().heading);
    assert(range->walk_session->pose().x==onshore.x);
    player.move_y=0.f;
    for(int n=0;n<40;++n)Update(range,&player);
    player.primary_down=player.secondary_down=1u;Update(range,&player);
    assert(!range->skiff->Active());
    assert(range->walk_session->pose().x==onshore.x);
    // Releasing Volume Up before Select must not convert the docking
    // chord's already-held primary press into a fishing cast at this ray.
    player.secondary_down=0u;Update(range,&player);
    assert(range->fishing.fishing.phase==FishingPhase::Ready);
    assert(range->boat_primary_latched);
    // A deliberate NEW press after release casts exactly once, and the
    // normal cancel action restores Ready without inventing a catch.
    player.primary_down=0u;Update(range,&player);
    assert(!range->boat_primary_latched);
    player.primary_down=1u;Update(range,&player);
    assert(range->fishing.fishing.phase==FishingPhase::Waiting);
    Update(range,&player);
    assert(range->fishing.fishing.phase==FishingPhase::Waiting);
    player.primary_down=0u;player.secondary_down=1u;Update(range,&player);
    assert(range->fishing.fishing.phase==FishingPhase::Ready);
    player.secondary_down=0u;Update(range,&player);
    assert(PrepareExit(range)==1);
    Destroy(range);
    assert(!saved.empty());
    const auto stored=saved;
    auto* reopened_range=static_cast<State*>(Create(&host));
    assert(reopened_range&&reopened_range->integration_range);
    assert(saved==stored); // reopening cannot grant starter inventory again
    assert(reopened_range->fishing.fishing.journal.fish_inventory[1]==0u);
    assert(reopened_range->fishing.fishing.journal.line_level==2u);
    assert(reopened_range->fishing.Discover(5u,BeachFind::Shell));
    fail_write=true;
    assert(PrepareExit(reopened_range)==0);
    fail_write=false;
    assert(PrepareExit(reopened_range)==1);
    Destroy(reopened_range);
    // The practice basin is too narrow for an east-facing 14.4 m trawler.
    // Validate that an actual earned hull upgrade reorients ONLY this
    // synthetic mooring; it remains boardable after checked save/reopen.
    Journal vesselProgress=StarterJournal();
    vesselProgress.credits=6000u;
    vesselProgress.hull_tier=2u;
    vesselProgress.practice_finds=4095u;
    vesselProgress.practice_submitted=4095u;
    vesselProgress.practice_checkpoints=63u;
    saved=SaveJournal(vesselProgress);
    auto* commercial=static_cast<State*>(Create(&host));
    assert(commercial&&commercial->integration_range);
    assert(commercial->skiff&&commercial->skiff->HullTier()==2u);
    assert(commercial->skiff->LaunchPoint().heading==PracticeBerthHeading(2u));
    ReverieNativeInputV1 purchase{};
    purchase.struct_size=sizeof(purchase);purchase.delta_seconds=.05f;
    purchase.listener_valid=1u;purchase.listener_right[0]=1.f;
    purchase.pointer_kind=REVERIE_NATIVE_POINTER_TRACKED_CONTROLLER;
    purchase.pointer_origin[1]=-.34f;
    purchase.pointer_direction[0]=1.f;
    purchase.primary_down=1u;Update(commercial,&purchase);
    assert(commercial->harbor_shop.open());
    purchase.primary_down=0u;Update(commercial,&purchase);
    for(int i=0;i<3;++i){
        purchase.move_y=-1.f;Update(commercial,&purchase);
        purchase.move_y=0.f;Update(commercial,&purchase);
    }
    assert(commercial->harbor_shop.selected()==0u);
    purchase.primary_down=1u;Update(commercial,&purchase);
    assert(commercial->helm.hull==3u&&commercial->skiff->HullTier()==3u);
    assert(commercial->fishing.fishing.journal.credits==1800u);
    assert(commercial->skiff->LaunchPoint().heading==PracticeBerthHeading(3u));
    // The same 5-point launch test must accept the full commercial hull at
    // the reoriented berth, without weakening any real-water clearance.
    const auto& practiceBerth=commercial->skiff->LaunchPoint();
    assert(commercial->skiff->Update(.05,0.,0.,true,
        practiceBerth.east,practiceBerth.north,
        *commercial->stream,*commercial->generated,commercial->waters,
        commercial->terrain.origin_east,commercial->terrain.origin_north)
        ==SkiffSessionEvent::Launched);
    assert(commercial->skiff->Active());
    assert(!commercial->skiff->SetDockedHeading(1.5707963267948966));
    assert(PrepareExit(commercial)==1);
    Destroy(commercial);
    auto* commercialReopened=static_cast<State*>(Create(&host));
    assert(commercialReopened&&commercialReopened->helm.hull==3u);
    assert(commercialReopened->skiff->HullTier()==3u);
    assert(commercialReopened->skiff->LaunchPoint().heading==0.);
    assert(commercialReopened->skiff->Update(.05,0.,0.,true,
        commercialReopened->skiff->LaunchPoint().east,
        commercialReopened->skiff->LaunchPoint().north,
        *commercialReopened->stream,*commercialReopened->generated,
        commercialReopened->waters,
        commercialReopened->terrain.origin_east,
        commercialReopened->terrain.origin_north)==SkiffSessionEvent::Launched);
    Destroy(commercialReopened);
    host.read_asset=+[](const char*,void*,uint32_t,uint32_t* out)->int32_t {
        if(out)*out=48u;
        return REVERIE_NATIVE_SAVE_BUFFER_TOO_SMALL;
    };
    assert(Create(&host)==nullptr); // invalid PRESENT terrain stays invalid
    std::cout<<"PASS actual Sitka Create/Update integration: first-person range, save, exit, corrupt asset refusal, skiff\n";
}
