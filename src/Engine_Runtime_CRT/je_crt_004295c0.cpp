// Function: je_crt_004295c0
// Address:  0x004295c0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:07:34.137Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004295c0
/*
 * Notes:
 * CGameEntity::QueryOwnerData (Engine_Runtime_CRT.cpp, 0x004295c0, 99 bytes) extracts the packed table index from an entity's owner object ID bitfield and forwards a category-2 lookup to DispatchOwnerQuery.
 * 
 * Parameters (thiscall, ret 0x4):
 * - pOut (void*): Destination pointer forwarded to DispatchOwnerQuery (0x460300).
 * 
 * Key struct layout and globals:
 * - CGameEntity::m_oidOwner (+0x11C): Packed 32-bit object handle (compared against g_nInvalidObjectId = 0xFFFFFFFF).
 * - g_nObjectIdTypeMask (0x20000): Bit distinguishing high-range vs low-range object ID bit layouts.
 * - g_nObjectIdHighIndexMask (0x1FFFF) / g_nObjectIdHighIndexShift (0) and g_nObjectIdLowIndexMask (0x3FFF) / g_nObjectIdLowIndexShift (0): Global bit-extraction masks and shifts.
 * 
 * Algorithm and side effects:
 * Returns 0 immediately if m_oidOwner == g_nInvalidObjectId. Otherwise tests m_oidOwner against g_nObjectIdTypeMask: if set, extracts (m_oidOwner & g_nObjectIdHighIndexMask) >> g_nObjectIdHighIndexShift; if clear, extracts (m_oidOwner & g_nObjectIdLowIndexMask) >> g_nObjectIdLowIndexShift. Calls DispatchOwnerQuery(nIdx, 2, pOut) and returns its result.
 * 
 * Compiler codegen notes:
 * Keeping the DispatchOwnerQuery return inside both branches matches the duplicated push/call/ret 0x4 tails emitted by MSVC 7.1 /O2 with zero stack frame and no callee-saved pushes.
 */

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nObjectIdTypeMask;
extern uint32_t g_nObjectIdHighIndexMask;
extern uint32_t g_nObjectIdHighIndexShift;
extern uint32_t g_nObjectIdLowIndexMask;
extern uint32_t g_nObjectIdLowIndexShift;

class CGameEntity {
public:
    uint32_t m_pad00[0x11C / 4];
    uint32_t m_oidOwner; // +0x11C

    int DispatchOwnerQuery(uint32_t nIndex, int nCategory, void* pOut);
    static inline uint32_t ExtractIndex(const uint32_t& oid)
    {
        if ((oid & g_nObjectIdTypeMask) != 0) {
            return (oid & g_nObjectIdHighIndexMask) >> g_nObjectIdHighIndexShift;
        }
        return (oid & g_nObjectIdLowIndexMask) >> g_nObjectIdLowIndexShift;
    }
    int QueryOwnerData(void* pOut);
};

int CGameEntity::QueryOwnerData(void* pOut)
{
    if (m_oidOwner == g_nInvalidObjectId) {
        return 0;
    }
    return DispatchOwnerQuery(ExtractIndex(m_oidOwner), 2, pOut);
}
