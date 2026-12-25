#pragma once
#include <string>
#include <memory>
#include <atomic>
#include <mutex>
#include <cstdint>
// Lets a game on a home connection be reached from outside it. Asks the router to open the port (UPnP, then NAT-PMP)
// on a thread of its own, keeps it open, and closes it again. No server of ours is involved.
struct JoinCode{ uint32_t ip=0; uint16_t port=0; uint32_t key=0; bool ok=false; }; // ip and port in host order; key is 24 bits
std::string encodeJoin(const JoinCode&c); JoinCode decodeJoin(const std::string&s); bool looksLikeCode(const std::string&s);
bool privateIp(uint32_t ip); // 10/8, 172.16/12, 192.168/16, 127/8, 169.254/16
bool sharedIp(uint32_t ip);  // also 100.64/10: an address the provider hands to many homes at once
struct Router{ enum S{WORKING,OPEN,NONE}; std::atomic<int> state{WORKING}; std::atomic<uint32_t> ip{0}; std::atomic<uint32_t> stunIp[2]={{0},{0}}; std::atomic<int> stunPort[2]={{0},{0}}; std::atomic<bool> stop{false},done{false}; uint16_t port=0; std::string testGw; int testSsdp=0,testPmp=0; };
std::shared_ptr<Router> routerOpen(uint16_t port,bool map=true); void routerClose(std::shared_ptr<Router>&r); void routerWaitAll(int ms);
