// Function: je_game_0065f8f0
// Address:  0x0065f8f0 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:44.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f8f0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall resource loader/parser method (VA 0x0065F8F0, 138 bytes, 1 stack arg, ret 0x4, 0x28-byte local frame) that loads a named resource and unpacks header metrics onto the owning ResourceLoader instance. First, it constructs a 16-byte ResourceKey at [esp+0x8] via je_res_00656be0(szName) and passes its address with flag 0 to this->LoadResource (je_game_0065f420). It then fetches the backing ResourceHandle* at [this+0x08] and calls vtable slot +0x04 (GetData). Edge case: if GetData returns null, the function exits early returning 0 (reusing zeroed eax without emitting xor eax, eax) and leaves the loader fields untouched. When data is valid, it calls ResourceHandle::GetSize (je_res_00660630), computes end = data + size, and constructs a 24-byte ParsedHeader at [esp+0x18] via je_game_004758c0(data, end). Finally, it populates the owner struct: [this+0x24] = header.m_nEnd (+0x0C) - header.m_nStart (+0x08), [this+0x28] = header.m_fValue (+0x00) * scale + bias (using 32-bit float literals so MSVC 2003 emits fld [esp+0x18] followed by fmul/fadd DWORD PTR ds:<addr> interleaved with integer loads), [this+0x2C] = header.m_nExtra1 (+0x10), [this+0x30] = header.m_nExtra2 (+0x14), and [this+0x20] = 1, returning 1. Codegen rationale: backing ResourceKey with four uint32_t words rather than char[16] prevents MSVC /GS from inserting a stack security cookie and reordering local slots, matching the exact 0x28 frame and slot placement; neither local has a destructor, so /EHsc emits no SEH frame.
 */

#include "je_common.h"

struct ResourceKey {
    uint32_t m_nWord0;
    uint32_t m_nWord1;
    uint32_t m_nWord2;
    uint32_t m_nWord3;
    ResourceKey(const char *szName);
};

struct ResourceHandle {
    virtual void vfn_00();
    virtual uint8_t *GetData();
    uint32_t GetSize();
};

struct ParsedHeader {
    float m_fValue;
    uint32_t m_nField04;
    uint32_t m_nStart;
    uint32_t m_nEnd;
    uint32_t m_nExtra1;
    uint32_t m_nExtra2;

    ParsedHeader(uint8_t *pStart, uint8_t *pEnd);
};

struct ResourceLoader {
    uint32_t m_nField00;
    uint32_t m_nField04;
    ResourceHandle *m_pRes;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    int32_t m_bLoaded;
    uint32_t m_nSpan;
    float m_fScaled;
    uint32_t m_nExtra1;
    uint32_t m_nExtra2;

    void LoadResource(ResourceKey *pKey, int32_t nFlags);
    int32_t sub_0065f8f0(const char *szName);
};

int32_t ResourceLoader::sub_0065f8f0(const char *szName) {
    ResourceKey key(szName);
    LoadResource(&key, 0);
    uint8_t *pData = m_pRes->GetData();
    if (!pData) {
        return 0;
    }
    ParsedHeader header(pData, pData + m_pRes->GetSize());
    m_fScaled = header.m_fValue * 2.5f + 1.5f;
    m_nSpan = header.m_nEnd - header.m_nStart;
    m_nExtra1 = header.m_nExtra1;
    m_nExtra2 = header.m_nExtra2;
    m_bLoaded = 1;
    return 1;
}
