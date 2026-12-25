// THE SAIGON CAMPAIGN. 29 and 30 April 1975: a road, a street, a lawn. Every mission is harder to hold than the last, because it was.
#include "sim.h"
static const char* SURN[32]={"Sgt. Tran","Cpl. Le","Pvt. Pham","Pvt. Vo","Cpl. Bui","Pvt. Dang","Pvt. Huynh","Pvt. Ngo","Cpl. Duong","Pvt. Ly","Pvt. Mai","Pvt. Cao","Sgt. Phan","Pvt. Dinh","Pvt. Trinh","Pvt. Luong","Cpl. Hoang","Pvt. Ta","Pvt. Lam","Pvt. Quach","Pvt. Chau","Sgt. Doan","Pvt. Kieu","Pvt. Thai","Lt. Vuong","Cpl. To","Pvt. Nghiem","Pvt. Ha","Pvt. Truong","Pvt. Dao","Pvt. Bach","Cpl. Son"};
const char* Sim::campName(int k){return SURN[k&31];}
int Sim::campWaveSize(int c,int w){ static const int A[]={22,36,52,70,90,90},B[]={24,32,40,46,54,62},C[]={30,42,56,70,84,90}; int k=std::min(w,6)-1; return c==1?A[k]:c==2?B[k]:C[k]; }
const char* Sim::campBulletin(int c,int w){ static const char* T[3][8]={{
 "29 APRIL 1975, HIGHWAY 1 - Behind you is Saigon. In front of you is everyone else.",
 "Tan Son Nhut has been burning since before dawn.",
 "American radio: the temperature in Saigon is one hundred and five degrees and rising. Then White Christmas.",
 "Tran: the 18th held Xuan Loc for twelve days. I was there for ten.",
 "DEPOT: this is the last truck. There is nothing behind it.",
 "DEPOT: there is nothing left to send. Good luck to you.",
 "Le asks when the next truck comes. Nobody answers him.",
 "Count your rounds. Tran is counting his."},{
 "CIA STATION, SAIGON, 29 APRIL - Take what you want from the crates, sergeant. We are not taking it with us.",
 "Let the people through. Nobody checks papers any more.",
 "STATION: the helicopter holds fourteen. There are three hundred on the stairs.",
 "STATION: we are burning everything. Ignore the smoke from the roof.",
 "Armour on the boulevard. The rocket launchers are in the crates by the gate.",
 "STATION: Air America says two more lifts. Maybe three.",
 "STATION: last lift is on the roof. Hold them off it.",
 ""},{
 "30 APRIL 1975, INDEPENDENCE PALACE - There is nowhere behind this. Put your back against it.",
 "The radio is asking everyone to stay where they are.",
 "No more trucks. No more anything. Share what you have.",
 "Thirty-two men and a flag. Sergeant Phan says he has seen worse odds. He has not.",
 "Tran: when it is quiet, listen. You can hear them parking.",
 "Tanks on Thong Nhat Boulevard. All of it, end to end.",
 "Vo is out. Le is out. Everybody is out.",
 "Stand up. Let them see who was here."}}; return T[(c-1)%3][std::min(w,7)]; }
const char* Sim::campLine(int ty,int sp,int va){ static const char* L[LN_COUNT][4]={
 {"Contact %s! Wait until you see buttons!","%s! They're coming, %s!","Movement %s. A lot of movement.","There! %s! There!"},
 {"Shifting %s!","They need us %s. Move!","Covering %s.","Going %s!"},
 {"Loading!","Last but one! Loading!","Changing magazine!","Cover me!"},
 {"One down.","He's finished.","Got him.","That one was somebody's son too."},
 {"I'm hit!","Medic! Anyone!","My leg - keep firing!","I can't get up!"},
 {"Up, brother. Not here.","On your feet.","You're not dying on this road.","Lean on me."},
 {"They're pulling back!","Quiet. Drink something.","Check your magazines.","Is everyone here? Is everyone here?"},
 {"Here they come again!","Stand to!","On the line! Everybody on the line!","Again! They're coming again!"},
 {"Grenade!","Get down!","Grenade! Move!","Throw it back!"},
 {"All of them are coming %s!","%s! Everything %s!","It's %s they want!","Hold them %s!"},
 {"Quiet %s.","Nothing %s.","%s is clear.","All quiet %s."},
 {"I'm nearly out!","Who has a magazine?","Two left.","Make them count."}}; return L[ty%LN_COUNT][(sp+va*2)&3]; }
