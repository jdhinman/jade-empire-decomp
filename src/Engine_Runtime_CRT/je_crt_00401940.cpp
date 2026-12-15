// Function: je_crt_00401940
// Address:  0x00401940 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:49:32.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00401940
/*
 * Notes:
 * CAIObjectRegistry::DispatchObject (VA 0x00401940, 64 bytes) is a __thiscall AI/event-queue helper that routes an AI object into one of five 16-byte bucket lists based on its category index. It resides alongside the EventQueue subsystem (0x00401900–0x004019C6) and is called by AI routines at 0x00401B30 and 0x004DEBA0.
 * 
 * Struct layout and parameters: `this` (ECX) points to an array of five 16-byte CAIBucket (CExoLinkedList) entries at +0x00..+0x4F. Parameter `CAIObject* pObject` ([esp+0x04]) has a virtual `GetAIInfo()` method at vtable slot +0x7C (index 31) returning `SAIObjectInfo*` (with `m_nCategory` at +0x04), and a key/identifier field at `pObject+0x08`.
 * 
 * Algorithm and side effects: Calls `pObject->GetAIInfo()`; if null, returns 0. Calls `pObject->GetAIInfo()->GetCategory()` to read the signed category index (`[eax+0x4]`) and rejects out-of-range values (`nCategory > 4 || nCategory < 0`) by returning 0. Otherwise computes `&m_aBuckets[nCategory]` (`this + (nCategory << 4)`) and invokes `CAIBucket::DispatchEntry(&pObject->m_nObjectId)` at 0x004017C0, returning its result in EAX.
 * 
 * Compiler codegen: Accessing `m_nCategory` via an inline `GetCategory()` member on `SAIObjectInfo` causes MSVC .NET 2003 (/O2 /Oy) to allocate `nCategory` directly into ECX (`mov ecx, [eax+4]`), eliminating a redundant `mov ecx, eax` before `shl ecx, 4` and matching all 29 instructions with zero stack delta.
 */

#include "je_common.h"

struct SAIObjectInfo {
    int m_nFlags;
    int m_nCategory;
    int GetCategory() const { return m_nCategory; }
};

class CAIObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual SAIObjectInfo* GetAIInfo() = 0;

    unsigned int m_nReserved04;
    unsigned int m_nObjectId;
};

struct CAIBucket {
    unsigned char m_aData[16];
    int DispatchEntry(unsigned int* pObjectId);
};

class CAIObjectRegistry {
public:
    CAIBucket m_aBuckets[5];

    int DispatchObject(CAIObject* pObject);
};

int CAIObjectRegistry::DispatchObject(CAIObject* pObject)
{
    if (!pObject->GetAIInfo()) {
        return 0;
    }
    int nCategory = pObject->GetAIInfo()->GetCategory();
    if (nCategory > 4 || nCategory < 0) {
        return 0;
    }
    return m_aBuckets[nCategory].DispatchEntry(&pObject->m_nObjectId);
}
