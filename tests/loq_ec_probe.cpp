#include "kern_loq_ec_probe.hpp"
#include <cassert>
#include <cstring>
int main() {
 using namespace LOQECProbe;
 uint8_t table[40]{};
 memcpy(table+20,GuidRecord,20);
 assert(matchesWDG(table,40));
 assert(!matchesWDG(table,39));
 assert(!matchesWDG(nullptr,40));
 table[39]=0;assert(!matchesWDG(table,40));
 Request r{};
 assert(request(Query::Source,r) && r.method==2 && r.words[0]==0);
 assert(request(Query::Maximum,r) && r.method==1 && r.words[0]==2);
 assert(request(Query::Current,r) && r.method==1 && r.words[0]==0);
 for(auto w:r.words)assert(w==0);
 assert(!request(static_cast<Query>(99),r));
 assert(qualified(2,800,400));assert(qualified(2,800,0));
 assert(!qualified(1,800,400));assert(!qualified(2,800,801));assert(!qualified(2,801,400));
}
