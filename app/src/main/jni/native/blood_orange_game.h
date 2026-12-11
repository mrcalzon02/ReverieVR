#ifndef REVERIE_BLOOD_ORANGE_GAME_H
#define REVERIE_BLOOD_ORANGE_GAME_H
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace reverie::blood_orange {
struct Vec { double x, z; };
inline Vec operator+(Vec a, Vec b) { return {a.x+b.x,a.z+b.z}; }
inline Vec operator-(Vec a, Vec b) { return {a.x-b.x,a.z-b.z}; }
inline Vec operator*(Vec a,double t) { return {a.x*t,a.z*t}; }
inline double dot(Vec a,Vec b) { return a.x*b.x+a.z*b.z; }
inline double length(Vec a) { return std::hypot(a.x,a.z); }
inline bool finite(Vec a) { return std::isfinite(a.x)&&std::isfinite(a.z); }
struct Segment { Vec a,b; };
inline double distance(Vec p,Segment s) {
    Vec v=s.b-s.a; double t=std::clamp(dot(p-s.a,v)/dot(v,v),0.0,1.0);
    return length(p-(s.a+v*t));
}
// Authored ground-floor footprint: townhouse, crooked courtyard, alley.
// Metres in local x/z coordinates. Renderers must consume these same edges.
inline constexpr std::array<Vec,14> boundary{{{0,0},{6,0},{6,2},{9,2},{10,1},{14,2},{14,5},{17,5},{18,10},{13,11},{12,8},{7,8},{6,6},{0,6}}};
inline constexpr Segment partition{{3,0},{3,3.5}}, gate{{6,2},{6,6}};
inline constexpr Vec spawn{1.5,1.5}, key_position{1.5,4.5}, ammo_position{4.7,4.5}, health_position{8,4.5}, enemy_position{10.5,4.5}, exit_position{16,8};
inline constexpr double radius=.24, speed=2.5;
inline bool inside(Vec p) {
    if(!finite(p))return false;
    bool yes=false;
    for(std::size_t i=0,j=boundary.size()-1;i<boundary.size();j=i++) {
        Vec a=boundary[i],b=boundary[j];
        if((a.z>p.z)!=(b.z>p.z) && p.x<(b.x-a.x)*(p.z-a.z)/(b.z-a.z)+a.x)yes=!yes;
    }
    return yes;
}
inline bool walkable(Vec p,bool opened,double r=radius) {
    if(!inside(p))return false;
    for(std::size_t i=0;i<boundary.size();++i)
        if(distance(p,{boundary[i],boundary[(i+1)%boundary.size()]})<=r)return false;
    return distance(p,partition)>r&&(opened||distance(p,gate)>r);
}
inline double cross(Vec a,Vec b){return a.x*b.z-a.z*b.x;}
inline bool intersects(Segment a,Segment b){
    Vec r=a.b-a.a,s=b.b-b.a,q=b.a-a.a;double d=cross(r,s);
    if(std::abs(d)<1e-10)return distance(a.a,b)<1e-8||distance(a.b,b)<1e-8||distance(b.a,a)<1e-8||distance(b.b,a)<1e-8;
    double t=cross(q,s)/d,u=cross(q,r)/d;return t>=0&&t<=1&&u>=0&&u<=1;
}
inline bool visible(Vec a,Vec b,bool opened){
    if(!inside(a)||!inside(b))return false;
    if(length(b-a)<1e-8)return true;
    Segment ray{a,b};
    for(std::size_t i=0;i<boundary.size();++i)if(intersects(ray,{boundary[i],boundary[(i+1)%boundary.size()]}))return false;
    return !intersects(ray,partition)&&(opened||!intersects(ray,gate));
}
enum class Phase { Playing, Defeated, Escaped };
enum class Weapon { BarePeel, SplatPistol };
struct Input { Vec movement{0,0},aim{0,0}; bool fire=false,use=false; double seconds=0; };
struct Game {
    Vec player=spawn;
    int health=100,ammo=12,enemy_health=30;
    bool key=false,opened=false,ammo_taken=false,health_taken=false;
    bool use_held=false;
    double cooldown=0,enemy_clock=0;
    Weapon weapon=Weapon::SplatPistol;
    Phase phase=Phase::Playing;
    void restart(){*this=Game{};}
    void equip(Weapon w){if(phase==Phase::Playing&&(w==Weapon::BarePeel||w==Weapon::SplatPistol))weapon=w;}
    void update(const Input& in){
        if(phase!=Phase::Playing||!std::isfinite(in.seconds)||in.seconds<=0)return;
        const double dt=std::min(in.seconds,.05);
        Vec move=finite(in.movement)?in.movement:Vec{0,0};
        double n=length(move);if(!std::isfinite(n))move={0,0};else if(n>1)move=move*(1/n);
        Vec step=move*(speed*dt);
        // Bounded steps cannot tunnel through the minimum-radius wall barrier.
        if(walkable(player+Vec{step.x,0},opened))player.x+=step.x;
        if(walkable(player+Vec{0,step.z},opened))player.z+=step.z;
        if(length(player-key_position)<.55)key=true;
        if(!ammo_taken&&length(player-ammo_position)<.55){ammo+=12;ammo_taken=true;}
        if(!health_taken&&health<100&&length(player-health_position)<.55){health=std::min(100,health+25);health_taken=true;}
        if(in.use&&!use_held&&key&&!opened&&distance(player,gate)<.85)opened=true;
        use_held=in.use;
        cooldown=std::max(0.0,cooldown-dt);
        const bool pistol=weapon==Weapon::SplatPistol;
        double aim_n=length(in.aim);
        if(in.fire&&cooldown<=1e-9&&finite(in.aim)&&std::isfinite(aim_n)&&aim_n>1e-6&&(!pistol||ammo>0)){
            if(pistol)--ammo;
            cooldown=pistol?.25:.45;
            Vec to=enemy_position-player,dir=in.aim*(1/aim_n);double d=length(to);
            if(enemy_health>0&&d<=(pistol?12:1.1)&&dot(to,dir)>0&&std::abs(cross(to,dir))<.38&&visible(player,enemy_position,opened))enemy_health=std::max(0,enemy_health-(pistol?10:15));
        }
        if(enemy_health>0&&length(player-enemy_position)<7&&visible(enemy_position,player,opened)){
            enemy_clock+=dt;
            if(enemy_clock>=.8){enemy_clock-=.8;health=std::max(0,health-10);}
        }else enemy_clock=0;
        if(health==0)phase=Phase::Defeated;
        else if(opened&&enemy_health==0&&length(player-exit_position)<.7)phase=Phase::Escaped;
    }
};
}
#endif
