// Function: je_crt_00429470
// Address:  0x00429470 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:33:09.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429470
/*
 * Notes:
 * CEventObject::NotifyLinkedTargets (0x00429470, 330 bytes) iterates over both primary and secondary linked-target lists associated with an object's decoded ID index and an event identifier, firing each active target's virtual notification callback.
 * 
 * Parameters:
 * - this (CEventObject*, ecx): Game object containing a packed CExoObjectId m_objectId at +0x11C.
 * - nEventId (uint32_t): Event or link-channel identifier passed to the linked-target queries.
 * 
 * Algorithm & Side Effects:
 * 1. Runs two sequential unsigned index loops (i = 0 .. GetLinkedCount(...) - 1): first with bPrimary = 1, then with bPrimary = 0.
 * 2. On every count check and element lookup, decodes m_objectId.GetIndex() using the global Aurora object-ID bit-layout constants: if (m_nRawId & g_nObjectIdExtFlag [0x6e8350 = 0x20000]) returns (m_nRawId & g_nObjectIdExtMask [0x6e8368 = 0x1FFFF]) >> g_nObjectIdExtShift [0x6e836c]; otherwise returns (m_nRawId & g_nObjectIdBaseMask [0x6e8360 = 0x3FFF]) >> g_nObjectIdBaseShift [0x6e8364].
 * 3. Queries GetLinkedCount(nObjIdx, nEventId, bPrimary) [0x00460630] and GetLinkedTarget(nObjIdx, nEventId, i, bPrimary) [0x004601b0]. For each non-null target whose embedded CObjectStatus at +0x0C reports IsActive() [0x00654ed0] != 0, invokes virtual OnEventNotify() via vtable slot +0x8C.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /G7 inlines CExoObjectId::GetIndex() four times (twice per loop), uses ebx for the unsigned loop index and ebp for nEventId, aligns both loop headers with lea esp,[esp+0]/mov edi,edi, and naturally rotates eax/edx for the vtable pointer across the two loops.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern uint32_t g_nObjectIdExtFlag;
extern uint32_t g_nObjectIdExtMask;
extern uint32_t g_nObjectIdExtShift;
extern uint32_t g_nObjectIdBaseMask;
extern uint32_t g_nObjectIdBaseShift;

struct CExoObjectId {
    uint32_t m_nRawId;

    uint32_t GetIndex() const {
        if (m_nRawId & g_nObjectIdExtFlag) {
            return (m_nRawId & g_nObjectIdExtMask) >> g_nObjectIdExtShift;
        }
        return (m_nRawId & g_nObjectIdBaseMask) >> g_nObjectIdBaseShift;
    }
};

class CObjectStatus {
public:
    int32_t IsActive();
};

class CLinkedTarget {
public:
    uint8_t m_pad04[0x08];
    CObjectStatus m_status;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void OnEventNotify();
};

class CEventObject {
public:
    uint8_t m_pad00[0x11C];
    CExoObjectId m_objectId;

    uint32_t GetLinkedCount(uint32_t nObjIdx, uint32_t nEventId, int32_t bPrimary);
    CLinkedTarget* GetLinkedTarget(uint32_t nObjIdx, uint32_t nEventId, uint32_t nIndex, int32_t bPrimary);

    void NotifyLinkedTargets(uint32_t nEventId);
};

void CEventObject::NotifyLinkedTargets(uint32_t nEventId) {
    for (uint32_t i = 0; i < GetLinkedCount(m_objectId.GetIndex(), nEventId, 1); ++i) {
        CLinkedTarget* pTarget = GetLinkedTarget(m_objectId.GetIndex(), nEventId, i, 1);
        if (pTarget && pTarget->m_status.IsActive()) {
            pTarget->OnEventNotify();
        }
    }

    for (uint32_t i = 0; i < GetLinkedCount(m_objectId.GetIndex(), nEventId, 0); ++i) {
        CLinkedTarget* pTarget = GetLinkedTarget(m_objectId.GetIndex(), nEventId, i, 0);
        if (pTarget && pTarget->m_status.IsActive()) {
            pTarget->OnEventNotify();
        }
    }
}
