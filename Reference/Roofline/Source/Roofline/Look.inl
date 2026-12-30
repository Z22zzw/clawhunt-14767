 // Perspective is driven by distance to the player, with fixed lane coordinates.
 float depth(float d)const{return clip((1.f/(1.f+d/94.f)-.19f)/.81f,0,1);}
 float axle(float t)const{
    float d=94.f*(1.f/(.19f+.81f*t)-1.f);
    return 480+185.f*bend(meters+d)*(1-t)*(1-t)-pos*(34+333*t);
 }
 static float widthAt(float t){return 34+333*t;}
 void coupe(Board& c,bool live)const{
    const float drift=clip(vx*550,-22,22);
    float u=480+drift*.62f,h=430-(air?49*std::sin(air*.10134f):0);
    auto box=[&](int dx,int dy,int w,int z,RGB col){c.rect(u+dx,h+dy,w,z,col);};
    auto ribbon=[&](int a,int b,int d,int e,int w,RGB col){c.line(u+a,h+b,u+d,h+e,w,col);};
    c.rect(u-89,451,178,13,0x171528);
    for(int f:{-1,1}){
       if(live&&(skid||burst||speed>59)){
          int end=f*(burst?127:99);
          c.line(u+f*57,h+22,u+end-drift,478,burst?10:6,burst?Mint:0xF6A380);
          c.line(u+f*65,h+28,u+end-drift+f*12,478,2,White);
       }
       box(f*66-14,-9,28,43,0x121226);
       box(f*66-12,16,24,6,0x3C3548);
    }
    // Splayed haunches, ceramic louvres and full-width bridge spoiler.
    for(int k=0;k<22;k++){
       int hw=41+k*6/5;
       c.rect(u-hw+drift*(22-k)/26,h-66+k*2,hw*2,3,0x15162A);
       c.rect(u-hw+4+drift*(22-k)/26,h-63+k*2,hw*2-8,3,k<4?0xFFB261:k<15?0x433750:0xEA493A);
    }
    for(int k=0;k<5;k++)c.line(u-39-k*2+drift*(5-k)*.12f,h-51+k*5,u+39+k*2+drift*(5-k)*.12f,h-51+k*5,3,k==0?0xCB7790:0x1E1C36);
    for(int f:{-1,1}){
       ribbon(f*43,-54,f*63,-19,7,0xFF5C38);
       ribbon(f*65,-26,f*82,-14,12,0xCB2B39);
       ribbon(f*48,-13,f*62,-35,6,Ink);
    }
    cut(c,u-86,h-20,172,45,Ink,10);cut(c,u-81,h-19,162,35,0xC92E3D,8);
    box(-78,-18,156,9,0xFF633D);box(-77,-9,154,21,0x241933);
    box(-90,-37,180,7,0x13142A);box(-91,-38,182,3,0xFF7251);
    for(int f:{-1,1}){
       box(f*88-3,-43,6,17,Ink);
       box(f*51-22,-6,44,10,0xEB3D48);box(f*51-20,-4,40,4,0xFFEB99);
       for(int j=0;j<3;j++)box(f*(57-j*9)-3,-6,3,11,0x9F2040);
       box(f*53-12,14,24,9,Ink);box(f*53-9,17,18,4,burst?Mint:0x82819D);
       if(live&&burst){ribbon(f*53,23,f*54,38+tick%9,9,Mint);ribbon(f*53,22,f*54,32+tick%5,4,White);}
    }
    for(int j=-3;j<=3;j++)box(j*9-2,16,4,10,0x54516B);
    box(-17,-5,34,17,Gold);c.text(u-10,h-6,15,Ink,"67");
 }
 void draw(Board& c,const Pad& p)const{
    bool live=p.start&&!p.pause&&!over;
    c.rect(0,0,960,540,0x221D39);
    sky(c,0,188,0xCD567D,0xFFD387);sky(c,188,395,0xFFC681,0x623754);
    c.dot(733,148,67,0xFFD075);c.dot(733,148,59,0xFFF2B5);
    for(int k=0;k<2;k++)for(int i=-1;i<24;i++){
       int h=40+((i+7)*(k?79:37))%117,v=223+k*49-h;
       float u=45*i-std::fmod(meters*.11f*(k+1),45.f);
       RGB color=k?0x713D5D:0xBD5B69;
       c.rect(u,v,43,408-v,color);c.rect(u+3,v-7,22,8,color);c.rect(u+38,v,5,408-v,k?0x874966:0xD37170);
       if(i%3==0){c.rect(u+10,v-32,2,29,color);c.dot(u+11,v-34,2,White);}
       for(int j=0;j<8;j++){c.rect(u+3,v+7+j*12,26,5,(j+i)%3==0?0xFFB36F:0x96506A);}
    }
    for(int f:{-1,1}){
       int anchor=480+f*386;
       c.line(anchor,105,anchor,270,10,0x4F314E);
       c.line(anchor-f*17,124,anchor+f*71,112,5,0x4F314E);
       for(int j=0;j<7;j++)c.line(anchor,122+j*12,anchor-f*(40+j*11),242,2,0x4F314E);
    }
    // Overlapping strips suppress subpixel cracks. Marker phases use world metres.
    for(int j=0;j<=154;j++){
       float t=j/154.f,m=axle(t),w=widthAt(t),v=168+t*297;
       float world=meters+94*(1.f/(.19f+.81f*t)-1.f);
       int stripe=int(world/10);
       float rim=3+14*t;
       c.rect(m-w-rim*2,v,w*2+rim*4,27+52*t,0x302244);
       c.rect(m-w-rim,v,2*w+2*rim,4,0x1A142D);
       c.rect(m-w,v,2*w,4,fade(0x765065,0x302D45,j,155));
       c.rect(m-w*.74f,v,1.48f*w,4,stripe%2?0x494056:0x4D4156);
       for(int f:{-1,1}){
          c.rect(m+f*w-rim*.5f,v,rim,4,stripe%2?0xFF5741:0xFFE7B0);
          c.rect(m+f*w*.91f,v,2+t*3,4,0xF2A782);
          c.rect(m+f*w*.54f,v,3+w*.05f,4,0x3A364F);
          if(stripe%2)c.rect(m+f*w*.31f,v,2+t*5,4,0xFFC89B);
       }
       if(j>4&&int(world*1.2f)%29==0)c.rect(m-w*.9f,v,w*1.8f,1,0x876270);
    }
    // Side rails, wind vanes and trackside acceleration cues.
    for(int k=16;k>=1;k--){
       float d=k*24-std::fmod(meters,24.f),t=depth(d),m=axle(t),w=widthAt(t),v=168+t*297;
       for(int f:{-1,1}){
          float at=m+f*(w*1.06f),h=9+t*36;
          c.rect(at-3-t*3,v-h,6+t*6,h,Ink);c.rect(at-2-t*2,v-h,4+t*4,h*.45f,Gold);
          if(k%3==1){
             float b=at+f*(8+17*t);
             c.line(at,v-h,at,v-2*h,4,Ink);c.line(at,v-2*h,b,v-1.85f*h,7,0xF15C4A);
          }
       }
    }
    for(int i=gate+1;i>=gate;i--){
       if(i>=16)continue;
       float d=(i+1)*225.f-meters;
       if(d>395||d<0)continue;
       if(d>=65){
          float z=depth(d-65),r=widthAt(z),u=axle(z)+r*lane(i),v=168+z*297;
          for(int j=0;j<3;j++)for(int f:{-1,1}){
             float l=v+(4+z*8)*j;c.line(u,l,u+f*r*.255f,l+z*13+3,4+z*3,Gold);
          }
       }
       float t=depth(d),w=widthAt(t),u=axle(t)+w*lane(i),v=168+t*297,h=45+124*t;
       for(int f:{-1,1}){
          float a=u+f*w*.34f;
          c.rect(a-4,v-h,8,h,Ink);c.rect(a-2,v-h,4,h,Mint);
          c.rect(a-7,v-12,14,12,Ink);c.rect(a-6,v-12,12,4,Gold);
       }
       c.rect(u-w*.34f-5,v-h,2*w*.34f+10,8,Ink);c.rect(u-w*.34f-3,v-h+2,2*w*.34f+6,3,Mint);
       if(d<215){cut(c,u-24,v-h-19,48,22,Ink);c.text(u-11,v-h-18,15,Mint,two(i+1));}
    }
    if(live&&speed>42){
       for(int j=0;j<15;j++){
          float t=std::fmod((tick*(burst?.028f:.016f)+.137f*j),1.f);
          int f=j%2?1:-1;
          float u=480+f*(213+302*t),v=184+(j%6)*31+66*t;
          c.line(u,v,u+f*(speed-24),v+21*t,burst?3:2,burst?Mint:0xFFC789);
       }
    }
    coupe(c,live);
    c.rect(0,0,960,66,Ink);slash(c,27,19,3,Red);c.text(59,11,22,White,"ROOFLINE");
    c.text(26,39,12,Gold,"WARM WIND    /    TIME TRIAL");
    c.text(260,10,12,0xAEB7CC,"LAP");c.text(258,26,23,White,gate>=8?"02 / 02":"01 / 02");
    c.text(419,10,12,0xAEB7CC,"GATES   /   MIN 13");c.text(418,26,23,Mint,two(gatesOK)+" / 16");
    c.text(630,10,12,0xAEB7CC,"TIME LEFT");c.text(629,26,24,timeLeft()<10?Red:White,tenths(tick+penalty<4800?4800-tick-penalty:0)+" s");
    c.text(821,10,12,0xAEB7CC,"PENALTY");c.text(820,26,23,Gold,"+"+tenths(penalty));
    c.rect(0,62,960*clip(meters/3600,0,1),4,Gold);
    if(live){
       cut(c,20,364,178,104,Ink);c.text(33,372,35,White,number(int(speed*3.6f)));c.text(126,390,13,Gold,"KM/H");
       meter(c,35,416,146,boost,100,Mint,10);
       c.text(34,434,15,Mint,burst?"BOOST   "+number(burst):air?"AIRBORNE":skid?"DRIFT":"ENERGY   "+number(boost));
       cut(c,737,375,203,93,Ink);
       c.text(751,386,16,White,"GATE "+two(gate+1)+"    "+number(int(target()-meters))+" m");
       c.rect(753,422,169,4,0x817998);c.rect(837+lane(gate)*84-28,418,57,11,Mint);c.dot(837+pos*84,423,6,Red);
       c.text(751,440,13,Gold,gust()?(gust()>0?"CROSSWIND   >>>":"<<<   CROSSWIND"):target()-meters>65?"RAMP   "+number(int(target()-meters-65))+" m":"HOLD THE LINE");
       if(flash||burst||air){cut(c,393,83,174,30,Ink);c.text(408,88,16,flash?Red:Mint,flash?"TIME PENALTY":air?"RAMP    +16":"BOOST ACTIVE");}
    }else{
       cut(c,26,94,339,107,Ink,8);c.rect(41,94,59,4,Red);
       c.text(45,107,13,Gold,over?"RUN REPORT    /    02 LAPS":"WARM WIND    /    ROOFTOP SERIES");
       c.text(44,127,25,White,!p.start?"ROOFLINE  67":p.pause?"PAUSED":won?"SKYLINE CLEAR":"TRY AGAIN");
       c.text(45,165,14,Mint,over?"ENTER   Retry    /    Gates  "+number(gatesOK)+"    Ramps  "+number(ramps):p.pause?"P    Resume      R    Restart":"ENTER    2 laps   /   80 s   /   13 gates");
    }
    c.rect(0,480,960,60,Ink);
    key(c,24,"W S","GAS / BRAKE",Gold,497);key(c,230,"A D","STEER",Gold,497);key(c,380,"SPACE","DRIFT",Gold,497);
    key(c,568,"J","BOOST",Mint,497);key(c,704,"P","PAUSE",Gold,497);key(c,840,"R","RESET",Gold,497);
 }
