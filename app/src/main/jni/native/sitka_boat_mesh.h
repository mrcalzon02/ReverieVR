#ifndef REVERIE_SITKA_BOAT_MESH_H
#define REVERIE_SITKA_BOAT_MESH_H
// Game-private, asset-free low-poly boat geometry. CPU builds only on hull/
// equipment changes, never during eye drawing. Coordinates are column-local,
// with the wheel always at (0,0,0), and +Z toward the bow.
#include "sitka_helm.h"
#include "sitka_terrain_mesh.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>

namespace reverie { namespace sitka {
struct BoatTint { uint8_t r,g,b; bool fixed_tone=false; };
inline constexpr float kBoatDeckY=-.59f;
inline constexpr BoatTint kRailColor={212,207,180};
inline constexpr BoatTint kSteelColor={95,109,119};
// Keep the small brass instrument bezels legible at helm distance.
inline constexpr BoatTint kBrassColor={205,170,87,true};
inline constexpr BoatTint kDarkScreen={19,43,49};

class BoatMeshBuilder {
public:
    TerrainMesh mesh;
    void Tri(const std::array<float,3>& a,const std::array<float,3>& b,
             const std::array<float,3>& c,BoatTint tint){
        // Bake directional facet tones because TerrainGl only modulates
        // vertex colors by the scene ambient. Both eyes share these colors.
        if(!tint.fixed_tone){
            const float abx=b[0]-a[0],aby=b[1]-a[1],abz=b[2]-a[2];
            const float acx=c[0]-a[0],acy=c[1]-a[1],acz=c[2]-a[2];
            const float nx=aby*acz-abz*acy,ny=abz*acx-abx*acz,nz=abx*acy-aby*acx;
            const float length=std::sqrt(nx*nx+ny*ny+nz*nz);
            const float shade=length>0.f?.73f+.27f*std::abs(.38f*nx+.86f*ny+.31f*nz)/length:1.f;
            tint={uint8_t(tint.r*shade),uint8_t(tint.g*shade),uint8_t(tint.b*shade)};
        }
        const uint32_t n=static_cast<uint32_t>(mesh.vertices.size());
        mesh.vertices.push_back({a[0],a[1],a[2],tint.r,tint.g,tint.b});
        mesh.vertices.push_back({b[0],b[1],b[2],tint.r,tint.g,tint.b});
        mesh.vertices.push_back({c[0],c[1],c[2],tint.r,tint.g,tint.b});
        mesh.indices.insert(mesh.indices.end(),{n,n+1u,n+2u});
    }
    void Quad(const std::array<float,3>& a,const std::array<float,3>& b,
              const std::array<float,3>& c,const std::array<float,3>& d,
              BoatTint tint){
        Tri(a,b,c,tint);Tri(a,c,d,tint);
    }
    void Box(float x0,float y0,float z0,float x1,float y1,float z1,BoatTint tint){
        if(!(x0<x1&&y0<y1&&z0<z1))
            throw std::invalid_argument("Sitka boat box has degenerate volume");
        const std::array<float,3>
            a={x0,y0,z0},b={x1,y0,z0},c={x1,y0,z1},d={x0,y0,z1},
            e={x0,y1,z0},f={x1,y1,z0},g={x1,y1,z1},h={x0,y1,z1};
        Quad(a,b,c,d,tint);Quad(e,h,g,f,tint);
        Quad(a,e,f,b,tint);Quad(d,c,g,h,tint);
        Quad(a,d,h,e,tint);Quad(b,f,g,c,tint);
    }
    void RingXY(float center_x,float center_y,float z,float radius,
                float width,unsigned segments,BoatTint tint){
        if(segments<8u||segments>32u||radius<=width||width<=0.f)
            throw std::invalid_argument("Sitka boat ring dimensions");
        constexpr float tau=6.2831853071795864769f;
        for(unsigned i=0;i<segments;++i){
            const float a=tau*float(i)/segments,b=tau*float(i+1u)/segments;
            const float ca=std::cos(a),sa=std::sin(a);
            const float cb=std::cos(b),sb=std::sin(b);
            const float inner=radius-width;
            Quad({center_x+radius*ca,center_y+radius*sa,z},
                 {center_x+radius*cb,center_y+radius*sb,z},
                 {center_x+inner*cb,center_y+inner*sb,z},
                 {center_x+inner*ca,center_y+inner*sa,z},tint);
        }
    }
    using Point=std::array<float,3>;

