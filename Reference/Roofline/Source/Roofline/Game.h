#pragma once
#include "Stage.h"
#include "Visual.h"
namespace Studio {
struct Game{
 static constexpr int ProofFrame=228;
 int tick=0,gate=0,boost=60,penalty=0,crashes=0,gatesOK=0,flash=0,ramps=0,air=0,burst=0,cool=0;
 float meters=0,speed=0,pos=0,vx=0;
 bool over=false,won=false,skid=false;
 static float bend(float d){return .72f*std::sin(d*.012f)+.33f*std::sin(d*.029f);}
 static float lane(int i){constexpr float gates[]={-.48f,.2f,.51f,-.12f,-.53f,.44f,.06f,0};return gates[i%8];}
 float gust()const{return ((int(meters)/175)%3==1?.00105f:0)*((int(meters)/350)%2?-1:1);}
 float target()const{return (gate+1)*225.f;}
 float timeLeft()const{return (4800-tick-penalty)/60.f;}
 void step(Keys b,Keys old){
    if(over)return;
    ++tick;if(flash)--flash;
    if(cool)--cool;
    if(air)--air;
    if(b.j&&!old.j&&boost>=35&&!burst){burst=65;boost-=35;}
    float diff=b.right-b.left;
    skid=b.space&&speed>30&&diff&&!air;
    speed=clip(speed+(b.up?.24f:-.15f)-(b.down?.62f:0)-(skid?.09f:0)+(burst?.46f:0),0,burst?92:68);
    if(burst)--burst;
    if(skid&&tick%3==0)boost=int(clip(boost+1,0,100));
    vx=vx*(air?.92f:skid?.93f:.85f)+diff*(air?.0012f:skid?.0040f:.00315f)+gust()-bend(meters)*.0018f*(speed/68);
    pos+=vx*(.20f+.8f*speed/68);
    if(std::abs(pos)>1){
        pos=clip(pos,-.97f,.97f);vx*=-.48f;
        if(!cool){speed*=.46f;penalty+=65;++crashes;flash=20;cool=33;}
    }
    float prev=meters;
    meters+=speed/60;
    int index=int((prev+65)/225);
    float jump=(index+1)*225-65;
    if(prev<jump&&meters>=jump&&std::abs(pos-lane(index))<.29f&&speed>=42){
        air=31;boost=int(clip(boost+16,0,100));++ramps;
    }
    if(meters>=target()){
        if(std::abs(lane(gate)-pos)<=.34f){++gatesOK;boost=int(clip(boost+10,0,100));}
        else{penalty+=122;flash=24;}
        ++gate;
    }
    over=gate>=16||timeLeft()<=0;
    won=gate>=16&&gatesOK>=13&&timeLeft()>0;
 }
 Keys demo()const{
    Keys b;b.up=true;float error=lane(gate)-pos-(air?9.f:5.f)*vx;
    b.right=error>.027f;b.left=error<-.027f;b.j=!burst&&boost>=35&&speed>57;
    return b;
 }
 #include "Look.inl"
};
}