bool Sim::allEmpty(const Soldier&a)const{ if(a.ammo+a.reserve>0)return false; for(int k=0;k<W_COUNT;k++)if(k!=a.weapon&&(a.own>>k&1)&&a.stAmmo[k]+a.stRes[k]>0)return false; return true; }
void Sim::campStart(){ mode=1; int n=w->cam==1?16:w->cam==2?24:32; interT=w->cam==1?12.f:10.f; civLeft=w->cam==2?90:0; for(int k=0;k<n;k++){ Soldier&a=s[FIRST_SQUAD+k]; a.used=a.alive=true;a.team=0;a.hp=130;a.sector=k%4==1?1:k%4==3?3:0;a.post=-1; a.pos=w->nearestWalk(w->rally+V3((k%8)*1.5f-5.2f,0,2+(k/8)*1.5f));a.pos.y=w->height(a.pos.x,a.pos.z);a.yaw=0; snprintf(a.name,16,"%s",SURN[k]); a.think=.03f*k;
   static const u8 MIX[3][8]={{W_M16,W_M16,W_M60,W_M16,W_M2C,W_M16,W_M16,W_M1D},{W_M16,W_M60,W_M16,W_M16,W_M2C,W_M16,W_M14,W_M16},{W_M16,W_M14,W_M60,W_M1D,W_M2C,W_M16,W_M14,W_M60}}; a.prim=a.weapon=MIX[w->cam-1][(k+k/8)&7]; a.ammo=WEAPONS[a.prim].mag; a.reserve=WEAPONS[a.prim].mag*(a.prim==W_M60?2:w->cam==3?3:4); if(w->tanks&&k%4==2)a.at=k&4?W_BAZ:W_LAW; } }
void Sim::campSpawn(){ int k=-1; for(int j=FIRST_ENEMY;j<MAXS;j++)if(!s[j].used){k=j;break;} if(k<0)return; std::vector<const Post*> c; float tot=0; for(float x:weights)tot+=x; float r=rng.f()*tot; int sec=0; for(;sec<3;sec++){r-=weights[sec];if(r<0)break;} for(auto&p:w->espawn)if(p.sector==sec)c.push_back(&p); if(c.empty())for(auto&p:w->espawn)c.push_back(&p); V3 p; bool ok=false; for(int t=0;t<24&&!ok;t++){ auto*q=c[rng.i((int)c.size())]; float R=q->dir.y; p=q->p+V3(rng.r(-R,R),0,rng.r(-R,R)); sec=q->sector; ok=w->walkP(p); for(int h=0;h<MAXP&&ok;h++)if(s[h].up()&&len(flat(s[h].pos-p))<30)ok=false; } if(!ok)return; p.y=w->height(p.x,p.z);
  Soldier a; a.gen=(u8)(s[k].gen+1); a.used=a.alive=true;a.team=1;a.pos=p;a.yaw=yawOf(-p);a.sector=sec; float q=rng.f(); a.kind=q<.08f+.01f*wave?K_GUNNER:q<.15f+.01f*wave?K_GRENADIER:q<(w->cam==2?.99f:.45f)?K_ASSAULT:K_RIFLE; a.hp=a.kind==K_GUNNER?130.f:100.f; a.ammo=a.kind==K_GUNNER?75:30; a.stDur=rng.r(1.5f,4);a.think=rng.f()*.2f;a.nadeCd=rng.r(8,26); a.aware=1; a.seenT=99; a.lastPos=p; a.repath=rng.f()*.5f; s[k]=a; toSpawn--; }
