#include "blood_orange_game.h"
#include <iostream>
#include <cstdlib>
using namespace reverie::blood_orange;
static int checks=0;
void check(bool v,const char* label){++checks;if(!v){std::cerr<<"FAIL "<<label<<"\n";std::exit(1);}}
void frames(Game& g,Vec move,Vec aim={0,0},bool fire=false,bool use=false,int count=1){for(int i=0;i<count;++i)g.update({move,aim,fire,use,.02});}
void go(Game& g,Vec target,double tolerance=.07){for(int i=0;i<600&&length(target-g.player)>tolerance;++i){Vec v=target-g.player;frames(g,v*(1/length(v)));}check(length(target-g.player)<=tolerance,"reachable waypoint");}
void open_route(Game& g){go(g,{1.5,4.5});check(g.key,"key pickup");go(g,{4.7,4.5});check(g.ammo_taken&&g.ammo==24,"ammo pickup");go(g,{5.5,4.5});frames(g,{0,0},{0,0},false,true);check(g.opened,"gate unlock");frames(g,{0,0});}
int main(){
 Game g;check(walkable(g.player,false),"valid spawn");check(!walkable({-1,1},false),"outside blocked");check(!walkable({6,4.5},false),"gate collision");check(walkable({6,4.5},true),"open gate collision");check(!visible({1.5,1.5},{4.5,1.5},false),"partition occlusion");check(!visible({5.5,4.5},enemy_position,false),"gate occlusion");check(visible({5.5,4.5},enemy_position,true),"open line of sight");
 frames(g,{1,0},{0,0},false,false,100);check(g.player.x<2.77,"wall stops player");g.restart();frames(g,{0,0},{0,0},false,true);check(!g.opened,"locked gate");g.restart();
 frames(g,{0,0},{1,0},true);check(g.ammo==11&&g.enemy_health==30,"blocked shot consumes ammo");g.restart();
 open_route(g);frames(g,{0,0},{1,0},true,false,30);check(g.enemy_health==0&&g.ammo==21,"three pistol hits");go(g,{8,4.5});go(g,{12.8,4.5});go(g,{13.3,6.5});go(g,exit_position,.699);check(g.phase==Phase::Escaped,"legal victory");Vec won=g.player;frames(g,{1,0},{1,0},true,false,100);check(length(g.player-won)==0&&g.ammo==21,"terminal freeze");
 g.restart();open_route(g);frames(g,{0,0},{0,0},false,false,450);check(g.phase==Phase::Defeated&&g.health==0,"enemy defeat");g.restart();check(g.phase==Phase::Playing&&g.health==100&&g.ammo==12&&!g.key&&!g.opened,"restart restores level");
 open_route(g);go(g,{8,4.5});frames(g,{0,0},{0,0},false,false,50);check(g.health<100,"enemy damage");frames(g,{0,0});check(g.health_taken,"health pickup");
 g.restart();open_route(g);go(g,{9.55,4.5});g.equip(Weapon::BarePeel);frames(g,{0,0},{1,0},true,false,24);check(g.enemy_health==0&&g.ammo==24,"melee no ammo");
 g.restart();g.update({{NAN,0},{NAN,0},true,false,1});check(length(g.player-spawn)==0&&g.ammo==12,"nonfinite input");g.update({{1,0},{1,0},false,false,99});check(length(g.player-spawn)<=.125001,"time cap");
 std::cout<<"PASS Blood Orange P01 checks="<<checks<<"\n";
}