    // Chamfered case, cowl or crowned roof. Eight faces give the silhouette
    // a shoulder without spending polygons on smooth corner radii.
    void Housing(float x,float z,float y0,float y1,float half_width,
                 float half_length,float top_scale,float crown,BoatTint tint){
        constexpr std::array<std::array<float,2>,8> corners={{
            {{-.72f,-1.f}},{{.72f,-1.f}},{{1.f,-.72f}},{{1.f,.72f}},
            {{.72f,1.f}},{{-.72f,1.f}},{{-1.f,.72f}},{{-1.f,-.72f}}
        }};
        auto corner=[&](size_t i,float y,float scale){
            return Point{x+corners[i][0]*half_width*scale,y,
                         z+corners[i][1]*half_length*scale};
        };
        for(size_t i=0;i<corners.size();++i){
            size_t next=(i+1u)%corners.size();
            Point a=corner(i,y0,1.f),b=corner(next,y0,1.f);
            Point c=corner(next,y1,top_scale),d=corner(i,y1,top_scale);
            Quad(a,b,c,d,tint);
            Tri({x,y1+crown,z},d,c,tint);
            Tri({x,y0,z},b,a,tint);
        }
    }

    // Four-sided tubular stock for the raked screen frame and spars.
    void Spar(Point a,Point b,float radius,BoatTint tint){
        const float dx=b[0]-a[0],dy=b[1]-a[1],dz=b[2]-a[2];
        const float run=std::hypot(dx,dz),length=std::hypot(run,dy);
        const Point across=run>.00001f?Point{-dz/run,0.f,dx/run}:Point{1.f,0.f,0.f};
        const Point up={(dy*across[2]-dz*across[1])/length,
                        (dz*across[0]-dx*across[2])/length,
                        (dx*across[1]-dy*across[0])/length};
        std::array<Point,4> ends{},starts{};
        for(size_t i=0;i<4;++i){
            for(size_t k=0;k<3;++k){
                float offset=radius*((i<2?1.f:-1.f)*across[k]+
                                     ((i==1||i==2)?1.f:-1.f)*up[k]);
                starts[i][k]=a[k]+offset;
                ends[i][k]=b[k]+offset;
            }
        }
        for(size_t i=0;i<4;++i){
            size_t next=(i+1u)%4;
            Quad(starts[i],starts[next],ends[next],ends[i],tint);
        }
        Quad(starts[0],starts[3],starts[2],starts[1],tint);
        Quad(ends[0],ends[1],ends[2],ends[3],tint);
    }

    void Drum(float x0,float x1,float y,float z,float radius,BoatTint tint){
        constexpr unsigned sides=8u;
        constexpr float step=6.28318530718f/sides;
        for(unsigned i=0;i<sides;++i){
            const float a=step*i,b=step*(i+1u);
            const Point left={x0,y+radius*std::cos(a),z+radius*std::sin(a)};
            const Point next_left={x0,y+radius*std::cos(b),z+radius*std::sin(b)};
            const Point right={x1,left[1],left[2]},next_right={x1,next_left[1],next_left[2]};
            Quad(left,next_left,next_right,right,tint);
            Tri({x0,y,z},next_left,left,tint);
            Tri({x1,y,z},right,next_right,tint);
        }
    }

