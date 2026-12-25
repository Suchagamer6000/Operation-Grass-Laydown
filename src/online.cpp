#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef int socklen_t;
#define CLOSE closesocket
#else
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#define CLOSE ::close
#endif
#include "online.h"
#include <thread>
#include <chrono>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
static const char AB[]="0123456789ABCDEFGHJKMNPQRSTVWXYZ"; // no I, L, O or U: nobody can misread them over the phone
static uint32_t check3(const uint8_t*b){ uint32_t h=2166136261u; for(int k=0;k<9;k++)h=(h^b[k])*16777619u; return (h^(h>>13))&7; }
std::string encodeJoin(const JoinCode&c){ uint8_t b[9]={(uint8_t)(c.ip>>24),(uint8_t)(c.ip>>16),(uint8_t)(c.ip>>8),(uint8_t)c.ip,(uint8_t)(c.port>>8),(uint8_t)c.port,(uint8_t)(c.key>>16),(uint8_t)(c.key>>8),(uint8_t)c.key}; std::string s; uint32_t acc=0;int n=0,at=0; for(int k=0;k<15;k++){ while(n<5){ if(at<9){acc=acc<<8|b[at++];n+=8;} else {acc=acc<<3|check3(b);n+=3;} } n-=5; s+=AB[acc>>n&31]; acc&=(1u<<n)-1; if(k==4||k==9)s+='-'; } return s; }
JoinCode decodeJoin(const std::string&s){ JoinCode c; uint8_t b[10]={}; uint32_t acc=0;int n=0,at=0,cnt=0; for(char ch:s){ if(ch=='-'||ch==' ')continue; if(ch>='a'&&ch<='z')ch-=32; if(ch=='O')ch='0'; if(ch=='I'||ch=='L')ch='1'; const char*p=strchr(AB,ch); if(!p||!ch||++cnt>15)return c; acc=acc<<5|(uint32_t)(p-AB);n+=5; if(n>=8&&at<9){n-=8;b[at++]=(uint8_t)(acc>>n);acc&=(1u<<n)-1;} } if(cnt!=15||at!=9||n!=3||(acc&7)!=check3(b))return c; c.ip=(uint32_t)b[0]<<24|b[1]<<16|b[2]<<8|b[3];c.port=(uint16_t)(b[4]<<8|b[5]);c.key=b[6]<<16|b[7]<<8|b[8];c.ok=c.ip&&c.port; return c; }
bool looksLikeCode(const std::string&s){ int n=0; for(char c:s){if(c=='-'||c==' ')continue;if(c=='.'||c==':')return false;n++;} return n==15; }
bool privateIp(uint32_t a){ return a>>24==10||a>>24==127||a>>20==0xAC1||a>>16==0xC0A8||a>>16==0xA9FE; } bool sharedIp(uint32_t a){ return privateIp(a)||(a>>22)==(0x64400000u>>22); }
static void timeout_(long long s,int ms){
#ifdef _WIN32
  DWORD t=ms; setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,(const char*)&t,sizeof t); setsockopt(s,SOL_SOCKET,SO_SNDTIMEO,(const char*)&t,sizeof t);
#else
  timeval t{ms/1000,(ms%1000)*1000}; setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,&t,sizeof t); setsockopt(s,SOL_SOCKET,SO_SNDTIMEO,&t,sizeof t);