void Sim::campWaves(float dt){ const int c=w->cam; if(c==2)civTick(dt); if(over||cue)return; Soldier&me_=s[me]; if(c==2&&me_.used){ me_.reserve=WEAPONS[me_.weapon].reserve; for(int k=0;k<W_COUNT;k++)me_.stRes[k]=WEAPONS[k].reserve; rockets=6; }
  if(c==1&&me_.up()&&wave>=1&&me_.reloadT<=0&&allEmpty(me_)){ cue=1; emit(EV_CUE,me,1,0,me_.pos); return; } // nothing left in anything you are carrying
  int act=0,tkn=tanksAlive(); Soldier*far_=nullptr; for(int k=FIRST_ENEMY;k<MAXS;k++)if(s[k].up()){act++;far_=&s[k];}
  if(inter){ interT-=dt; if(interT<=0){ inter=false;wave++;killed=0; if(civShots>0&&wave>1)civShots--; /* an attack held is a strike forgiven */ toSpawn=waveTotal=(int)(campWaveSize(c,wave)*(diff==0?.75f:diff==3?1.15f:1.f)); toSpawn=waveTotal=std::min(90,toSpawn); static const int D[3]={0,1,3}; int o=mainSector; do mainSector=D[rng.i(3)];while(mainSector==o&&wave>1); if(c==3&&wave%2)mainSector=0; for(int k=0;k<4;k++)weights[k]=k==2?0.f:k==mainSector?1.f:.25f+.05f*wave; bool was=dry; if((c==1&&wave>=5)||(c==3&&wave>=2))dry=true; emit(EV_WAVE,0,dry&&!was?1:0,wave); for(int k=FIRST_SQUAD;k<FIRST_ENEMY;k++)if(s[k].up()&&rng.f()<.2f){say(k,LN_WAVE);break;} spawnT=0;
      static const int TN[2][6]={{0,1,1,2,2,3},{1,1,2,3,3,4}}; if(c>=2){ int n=TN[c-2][std::min(wave,6)-1]; int ts=toSpawn; for(int k=0;k<n;k++)spawnTank(); toSpawn=ts; } } return; }
  spawnT-=dt; int cap=c==1?90:c==2?36+wave*3:80; if(toSpawn>0&&spawnT<=0&&act<cap){ int g=std::min(toSpawn,3+rng.i(3+wave/2)); for(int k=0;k<g;k++)campSpawn(); spawnT=rng.r(1.4f,3.4f)/(1+wave*.12f); }
  tailT=toSpawn<=0&&act+tkn<=5?tailT+dt:0; // the end of an attack must never hang on one man behind a wall: they lose patience and come, and at last they slip away
  if(tailT>22)for(int k=FIRST_ENEMY;k<MAXS;k++){auto&e=s[k];if(!e.up())continue; if(tailT>85){e.used=false;killed++;continue;} if(e.repath<0||e.state!=A_MOVE){ V3 q=me_.pos;float bd=1e9f;for(int j=0;j<FIRST_ENEMY;j++)if(s[j].up()){float d=len(s[j].pos-e.pos);if(d<bd){bd=d;q=s[j].pos;}} if(bd>16){e.state=A_MOVE;e.stT=0;e.stDur=5;go(e,q);e.repath=4;} }}
  if(tailT>140)for(int k=0;k<MAXT;k++)if(tk[k].used&&tk[k].alive){tk[k].hp=1;hitTank(k,3,tk[k].pos+V3(0,1,0),-1);}
  if(act<=5&&toSpawn<=0&&far_)for(int k=FIRST_ENEMY;k<MAXS;k++){auto&e=s[k];if(e.up()&&e.seenT>9){ V3 q=me_.pos; float bd=1e9f; for(int j=0;j<FIRST_ENEMY;j++)if(s[j].up()){float d=len(s[j].pos-e.pos);if(d<bd){bd=d;q=s[j].pos;}} e.lastKnown=q;e.seenT=4;e.repath=-1; }} // stragglers come to you
  if(act==0&&tkn==0&&toSpawn<=0){ if(c==2&&wave>=6){ cue=1; emit(EV_CUE,me,1,0,me_.pos); return; } if(c==1&&wave>=9){ cue=1; emit(EV_CUE,me,1,0,me_.pos); return; } endWave(c==3?9.f:12.f); } }