    void Hull(const DeckBounds& deck,const BoatTint* hull_paint){
        const auto tier=deck.profile;
        constexpr std::array<BoatTint,4> plating={{
            {108,139,120},{162,184,187},{62,124,143},{64,99,113}
        }};
        const BoatTint topsides=hull_paint?*hull_paint:plating[tier];
        constexpr std::array<BoatTint,4> bottom={{
            {68,92,84},{94,122,131},{77,86,89},{141,78,60}
        }};
        constexpr std::array<BoatTint,4> deck_color={{
            {168,138,99},{147,151,140},{133,146,138},{143,131,107}
        }};
        // Positive freeboard and rising sheer. The flat inner floor meets
        // each sloping bulwark; the keel and transom close underneath.
        const float rail_height[]={.28f,.35f,.46f,.66f};
        const float draft[]={.27f,.38f,.58f,1.02f};
        auto section=[&](size_t i,int side){
            const float w=deck.HullWidth(i),z=deck.StationZ(i),t=kHullStations[i];
            const float rise=.065f*(1.f-t)*(1.f-t)+t*t*t*(tier==3u?.42f:.20f);
            const float rim=kBoatDeckY+rail_height[tier]+rise;
            const float keel=kBoatDeckY-draft[tier]+rise*.67f;
            const float inner=w-std::min(w*.18f,deck.inset*.42f);
            return std::array<Point,7>{{
                {side*inner,kBoatDeckY,z}, {side*inner,rim,z},
                {side*w,rim,z}, {side*w*.99f,rim-.06f,z},
                {side*w*.82f,kBoatDeckY-.07f+rise*.44f,z},
                {side*w*(tier==0u?.32f:.44f),keel+.10f,z}, {0,keel,z}
            }};
        };
        for(size_t i=1;i<kHullStations.size();++i){
            const auto port=section(i-1,-1),starboard=section(i-1,1);
            const auto next_port=section(i,-1),next_starboard=section(i,1);
            Quad(port[0],next_port[0],next_starboard[0],starboard[0],deck_color[tier]);
            for(int side:{-1,1}){
                const auto& a=side<0?port:starboard;
                const auto& b=side<0?next_port:next_starboard;
                const std::array<BoatTint,6> bands={
                    topsides,kRailColor,kSteelColor,topsides,bottom[tier],bottom[tier]
                };
                for(size_t j=0;j<bands.size();++j)
                    Quad(a[j],b[j],b[j+1],a[j+1],bands[j]);
            }
        }
        for(size_t i:{size_t(0),kHullStations.size()-1}){
            const auto port=section(i,-1),starboard=section(i,1);
            // One two-sided cap closes each end, including the raised rim.
            for(size_t j=2;j<5;++j)
                Quad(port[j],starboard[j],starboard[j+1],port[j+1],
                     j==2?kSteelColor:j==3?topsides:bottom[tier]);
            Tri(port[5],starboard[5],port[6],bottom[tier]);
        }
        if(tier==0u){
            // A transverse wood thwart sits low behind the helm.
            Housing(0.f,deck.stern*.64f,kBoatDeckY,kBoatDeckY+.14f,
                    deck.half_width*.76f,.11f,.94f,0.f,{137,96,61});
        }else{
            // Flush service/hold hatch on the working stern.
            Housing(0.f,deck.stern*.70f,kBoatDeckY,kBoatDeckY+.055f,
                    deck.half_width*.44f,-deck.stern*.085f,.97f,.012f,kSteelColor);
        }
    }

