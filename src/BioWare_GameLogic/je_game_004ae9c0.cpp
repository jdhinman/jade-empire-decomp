// Function: je_game_004ae9c0
// Address:  0x004ae9c0 (1076 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:37.697Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae9c0
/*
 * Notes:
 * Purpose: Loads a GFF resource of type 0x7F5 (2037) via CResGFF (0xA0 bytes) to preload and register string resource entries in two passes: first from a global top-level list, and second from an area-specific list keyed by the lowercased area name stored on the receiver object.
 * 
 * Struct Layouts & Offsets:
 * - CGameArea (ECX / this): offset +0x20 holds a 12-byte CGameString (m_sAreaName: char* buffer, buffer length, string length).
 * - CResGFF (heap-allocated, 0xA0 bytes): vtable at +0x00 with virtual destructor at slot 0 (scalar deleting destructor invoked via delete), and int32_t m_bLoaded status flag at +0x94.
 * - CAppManager (global pointer): offset +0xB4 points to a subsystem table queried with ID 0x41; when non-null, its entry is refreshed and a __cdecl cache flush helper is invoked with (0, 1) between the two GFF list passes.
 * - CResStruct (4 bytes, m_nID initialized to -1) and CResList (8 bytes, 8-byte aligned int64_t initialized to -1).
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope):
 * - The 8-byte aligned CResList forces 8-byte stack alignment (and esp, 0xfffffff8) with an 0x80-byte local frame and standard /EHsc fs:0x0 unwind states 0..10 tracking the 3 local CGameString instances (including an unused leading CGameString at esp+0x48), the new CResGFF construction guard (state 1), and the expression temporaries inside both loops.
 * - Passing string literals implicitly to const CGameResRef& and const CGameString& avoids caching the constructor return value in EDI, keeping callee-saved register usage to EBX/ESI/EDI (no extra EBP spill) and matching all 292 instructions and stack slots.
 * - Using an early-return guard when the second GetList call fails merges cleanup onto the final delete pGff epilogue, matching the exact register cycle (ECX/EDX/EAX) in the second loop and the final virtual destructor scheduling.
 * 
 * Edge Cases: Early-returns with delete pGff on failed GFF load (m_bLoaded == 0), missing top-level struct, missing list, or any failed GetListElement call; skips registry insertion whenever ReadFieldCExoString sets bSuccess to 0.
 */

#include "je_common.h"

class CGameString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    CGameString();
    CGameString(const char* szSource);
    CGameString(int32_t nValue);
    CGameString(const CGameString& sOther);
    ~CGameString();

    CGameString& operator=(const CGameString& sOther);
    const char* CStr() const;
    CGameString LowerCase() const;
};

struct CGameResRef {
    char m_resRef[16];
    CGameResRef(const char* szName);
};

struct CResStruct {
    int32_t m_nID;
    CResStruct() : m_nID(-1) {}
};

struct CResList {
    int64_t m_nData;
    CResList() : m_nData(-1) {}
};

class CResGFF {
public:
    uint8_t m_pad0[0x90];
    int32_t m_bLoaded;
    uint8_t m_pad1[0x08];

    CResGFF(uint16_t nType, const char* szType, const CGameResRef& resRef);
    virtual ~CResGFF();

    int32_t GetTopLevelStruct(CResStruct* pStruct);
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szFieldID);
    uint32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pStruct, CResList* pList, uint32_t nIndex);
    CGameString ReadFieldCExoString(CResStruct* pStruct, const char* szFieldID, int32_t* pSuccess, const CGameString& sDefault);
};

class CResourceRegistry {
public:
    void RegisterEntry(const CGameString* sKey, int32_t* pFlags);
};

class CSubSystemEntry {
public:
    void Refresh();
};

class CSubSystemTable {
public:
    CSubSystemEntry* GetEntry(int32_t nId);
};

class CAppManager {
public:
    uint8_t m_pad0[0xb4];
    CSubSystemTable* m_pSubTable;
};

extern CResourceRegistry* g_pResourceRegistry;
extern CAppManager* g_pAppManager;
extern "C" void __cdecl FlushResourceCache(int32_t nMode, int32_t nFlag);

class CGameArea {
public:
    uint8_t m_pad0[0x20];
    CGameString m_sAreaName;

    void sub_004ae9c0();
};

void CGameArea::sub_004ae9c0() {
    CResStruct topStruct;
    CResStruct elemStruct;
    CResList resList;
    CGameString sUnused;
    int32_t nFlags = 0;

    CResGFF* pGff = new CResGFF(0x7f5, "RES ", "preload");
    if (!pGff->m_bLoaded) {
        delete pGff;
        return;
    }

    if (!pGff->GetTopLevelStruct(&topStruct)) {
        delete pGff;
        return;
    }

    CGameString sEntry;
    if (!pGff->GetList(&resList, &topStruct, "GlobalList")) {
        delete pGff;
        return;
    }

    int32_t bSuccess;
    for (uint32_t i = 0; i < pGff->GetListCount(&resList); ++i) {
        if (!pGff->GetListElement(&elemStruct, &resList, i)) {
            delete pGff;
            return;
        }
        sEntry = pGff->ReadFieldCExoString(&elemStruct, CGameString((int32_t)i).CStr(), &bSuccess, "");
        if (bSuccess) {
            g_pResourceRegistry->RegisterEntry(&sEntry, &nFlags);
        }
    }

    if (g_pAppManager->m_pSubTable->GetEntry(0x41)) {
        g_pAppManager->m_pSubTable->GetEntry(0x41)->Refresh();
        FlushResourceCache(0, 1);
    }

    CGameString sAreaKey = m_sAreaName;
    sAreaKey = sAreaKey.LowerCase();
    if (!pGff->GetList(&resList, &topStruct, sAreaKey.CStr())) {
        delete pGff;
        return;
    }
    for (uint32_t i = 0; i < pGff->GetListCount(&resList); ++i) {
        if (!pGff->GetListElement(&elemStruct, &resList, i)) {
            delete pGff;
            return;
        }
        sAreaKey = pGff->ReadFieldCExoString(&elemStruct, CGameString((int32_t)i).CStr(), &bSuccess, "");
        if (bSuccess) {
            g_pResourceRegistry->RegisterEntry(&sAreaKey, &nFlags);
        }
    }

    delete pGff;
}