#endif
}
static sockaddr_in addr(uint32_t ip,int port){ sockaddr_in a{}; a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(ip);a.sin_port=htons((uint16_t)port); return a; }
static std::string dotted(uint32_t a){ char b[20]; snprintf(b,20,"%u.%u.%u.%u",a>>24,a>>16&255,a>>8&255,a&255); return b; }
static bool parseIp(const std::string&s,uint32_t&o){ in_addr a; if(inet_pton(AF_INET,s.c_str(),&a)!=1)return false; o=ntohl(a.s_addr); return true; }
static uint32_t localFor(uint32_t gw){ long long s=(long long)socket(AF_INET,SOCK_DGRAM,0); if(s<0)return 0; sockaddr_in a=addr(gw,9); uint32_t r=0; if(connect(s,(sockaddr*)&a,sizeof a)==0){ sockaddr_in m{};socklen_t l=sizeof m; if(getsockname(s,(sockaddr*)&m,&l)==0)r=ntohl(m.sin_addr.s_addr); } CLOSE(s); return r; }
struct Url{ uint32_t ip=0;int port=80;std::string path="/"; bool ok=false; };
static Url url(const std::string&s){ Url u; if(s.compare(0,7,"http://"))return u; size_t e=s.find('/',7); std::string h=s.substr(7,e==std::string::npos?std::string::npos:e-7); if(e!=std::string::npos)u.path=s.substr(e); size_t c=h.find(':'); if(c!=std::string::npos){u.port=atoi(h.c_str()+c+1);h=h.substr(0,c);} u.ok=parseIp(h,u.ip)&&privateIp(u.ip)&&u.port>0&&u.port<65536; /* only ever talk to a box on this network */ for(char ch:u.path)if((unsigned char)ch<33)u.ok=false; return u; }
static std::string http(const Url&u,const std::string&head,const std::string&body,int&code){ code=0; long long s=(long long)socket(AF_INET,SOCK_STREAM,0); if(s<0)return ""; timeout_(s,2500); sockaddr_in a=addr(u.ip,u.port); std::string r; if(connect(s,(sockaddr*)&a,sizeof a)==0){ std::string q=head+"Host: "+dotted(u.ip)+":"+std::to_string(u.port)+"\r\nConnection: close\r\nContent-Length: "+std::to_string(body.size())+"\r\n\r\n"+body; size_t at=0; while(at<q.size()){int n=(int)send(s,q.data()+at,(int)(q.size()-at),0);if(n<=0)break;at+=n;} char b[4096]; int n; while(r.size()<400000&&(n=(int)recv(s,b,sizeof b,0))>0)r.append(b,n); } CLOSE(s); if(r.size()>12&&!r.compare(0,5,"HTTP/"))code=atoi(r.c_str()+9); return r; }
static std::string between(const std::string&s,const std::string&a,const std::string&b,size_t from=0){ size_t p=s.find(a,from); if(p==std::string::npos)return ""; p+=a.size(); size_t e=s.find(b,p); return e==std::string::npos?"":s.substr(p,e-p); }
struct Upnp{ Url ctl; std::string svc; uint32_t self=0; };
static std::string soap(const Upnp&g,const char*act,const std::string&args,int&code){ std::string b="<?xml version=\"1.0\"?><s:Envelope xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\" s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\"><s:Body><u:"+std::string(act)+" xmlns:u=\""+g.svc+"\">"+args+"</u:"+act+"></s:Body></s:Envelope>"; return http(g.ctl,"POST "+g.ctl.path+" HTTP/1.1\r\nContent-Type: text/xml; charset=\"utf-8\"\r\nSOAPAction: \""+g.svc+"#"+act+"\"\r\n",b,code); }
static bool findUpnp(Router&r,Upnp&g){ long long s=(long long)socket(AF_INET,SOCK_DGRAM,0); if(s<0)return false; timeout_(s,700); uint32_t mc=0xEFFFFFFA; if(!r.testGw.empty())parseIp(r.testGw,mc); sockaddr_in a=addr(mc,r.testSsdp?r.testSsdp:1900); std::string seen; for(int k=0;k<3&&!r.stop;k++){ for(const char*st:{"urn:schemas-upnp-org:device:InternetGatewayDevice:1","urn:schemas-upnp-org:service:WANIPConnection:1","upnp:rootdevice"}){ std::string m="M-SEARCH * HTTP/1.1\r\nHOST: 239.255.255.250:1900\r\nMAN: \"ssdp:discover\"\r\nMX: 1\r\nST: "+std::string(st)+"\r\n\r\n"; sendto(s,m.data(),(int)m.size(),0,(sockaddr*)&a,sizeof a); }
    char b[2048]; int n; for(int q=0;q<24&&(n=(int)recv(s,b,sizeof b,0))>0;q++){ std::string t(b,n),low=t; for(auto&c:low)c=(char)tolower((unsigned char)c); size_t p=low.find("\nlocation:"); if(p==std::string::npos)continue; p+=10; while(p<t.size()&&t[p]==' ')p++; std::string loc=t.substr(p,t.find_first_of("\r\n",p)-p); if(seen.find(loc+"|")!=std::string::npos)continue; seen+=loc+"|"; Url u=url(loc); if(!u.ok)continue; int code; std::string x=http(u,"GET "+u.path+" HTTP/1.1\r\n","",code); if(code!=200)continue; std::string base=between(x,"<URLBase>","</URLBase>");
      for(const char*sv:{"urn:schemas-upnp-org:service:WANIPConnection:1","urn:schemas-upnp-org:service:WANIPConnection:2","urn:schemas-upnp-org:service:WANPPPConnection:1"}){ size_t at=x.find(std::string("<serviceType>")+sv); if(at==std::string::npos)continue; std::string c=between(x,"<controlURL>","</controlURL>",at); if(c.empty())continue; Url cu=u; if(!c.compare(0,7,"http://"))cu=url(c); else { if(!base.empty()){Url bu=url(base);if(bu.ok)cu=bu;} cu.path=c[0]=='/'?c:"/"+c; } if(!cu.ok)continue; for(char ch:cu.path)if((unsigned char)ch<33)cu.ok=false; if(!cu.ok)continue; g.ctl=cu;g.svc=sv;g.self=localFor(cu.ip); CLOSE(s); return true; } } } CLOSE(s); return false; }