    void Shelter(const DeckBounds& deck){
        const float side=deck.half_width*.64f;
        const float front=deck.bow*.52f;
        constexpr float back=-.8f,roof=1.60f;
        for(int dir:{-1,1}){
            const float x=dir*side;
            Spar({x,kBoatDeckY,back},{x,roof,back},.025f,kSteelColor);
            Spar({x,kBoatDeckY,front+.16f},{x*.93f,roof,front-.15f},.034f,kRailColor);
            if(deck.profile>=2u){
                // Low side coamings and an open window at eye height.
                Quad({x,kBoatDeckY,back},{x,kBoatDeckY,front+.16f},
                     {x*.99f,.19f,front+.06f},{x,.19f,back},
                     {188,193,174});
                Spar({x,.19f,back},{x,.19f,front+.06f},.027f,kRailColor);
                Spar({x,.19f,(back+front)*.5f},
                     {x,roof,(back+front)*.5f},.025f,kSteelColor);
            }
        }
        if(deck.profile>=2u){
            // Raked forward bulkhead and split windshield frame. The glass
            // opening stays clear with the opaque vertex-color material.
            const BoatTint cabin={199,199,173};
            Quad({-side,kBoatDeckY,front+.16f},{side,kBoatDeckY,front+.16f},
                 {side*.99f,.19f,front+.06f},{-side*.99f,.19f,front+.06f},cabin);
            Spar({-side,.19f,front+.06f},{side,.19f,front+.06f},.035f,kRailColor);
            Spar({0,.19f,front+.06f},{0,roof,front-.15f},.021f,kRailColor);
            // Aft cabin wings leave an open companionway between wheel and stern.
            for(int dir:{-1,1}){
                const float outer=dir*side,door=dir*side*.46f;
                Quad({door,kBoatDeckY,back},{outer,kBoatDeckY,back},
                     {outer,.22f,back},{door,.22f,back},cabin);
                Spar({door,kBoatDeckY,back},{door,roof,back},.026f,kSteelColor);
                Quad({door,1.30f,back},{outer,1.30f,back},
                     {outer,roof,back},{door,roof,back},cabin);
            }
        }
        Housing(0.f,(back+front)*.5f,roof,roof+.085f,
                side+.15f,(front-back)*.5f+.20f,.98f,.095f,{216,208,172});
    }
    void Helm(){
        Housing(0.f,-.01f,kBoatDeckY,-.49f,.12f,.115f,.73f,0.f,kSteelColor);
        Box(-.045f,-.51f,-.05f,.045f,.28f,.05f,kSteelColor);
        Box(-.095f,-.03f,.02f,.095f,.03f,.18f,kBrassColor);
        RingXY(0.f,0.f,.175f,.235f,.028f,16u,kSteelColor);
        Box(-.19f,-.018f,.166f,.19f,.018f,.185f,kSteelColor);
        Box(-.018f,-.19f,.166f,.018f,.19f,.185f,kSteelColor);
        // Compass housing, deliberately without a misleading fixed
        // north-pointing needle; a heading-correct card needs a separate
        // pivot/rotation before being accepted as navigational feedback.
        Box(-.115f,.28f,-.02f,.115f,.335f,.18f,kBrassColor);
        Box(-.087f,.335f,.012f,.087f,.34f,.15f,kDarkScreen);
    }
    void Installed(HelmItem item,const HelmPart& part,const DeckBounds& deck){
        const float x=part.x,y=part.y,z=part.z;
        switch(item){
        case HelmItem::Battery: {
            const float width=std::min(.72f,deck.half_width*.63f);
            Housing(0.f,.27f,kBoatDeckY,-.21f,width,.14f,.90f,.012f,kSteelColor);
            break;
        }
        case HelmItem::Sonar: case HelmItem::Gps: case HelmItem::Radar:
            Box(x-.19f,y-.13f,z-.035f,x+.19f,y+.14f,z+.05f,kSteelColor);
            Box(x-.155f,y-.10f,z-.04f,x+.155f,y+.10f,z-.036f,
                kDarkScreen); // unlit until actual display text exists
            break;
        case HelmItem::Lights: case HelmItem::Foghorn: case HelmItem::Wipers:
            Box(x-.08f,y-.05f,z-.04f,x+.08f,y+.05f,z+.04f,kBrassColor);
            break;
        case HelmItem::Roof:
            Shelter(deck);break;
        case HelmItem::Overhead:
            Box(-.40f,1.43f,.50f,.40f,1.52f,.59f,kSteelColor);break;
        case HelmItem::MastCamera:
            Box(-.025f,1.60f,-.31f,.025f,2.27f,-.26f,kSteelColor);
            Box(-.12f,2.22f,-.42f,.12f,2.38f,-.21f,kDarkScreen);break;
        case HelmItem::RodRacks:
            for(int i=0;i<4;++i){
                const float zz=-.75f-.19f*i;
                Box(deck.half_width*.74f,-.43f,zz-.025f,
                     deck.half_width*.74f+.065f,.08f,zz+.025f,kSteelColor);
            }
            break;
        case HelmItem::Livewell:
            Box(-.34f,-.56f,-1.37f,.34f,-.26f,-1.03f,kSteelColor);break;
        case HelmItem::Outriggers:
            for(int dir:{-1,1}){
                const float x=dir*deck.half_width;
                Spar({x*.73f,kBoatDeckY,-1.35f},{x*1.42f,.76f,-2.15f},.029f,kRailColor);
                Spar({x*.80f,kBoatDeckY,-1.95f},{x*1.12f,.17f,-1.84f},.020f,kSteelColor);
            }
            break;
        case HelmItem::Winch: {
            constexpr float center_z=-3.26f,axle_y=-.17f;
            for(int side:{-1,1}){
                const float x=side*.46f;
                Housing(x,center_z,kBoatDeckY,axle_y+.025f,.09f,.23f,.70f,0.f,kSteelColor);
            }
            // Rope drum and wider flanges share an axle across the deck.
            Drum(-.40f,.40f,axle_y,center_z,.15f,{155,126,76});
            Drum(-.43f,-.38f,axle_y,center_z,.23f,kSteelColor);
            Drum(.38f,.43f,axle_y,center_z,.23f,kSteelColor);
            // Stern goalpost and line block for hauling over the working
            // deck. Only the bought trawler hauler carries this rig.
            const float feet=deck.half_width*.74f;
            const float top=feet*.83f,rig_z=deck.stern*.67f;
            for(int dir:{-1,1}){
                Spar({dir*feet,kBoatDeckY,rig_z-.55f},{dir*top,1.92f,rig_z},.062f,kSteelColor);
                Spar({dir*feet,kBoatDeckY,rig_z+.83f},{dir*top,1.92f,rig_z},.048f,kSteelColor);
            }
            Spar({-top,1.92f,rig_z},{top,1.92f,rig_z},.075f,kRailColor);
            Spar({0,1.92f,rig_z},{0,1.66f,rig_z},.024f,kSteelColor);
            Drum(-.06f,.06f,1.54f,rig_z,.14f,kBrassColor);
            break;
        }
        case HelmItem::Outboard:
            Spar({0,-.85f,deck.stern-.22f},{0,-.35f,deck.stern-.13f},.064f,kSteelColor);
            Spar({0,-.39f,deck.stern-.21f},{0,-.39f,deck.stern+.04f},.062f,kSteelColor);
            Housing(0,deck.stern-.22f,-.43f,-.14f,.18f,.22f,.83f,.024f,
                    {76,89,97});break;
        case HelmItem::Diesels:
            Box(-.65f,-.55f,-2.95f,.65f,-.27f,-2.12f,kSteelColor);break;
        }
    }
};
inline TerrainMesh BuildBoatMesh(const HelmProgress& progress,const BoatTint* hull_paint=nullptr){
    if(progress.hull>3u||progress.owned>65535u)
        throw std::invalid_argument("invalid Sitka purchased boat fittings");
    BoatMeshBuilder builder;
    const DeckBounds deck=kDecks[progress.hull];
    builder.Hull(deck,hull_paint);
    builder.Helm();
    for(unsigned i=0;i<kParts.size();++i)
        if(progress.Has(static_cast<HelmItem>(i)))
            builder.Installed(static_cast<HelmItem>(i),kParts[i],deck);
    if(builder.mesh.vertices.size()>4096u||
       builder.mesh.indices.size()>4096u)
        throw std::invalid_argument("Sitka boat mesh exceeds mobile budget");
    return std::move(builder.mesh);
}
// Construct from current world-space pose on the update/render boundary, NOT
// headset pose. This keeps geometry aligned with bathymetry local origin.
// Multiplication is column-major, compatible with ReverieNativeMat4Multiply.
inline std::array<float,16> BoatPlacementMatrix(double east,double north,double heading,
       double origin_east,double origin_north,double water_surface_y){
    if(!std::isfinite(east)||!std::isfinite(north)||
       !std::isfinite(heading)||!std::isfinite(origin_east)||
       !std::isfinite(origin_north)||!std::isfinite(water_surface_y)||
       std::abs(east-origin_east)>20000.||
       std::abs(north-origin_north)>20000.||
       std::abs(water_surface_y)>100.)
        throw std::invalid_argument("invalid Sitka boat world pose");
    const float c=static_cast<float>(std::cos(heading));
    const float s=static_cast<float>(std::sin(heading));
    return {{c,0.f,-s,0.f,
             0.f,1.f,0.f,0.f,
             s,0.f,c,0.f,
             static_cast<float>(east-origin_east),
             static_cast<float>(water_surface_y+.12-kBoatDeckY),
             static_cast<float>(north-origin_north),1.f}};
}
inline std::array<float,16> BoatModelMatrix(const BoatPose& pose,
       double origin_east,double origin_north,double water_surface_y){
    if(!pose.launched)throw std::invalid_argument("invalid Sitka boat world pose");
    return BoatPlacementMatrix(pose.east,pose.north,pose.heading,
                               origin_east,origin_north,water_surface_y);
}
}} // namespace reverie::sitka
#endif
