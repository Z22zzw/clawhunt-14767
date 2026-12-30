#include "Game.h"
#include <iostream>
using namespace Studio;
int main(){
 int failures=0,tests=0;
 auto check=[&](bool yes,const char* message){++tests;if(!yes)++failures;std::cout<<(yes?"PASS ":"FAIL ")<<message<<"\n";};
 Game a;Pad p;Keys b{};b.enter=true;p.next(a,b);b={};b.up=true;
 for(int i=0;i<75;i++)p.next(a,b);
 check(a.speed>17&&a.meters>10,"acceleration");
 b={};b.down=true;p.next(a,b);check(a.speed<18,"braking");
 b.p=true;float old=a.meters;p.next(a,b);check(p.pause&&a.meters==old,"frozen");
 a=Game();a.pos=1.04f;a.speed=52;a.step({},{});check(a.crashes==1&&a.penalty==65&&a.speed<30,"rail cost");
 a.pos=1.05f;a.step({},{});check(a.crashes==1,"collision cooldown");
 a=Game();a.meters=224.99f;a.speed=52;a.pos=.55f;a.step({},{});check(a.penalty==122&&a.gate==1&&a.gatesOK==0,"miss gate");
 a=Game();a.meters=159.99f;a.pos=a.lane(0);a.speed=58;a.step({},{});check(a.ramps==1&&a.air>0&&a.boost==76,"launch");
 a=Game();a.speed=40;b={};b.right=true;b.space=true;a.step(b,{});check(a.skid&&a.vx>0,"drift");
 b={};b.j=true;a.step(b,{});check(a.burst>0&&a.boost==25,"boost paid once");
 a=Game();a.tick=4799;a.step({},{});check(a.over&&!a.won,"timeout");
 a=Game();a.gate=15;a.gatesOK=11;a.meters=3599.9f;a.speed=62;a.step({},{});check(a.over&&!a.won,"12 not enough");
 a=Game();p=Pad();p.start=true;while(!a.over)p.next(a,a.demo());
 check(a.won&&a.gate==16&&a.gatesOK>=13,"two lap replay");
 std::cout<<"gates="<<a.gatesOK<<" ramps="<<a.ramps<<" wall="<<a.crashes<<" frames="<<a.tick<<"\n";
 b={};b.r=true;p.next(a,b);check(!a.over&&a.meters==0,"restart");
 std::cout<<tests<<" checks / "<<failures<<" failed\n";return failures;
}