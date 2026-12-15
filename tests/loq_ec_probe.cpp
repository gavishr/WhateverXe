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
 // Only two bounded, qualified test requests; no arbitrary level or source SET.
 assert(testMode(false,false)==0 && testMode(true,false)==1);
 assert(testMode(false,true)==2 && testMode(true,true)==3);
 for(uint32_t mode=0;mode<5;++mode)for(uint32_t current=0;current<=801;++current) {
  assert(!testRequest(mode,false,current,r));
  const bool expected=(mode==1 && current==800)||(mode==2 && current<=800);
  assert(testRequest(mode,true,current,r)==expected);
  if(expected) {
   assert(r.method==1 && r.words[0]==1 && r.words[1]==(mode==1?400:800));
   for(unsigned i=2;i<6;++i)assert(r.words[i]==0);
  } else {assert(r.method==0);for(auto w:r.words)assert(w==0);}
 }
 assert(!testRequest(2,true,UINT32_MAX,r));
 assert(testVerified(400,0,1,0,0,1,400));
 assert(testVerified(800,0,1,0,0,1,800));
 assert(!testVerified(0,0,1,0,0,1,0));
 assert(!testVerified(400,1,1,0,0,1,400));
 assert(!testVerified(400,0,2,0,0,1,400));
 assert(!testVerified(400,0,1,1,0,1,400));
 assert(!testVerified(400,0,1,0,1,1,400));
 assert(!testVerified(400,0,1,0,0,2,400));
 assert(!testVerified(400,0,1,0,0,1,401));
}
