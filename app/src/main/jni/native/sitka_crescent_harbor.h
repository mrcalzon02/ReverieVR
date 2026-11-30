#ifndef REVERIE_SITKA_CRESCENT_HARBOR_H
#define REVERIE_SITKA_CRESCENT_HARBOR_H
#include "sitka_boat_mesh.h"
#include <algorithm>

namespace reverie { namespace sitka {
// In metres from (480000 E, 6322900 N), EPSG:32608. The centerline passes
// through the city gangway (31) and connected dock polygon (38). Every segment
// is within the measured horizontal footprint. Heights below are game art.
struct DeckPoint {float east,north;};
inline constexpr std::array<DeckPoint,6> kCrescentWalk={{
    {38.70f,216.f},{36.33f,193.65f},{36.23f,191.50f},{44.8f,190.85f},
    {42.75f,143.54f},{40.85f,99.66f}
}};
inline const std::array<float,kCrescentWalk.size()>& CrescentDistances(){
    static const auto stops=[](){
        std::array<float,kCrescentWalk.size()> out{};
        for(size_t i=1;i<out.size();++i){
            auto a=kCrescentWalk[i-1],b=kCrescentWalk[i];
            out[i]=out[i-1]+std::hypot(b.east-a.east,b.north-a.north);
        }
        return out;
    }();
    return stops;
}
inline DeckPoint CrescentPosition(float metres){
    const auto& stops=CrescentDistances();
    for(size_t i=1;i<stops.size();++i){
        if(metres<=stops[i]){
            const float t=std::clamp((metres-stops[i-1])/(stops[i]-stops[i-1]),0.f,1.f);
            auto a=kCrescentWalk[i-1],b=kCrescentWalk[i];
            return {a.east+(b.east-a.east)*t,a.north+(b.north-a.north)*t};
        }
    }
    return kCrescentWalk.back();
}
// The Float 2 gangway runs from the 0.85 m authored float to the local
// 3DEP bank. Apply the same plane to its deck art and camera; positions are
// in the archived municipal mesh frame. All other floats stay level.
inline float CrescentRampRise(DeckPoint local){
    constexpr float run_x=2.7025f,run_z=25.323f;
    const float t=((local.east-36.127f)*run_x+(local.north-192.7425f)*run_z)/
                  (run_x*run_x+run_z*run_z);
    return 2.05f*std::clamp(t,0.f,1.f);
}
// NOAA US5AK2NE.000, SOUNDG LNAM 0226AA147BE7DC34: 3.9 m below MLLW.
// Converted from WGS84 to the same EPSG:32608 origin as the city dock.
inline constexpr DeckPoint kCrescentSounding={63.58416f,117.25269f};
inline constexpr float kCrescentSoundingDepth=3.9f;
inline float CrescentCastMark(){
    const auto& stops=CrescentDistances();
    return stops[4]+(stops[5]-stops[4])*(143.54f-124.f)/(143.54f-99.66f);
}
inline bool CrescentCanCast(float walked){return std::abs(walked-CrescentCastMark())<=1.8f;}
inline TerrainMesh CrescentFishingLine(){
    TerrainMesh mesh;
    mesh.vertices={{0,0,-.045f,242,230,167},{0,0,.045f,242,230,167},
                   {1,0,.045f,236,236,209},{1,0,-.045f,236,236,209}};
    mesh.indices={0,1,2,0,2,3};return mesh;
}
struct DockStop {size_t node; const char* name; const char* action;};
inline constexpr std::array<DockStop,4> kCrescentStops={{
    {0,"GANGWAY / PICKUP","SELECT: TAKE NET BUNDLE"},
    {4,"FLOAT 2 / BERTH 2-4","SELECT: HAND OVER NET / TAKE TAGS"},
    {5,"FLOAT 2 / BERTH 2-10","SELECT: DELIVER TAGS / TAKE RECEIPT"},
    {0,"GANGWAY / RETURN","SELECT: FILE RECEIPT  +60 CR"}
}};
// Municipal Slip Points labels are in the same local frame as the dock mesh.
// Bow axes parallel the neighboring finger or spine. The signed offset in
// metres points to its edge on the boat's starboard (+) or port (-) side.
struct CrescentBerth {
    DeckPoint slip;
    DeckPoint bow_axis;
    float dock_offset;
    HelmProgress boat;
    BoatTint paint;
};
inline constexpr DeckPoint kCrescentEast{.99899f,-.045f};
inline constexpr DeckPoint kCrescentWest{-.99899f,.045f};
inline constexpr DeckPoint kCrescentNorth{.044f,.99903f};
inline constexpr unsigned kCrescentSkiff=HelmMask(HelmItem::RodRacks)|HelmMask(HelmItem::Outboard);
inline constexpr unsigned kCrescentCabin=kCrescentSkiff|HelmMask(HelmItem::Battery)|HelmMask(HelmItem::Roof);
inline constexpr std::array<CrescentBerth,9> kCrescentFleet={{
    {{40.013f,176.082f},kCrescentNorth, 2.735f,{1,kCrescentSkiff},{84,139,150}}, // 2-1
    {{33.993f,150.249f},kCrescentEast, 2.440f,{0,0},{219,157,66}}, // 2-3
    {{33.687f,143.545f},kCrescentEast,-2.440f,{2,kCrescentCabin},{182,81,61}}, // 2-4 delivery
    {{32.698f,120.991f},kCrescentEast, 2.440f,{1,kCrescentSkiff},{124,158,112}}, // 2-7
    {{31.762f,99.656f},kCrescentEast,-2.440f,{1,kCrescentCabin},{77,130,166}}, // 2-10 delivery
    {{50.336f,105.393f},kCrescentWest,-2.440f,{2,kCrescentCabin},{186,154,73}}, // 2-20
    {{51.957f,142.578f},kCrescentWest, 2.440f,{1,kCrescentSkiff},{109,156,145}}, // 2-25
    {{52.904f,163.911f},kCrescentWest,-2.440f,
        {3,kCrescentCabin|HelmMask(HelmItem::MastCamera)|HelmMask(HelmItem::Winch)},
        {169,109,72}}, // 2-28
    {{94.931f,147.291f},kCrescentEast, 2.440f,{2,kCrescentCabin},{125,145,165}} // 3-5
}};
inline void AppendCrescentBoat(TerrainMesh& scene,const CrescentBerth& berth){
    const auto deck=kDecks[berth.boat.hull];
    const float side=berth.dock_offset>0.f?1.f:-1.f;
    const float quay=side*(deck.half_width+.55f); // edge relative to the helm
    const float offset=berth.dock_offset-quay;     // helm relative to slip label
    const float lift=.12f-kBoatDeckY;
    BoatMeshBuilder builder;
    builder.mesh=BuildBoatMesh(berth.boat,&berth.paint);
    // Two short opposing breast/spring lines end at posts inside the source
    // float. Both fittings and lines are baked with the boat for stereo.
    for(const float station:{deck.bow*.45f,deck.stern*.55f}){
        const float tie=station+(station>0.f?.36f:-.36f);
        const float ship=deck.half_width*.70f*side;
        const float bitt_y=-.22f+.16f*berth.boat.hull;
        const float post=quay+side*.18f;
        const float line_end_y=.98f-lift;
        constexpr BoatTint rope={192,165,115};
        builder.Box(ship-.045f,kBoatDeckY,station-.055f,ship+.045f,
                    bitt_y+.035f,station+.055f,kSteelColor);
        builder.Quad({ship,bitt_y,station-.025f},{ship,bitt_y,station+.025f},
                     {post,line_end_y,tie+.025f},{post,line_end_y,tie-.025f},rope);
        builder.Box(post-.065f,.84f-lift,tie-.065f,post+.065f,
                    1.04f-lift,tie+.065f,kSteelColor);
    }
    const auto start=static_cast<uint32_t>(scene.vertices.size());
    for(auto v:builder.mesh.vertices){
        const float starboard=v.x+offset;
        const float along=v.z;
        v.x=berth.slip.east+starboard*berth.bow_axis.north+along*berth.bow_axis.east;
        v.z=berth.slip.north-starboard*berth.bow_axis.east+along*berth.bow_axis.north;
        v.y+=lift;
        scene.vertices.push_back(v);
    }
    for(auto i:builder.mesh.indices)scene.indices.push_back(start+i);
}
inline void DressCrescentDeck(TerrainMesh& mesh){
    using Color=std::array<uint8_t,3>;
    auto quad=[&](DeckPoint a,DeckPoint b,DeckPoint c,DeckPoint d,float y,Color color){
        const auto idx=uint32_t(mesh.vertices.size());
        for(auto p:{a,b,c,d})mesh.vertices.push_back({p.east,y,p.north,color[0],color[1],color[2]});
        for(auto i:{0u,1u,2u,0u,2u,3u})mesh.indices.push_back(idx+i);
    };
    // Shaded harbor surface for the walking view only. It supplies no depth,
    // cast target or navigation data.
    quad({-180,-65},{345,-65},{345,252},{-180,252},0,{39,91,109});
    for(int row=0;row<29;++row)for(int col=0;col<25;++col){
        const float x=-158.f+19.5f*col+float((row*17+col*7)%13);
        const float z=-55.f+10.5f*row+float((col*13+row*3)%5);
        quad({x,z},{x+3.0f,z+.12f},{x+4.8f,z+.37f},{x+1.5f,z+.28f},.015f,{58,109,124});
    }
    for(const auto& berth:kCrescentFleet)AppendCrescentBoat(mesh,berth);
    const auto& distance=CrescentDistances();
    const size_t markings_start=mesh.vertices.size();
    // Paint marks and cross-plank seams follow the traversable centerline.
    for(float m=.6f;m<distance.back()-.4f;m+=.8f){
        auto a=CrescentPosition(m),b=CrescentPosition(m+.06f);
        const float l=std::hypot(b.east-a.east,b.north-a.north);
        if(l<.001f)continue;
        const float e=(b.north-a.north)/l,n=-(b.east-a.east)/l;
        auto edge=[&](DeckPoint p,float w){return DeckPoint{p.east+e*w,p.north+n*w};};
        quad(edge(a,-.8f),edge(a,.8f),edge(b,.8f),edge(b,-.8f),.87f,{134,112,85});
        if(int(m*10)%32<8){
            auto end=CrescentPosition(m+.3f);
            quad(edge(a,-.12f),edge(a,.12f),edge(end,.12f),edge(end,-.12f),.89f,{247,204,81});
        }
    }
    const auto mark=CrescentPosition(CrescentCastMark());
    quad({mark.east-.9f,mark.north-.35f},{mark.east+.9f,mark.north-.35f},
         {mark.east+.9f,mark.north+.35f},{mark.east-.9f,mark.north+.35f},.90f,{126,185,248});
    for(const size_t node:{0u,4u,5u}){
        auto p=kCrescentWalk[node];
        quad({p.east-.7f,p.north-.7f},{p.east+.7f,p.north-.7f},
             {p.east+.7f,p.north+.7f},{p.east-.7f,p.north+.7f},.90f,{46,142,133});
    }
    for(size_t i=markings_start;i<mesh.vertices.size();++i){
        auto& mark=mesh.vertices[i];
        mark.y+=CrescentRampRise({mark.x,mark.z});
    }
}
}} // namespace reverie::sitka
#endif
