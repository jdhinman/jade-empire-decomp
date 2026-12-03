// Function: je_game_004ad2d0
// Address:  0x004ad2d0 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:24.898Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad2d0
/*
 * Notes:
 * Purpose: CGameResourceOwner::sub_004ad2d0 loads and parses a Jade Empire resource of type 0xbc7 (decimal 3015) through the BioWare resource manager (g_pExoResMan) and a stack-allocated CRes handle, populating an embedded target structure on the owning game object. Struct offsets: this+0x0c stores the CResRef identifying the resource to request via SetResObject(&m_resRef, 0xbc7, &res), and this+0x1dc is the address of the target member object passed to CResourceParser::Parse(&m_parsedTarget, begin, end). Stack & ABI details: __thiscall member function (this in ECX, 0 stack arguments, 32-bit int32_t return value in EAX). The 0x2c-byte local frame places CRes (0x28 bytes of pointer and integer metadata fields) at [esp+0x0c] and the trivially constructed empty CResourceParser at [esp+0x08] (4-byte aligned). Standard MSVC /EHsc SEH (fs:0x0) guards res with state 0 after CRes::CRes() and restores state -1 immediately before CRes::~CRes(); because CRes contains no char/byte array members, /GS does not allocate a stack security cookie. Edge cases & modding: GetSize() is checked with a signed > 0 test and called a second time to compute end = data + res.GetSize(). If Demand() returns null or GetSize() <= 0, parsing is skipped and 0 is returned, while res.Release(), g_pExoResMan->ReleaseResObject(&res), and res.~CRes() always run to avoid leaking cached resource references. Modders replacing 0xbc7 assets must supply non-empty payloads compatible with the [begin, end) byte-range parser.
 */

#include "je_common.h"

struct CRes {
    void* m_vtable;
    uint32_t m_flags;
    void* m_data;
    int32_t m_size;
    void* m_resMan;
    uint32_t m_demands;
    uint32_t m_requests;
    uint32_t m_id;
    uint32_t m_field20;
    uint32_t m_field24;

    CRes();
    ~CRes();
    uint8_t* Demand();
    int32_t GetSize();
    void Release();
};

struct CExoResMan {
    void SetResObject(const CResRef* resRef, uint16_t resType, CRes* res);
    void ReleaseResObject(CRes* res);
};

extern CExoResMan* g_pExoResMan;

struct CResourceParser {
    int32_t Parse(void* target, uint8_t* begin, uint8_t* end);
};

struct CGameResourceOwner {
    uint8_t m_pad0[0x0c];
    CResRef m_resRef;
    uint8_t m_pad1[0x1dc - 0x0c - sizeof(CResRef)];
    uint32_t m_parsedTarget;

    int32_t sub_004ad2d0();
};

int32_t CGameResourceOwner::sub_004ad2d0() {
    CRes res;
    g_pExoResMan->SetResObject(&m_resRef, 0xbc7, &res);
    uint8_t* data = res.Demand();
    int32_t result;
    if (data != 0 && res.GetSize() > 0) {
        CResourceParser parser;
        result = parser.Parse(&m_parsedTarget, data, data + res.GetSize());
    } else {
        result = 0;
    }
    res.Release();
    g_pExoResMan->ReleaseResObject(&res);
    return result;
}
