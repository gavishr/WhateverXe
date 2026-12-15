#pragma once
#include <stdint.h>

// Verified LOQ AWMI protocol; SET is limited to opt-in fixed-level tests.
namespace LOQECProbe {
constexpr uint8_t GuidRecord[20] = {
    0x13,0x96,0x3e,0x60,0x25,0xef,0x38,0x43,
    0xa3,0xd0,0xc4,0x61,0x77,0x51,0x6d,0xb7,
    'A','A',1,2
};
inline bool matchesWDG(const uint8_t *p, unsigned n) {
    if (!p || !n || n % 20 || n > 4096) return false;
    for (unsigned i=0;i<n;i+=20) {
        unsigned j=0;
        while (j<20 && p[i+j]==GuidRecord[j]) ++j;
        if (j==20) return true;
    }
    return false;
}
enum class Query : uint32_t { Source, Maximum, Current };
struct Request { uint32_t method; uint32_t words[6]; };
inline bool request(Query q, Request &r) {
    r={};
    switch(q) {
        case Query::Source: r.method=2; return true;
        case Query::Maximum: r.method=1; r.words[0]=2; return true;
        case Query::Current: r.method=1; return true;
    }
    return false;
}
inline bool qualified(uint32_t source,uint32_t maximum,uint32_t current) {
    return source==2 && maximum==800 && current<=maximum;
}
// Mode 1 dims from the known full level. Mode 2 restores full brightness.
// Conflicting flags, unqualified hardware and all other test levels are rejected.
inline uint32_t testMode(bool dim,bool restore) {
    return (dim?1U:0U)|(restore?2U:0U);
}
inline bool testRequest(uint32_t mode,bool admitted,uint32_t current,Request &r) {
    r={};
    if (!admitted || current>800 || (mode==1 && current!=800) || (mode!=1 && mode!=2)) return false;
    r.method=1;
    r.words[0]=1;
    r.words[1]=mode==1?400U:800U;
    return true;
}
inline bool testVerified(uint32_t target,uint32_t writeStatus,uint32_t writeType,uint32_t writeValue,
                         uint32_t readStatus,uint32_t readType,uint32_t readValue) {
    return (target==400 || target==800) && writeStatus==0 && writeType==1 && writeValue==0 &&
        readStatus==0 && readType==1 && readValue==target;
}
}