static bool upnpMap(Upnp&g,uint16_t port,int lease){ std::string p=std::to_string(port); int code; soap(g,"AddPortMapping","<NewRemoteHost></NewRemoteHost><NewExternalPort>"+p+"</NewExternalPort><NewProtocol>UDP</NewProtocol><NewInternalPort>"+p+"</NewInternalPort><NewInternalClient>"+dotted(g.self)+"</NewInternalClient><NewEnabled>1</NewEnabled><NewPortMappingDescription>Operation Grass Laydown</NewPortMappingDescription><NewLeaseDuration>"+std::to_string(lease)+"</NewLeaseDuration>",code); return code==200; }
static bool pmp(Router&r,uint16_t port,int life,uint32_t&ext){ uint32_t gw=0; if(!r.testGw.empty())parseIp(r.testGw,gw); else { uint32_t me=localFor(0x08080808); if(!me||!privateIp(me))return false; gw=(me&0xFFFFFF00)|1; } long long s=(long long)socket(AF_INET,SOCK_DGRAM,0); if(s<0)return false; timeout_(s,400); sockaddr_in a=addr(gw,r.testPmp?r.testPmp:5351); bool ok=false; for(int t=0;t<3&&!ok&&!r.stop;t++){ uint8_t q[12]={0,1,0,0,(uint8_t)(port>>8),(uint8_t)port,(uint8_t)(port>>8),(uint8_t)port,(uint8_t)(life>>24),(uint8_t)(life>>16),(uint8_t)(life>>8),(uint8_t)life},z[2]={0,0}; sendto(s,(char*)z,2,0,(sockaddr*)&a,sizeof a); sendto(s,(char*)q,12,0,(sockaddr*)&a,sizeof a); uint8_t b[64]; int n; for(int k=0;k<4&&(n=(int)recv(s,(char*)b,64,0))>0;k++){ if(n>=12&&b[1]==128&&!b[2]&&!b[3])ext=(uint32_t)b[8]<<24|b[9]<<16|b[10]<<8|b[11]; if(n>=16&&b[1]==129&&!b[2]&&!b[3]&&(b[10]<<8|b[11])==port)ok=true; if(ok&&(ext||!life))break; } } CLOSE(s); return ok; }
static std::atomic<int> alive{0};
std::shared_ptr<Router> routerOpen(uint16_t port,bool map){ auto r=std::make_shared<Router>(); r->port=port; if(const char*t=getenv("GRASS_TEST_ROUTER")){ /* tests: ip:ssdp:pmp */ std::string s=t; size_t a=s.find(':'),b=s.find(':',a+1); if(a!=std::string::npos&&b!=std::string::npos){r->testGw=s.substr(0,a);r->testSsdp=atoi(s.c_str()+a+1);r->testPmp=atoi(s.c_str()+b+1);} } alive++; std::thread([r,map]{
#ifdef _WIN32
    WSADATA d; WSAStartup(MAKEWORD(2,2),&d);
#endif
    const char*H[2]={"stun.l.google.com","stun.cloudflare.com"}; const int HP[2]={19302,3478}; for(int k=0;k<2;k++){ if(!r->testGw.empty())break; addrinfo hi{},*o=nullptr; hi.ai_family=AF_INET; hi.ai_socktype=SOCK_DGRAM; if(getaddrinfo(H[k],nullptr,&hi,&o)==0&&o){r->stunPort[k]=HP[k];r->stunIp[k]=ntohl(((sockaddr_in*)o->ai_addr)->sin_addr.s_addr);freeaddrinfo(o);} }
    if(!map){r->state=Router::NONE;r->done=true;alive--;return;} Upnp g; bool viaU=false,viaP=false; uint32_t ext=0; int lease=3600; if(findUpnp(*r,g)&&g.self){ viaU=upnpMap(g,r->port,lease); if(!viaU){lease=0;viaU=upnpMap(g,r->port,0);} if(viaU){ int code; std::string x=soap(g,"GetExternalIPAddress","",code); parseIp(between(x,"<NewExternalIPAddress>","</NewExternalIPAddress>"),ext); } } if(!viaU&&!r->stop)viaP=pmp(*r,r->port,3600,ext); r->ip=ext; r->state=viaU||viaP?Router::OPEN:Router::NONE;
    for(int t=0;!r->stop;t++){ std::this_thread::sleep_for(std::chrono::milliseconds(100)); if(t>=15000){t=0; if(viaU&&lease)upnpMap(g,r->port,lease); if(viaP)pmp(*r,r->port,3600,ext);} }
    if(viaU){int code;soap(g,"DeletePortMapping","<NewRemoteHost></NewRemoteHost><NewExternalPort>"+std::to_string(r->port)+"</NewExternalPort><NewProtocol>UDP</NewProtocol>",code);} if(viaP){r->stop=false;uint32_t e2=0;pmp(*r,r->port,0,e2);} r->done=true; alive--; }).detach(); return r; }
void routerClose(std::shared_ptr<Router>&r){ if(r)r->stop=true; r.reset(); } void routerWaitAll(int ms){ for(int k=0;k<ms/20&&alive>0;k++)std::this_thread::sleep_for(std::chrono::milliseconds(20)); }
