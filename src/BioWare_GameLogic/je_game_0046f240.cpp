// Function: je_game_0046f240
// Address:  0x0046f240 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:33:53.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f240
/*
 * Notes:
 * Role & Subsystem:
 * Typed variant accessor (CGameVariant::GetObjectId) in the BioWare Aurora game logic / scripting subsystem (BioWare_GameLogic.cpp). Extracts an object identifier (CObjectId) from a tagged variant if its type tag equals 1, otherwise returning the global invalid object sentinel (g_oidInvalid = 0xffffffff at 0x6e832c).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Const pointer to the CGameVariant instance.
 *   - Offset +0x00 (m_oidValue): Stored 32-bit CObjectId payload.
 *   - Offset +0x04 (m_nType): 16-bit variant type discriminant (1 indicates an object ID value).
 * - Hidden return-value pointer ([esp+0x4] on entry): Caller-allocated CObjectId buffer returned in EAX per the x86 MSVC __thiscall non-POD return ABI.
 * 
 * Algorithm & Side Effects:
 * Pure read-only accessor. Initializes a local CObjectId result from g_oidInvalid (0xffffffff). If m_nType == 1, assigns m_oidValue into result. Returns result by value into the caller's hidden return slot via CObjectId's copy constructor.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) reserves a 4-byte stack slot (push ecx) for the local CObjectId, loads g_oidInvalid into EDX before branching on WORD [ecx+0x4] != 1, and conditionally overwrites EDX with [ecx]. Inlining CObjectId's copy constructor (which guards against self-copy via if (this != &other)) emits lea ecx,[esp] / cmp eax,ecx / je before storing EDX into [eax].
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
    CObjectId& operator=(const CObjectId& other) {
        m_nId = other.m_nId;
        return *this;
    }
};

extern CObjectId g_oidInvalid;

class CGameVariant {
public:
    CObjectId m_oidValue;
    unsigned short m_nType;

    CObjectId GetObjectId() const;
};

CObjectId CGameVariant::GetObjectId() const {
    CObjectId result = g_oidInvalid;
    if (m_nType == 1) {
        result = m_oidValue;
    }
    return result;
}