// ---------------------------------------------------------------- the people in the street
int Sim::traceCiv(V3 o,V3 d,float tm,float&bt)const{ int b=-1;bt=tm; for(int k=0;k<MAXC;k++){ auto&c=civ[k]; if(!c.used||!c.alive)continue; V3 q=c.pos-o; float al=(q.x*d.x+q.z*d.z)/std::max(1e-4f,d.x*d.x+d.z*d.z); if(al<0||al>bt)continue; V3 p=o+d*al; float dx=p.x-c.pos.x,dz=p.z-c.pos.z; if(dx*dx+dz*dz<.075f&&p.y>c.pos.y&&p.y<c.pos.y+1.68f*c.size){bt=al;b=k;} } return b; }
void Sim::civHurt(int k,float d,int from){ Civ&c=civ[k]; if(!c.alive||over||cue)return; c.hp-=d; if(from==me&&d>1&&time-civShotT>2.5f){ civShotT=time; civShots++; emit(EV_CIV,2,me,k,c.pos); if(civShots>=3){over=true;overT=0;failWhy=2;emit(EV_OVER,255,255,wave);} } if(c.hp>0)return; c.alive=false;c.deathT=0;lost++; emit(EV_CIV,1,from<0?255:from,k,c.pos); if(lost>=CIV_LIMIT){over=true;overT=0;failWhy=1;emit(EV_OVER,255,255,wave);} }
void Sim::civTick(float dt){ int n=0; for(auto&c:civ){ if(!c.used)continue; if(!c.alive){c.deathT+=dt;if(c.deathT>14)c.used=false;continue;} n++; c.rep-=dt; if(c.pi>=c.path.size()||c.rep<0){ w->path(c.pos,w->cgoal,c.path);c.pi=0;c.rep=6+rng.f()*4; if(c.path.empty())c.path.push_back(w->cgoal); } V3 d=flat(c.path[c.pi]-c.pos); float L=len(d); if(L<.7f){c.pi++;continue;} V3 v=d*(c.speed/L); for(auto&o:civ)if(&o!=&c&&o.used&&o.alive){V3 q=flat(c.pos-o.pos);float l=len(q);if(l<.8f&&l>.01f)v+=q*((.8f-l)/l*4);} for(int j=0;j<FIRST_ENEMY;j++)if(s[j].up()){V3 q=flat(c.pos-s[j].pos);float l=len(q);if(l<.75f&&l>.01f)v+=q*((.75f-l)/l*5);} c.vel=approach(c.vel,v,7,dt); V3 np=c.pos+c.vel*dt; if(w->walkP({np.x,0,c.pos.z}))c.pos.x=np.x; if(w->walkP({c.pos.x,0,np.z}))c.pos.z=np.z; c.pos.y=w->height(c.pos.x,c.pos.z); float sp=len(flat(c.vel)); c.phase+=sp*dt*3.0f/c.size; if(sp>.3f)c.yaw=wrapPi(c.yaw+clampf(wrapPi(yawOf(c.vel)-c.yaw),-7*dt,7*dt)); if(len(flat(w->cgoal-c.pos))<2.4f){c.used=false;saved++;emit(EV_CIV,0,255,(int)(&c-civ),c.pos);} }
  civT-=dt; if(civT<=0&&civLeft>0&&n<20&&!cue){ int g=2+rng.i(4); V3 o=w->cspawn[rng.i((int)w->cspawn.size())]; for(int j=0;j<g&&civLeft>0;j++)for(auto&c:civ)if(!c.used){ c=Civ(); c.used=c.alive=true; c.look=(u8)rng.i(256); c.pos=w->nearestWalk(o+V3(rng.r(-2,2),0,rng.r(-2,2))); c.pos.y=w->height(c.pos.x,c.pos.z); c.yaw=yawOf(w->cgoal-c.pos); c.size=(c.look&7)==0?.72f:rng.r(.90f,1.f); c.speed=rng.r(2.3f,4.1f)*(c.size<.8f?.9f:1); c.phase=rng.r(0,6); civLeft--; break; } civT=rng.r(3.f,6.5f); } }
