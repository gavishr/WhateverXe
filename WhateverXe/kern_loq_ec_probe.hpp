#pragma once
#include <stdint.h>

// Read-only protocol for the verified LOQ AWMI firmware. No SET operation.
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
}
