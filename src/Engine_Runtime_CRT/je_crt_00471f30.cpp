// Function: je_crt_00471f30
// Address:  0x00471f30 (293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:31:52.626Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471f30
/*
 * Notes:
 * CEffectTracker::CanAddEffect (0x00471F30, 293 bytes, Engine_Runtime_CRT.cpp) checks whether another instance of an effect identified by its upper-byte category tag can be added without exceeding that category's maximum active stack limit.
 * 
 * Parameters & Key Offsets:
 * - this (CEffectTracker*, ecx): forwarded unchanged to CountActiveEffects (0x00471ED0).
 * - nEffectId (uint32_t, [esp+4] -> esi): packed effect identifier whose high byte (nEffectId & 0xFF000000) encodes the effect category.
 * - nParam (int32_t, [esp+8]): context parameter forwarded to CountActiveEffects.
 * 
 * Algorithm & Side Effects:
 * 1. Queries nCount = CountActiveEffects(nEffectId, nParam).
 * 2. Dispatches on (nEffectId & 0xFF000000) across 21 effect categories (0x02000000..0x16000000):
 *    - 0x02000000 allows up to 3 concurrent instances.
 *    - 0x03000000..0x08000000 and 0x11000000 allow 1 instance.
 *    - 0x09000000..0x10000000 and 0x12000000..0x16000000 allow 1,000,000 (0xF4240, effectively unlimited).
 *    - Unrecognized categories default to limit 0.
 * 3. Returns 1 if nCount < nLimit, else 0.
 * 
 * Codegen Details:
 * - Because the 21 case labels are spaced by 0x01000000, MSVC 7.1 emits a balanced binary comparison tree pivoted at 0x0C000000, 0x07000000, 0x12000000, etc., and compares nCount < nLimit with a conditional move from zeroed edi.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CEffectTracker {
public:
    int32_t CountActiveEffects(int32_t nEffectId, int32_t nParam);
    int32_t CanAddEffect(int32_t nEffectId, int32_t nParam);
};

int32_t CEffectTracker::CanAddEffect(int32_t nEffectId, int32_t nParam) {
    int32_t bCanAdd = 0;
    int32_t nCount = CountActiveEffects(nEffectId, nParam);
    int32_t nLimit = 0;

    int32_t nCategory = nEffectId & 0xFF000000;
    switch (nCategory) {
    case 0x02000000:
        nLimit = 3;
        break;
    case 0x03000000:
        nLimit = 1;
        break;
    case 0x04000000:
        nLimit = 1;
        break;
    case 0x05000000:
        nLimit = 1;
        break;
    case 0x06000000:
        nLimit = 1;
        break;
    case 0x07000000:
        nLimit = 1;
        break;
    case 0x08000000:
        nLimit = 1;
        break;
    case 0x09000000:
        nLimit = 1000000;
        break;
    case 0x0A000000:
        nLimit = 1000000;
        break;
    case 0x0B000000:
        nLimit = 1000000;
        break;
    case 0x0C000000:
        nLimit = 1000000;
        break;
    case 0x0D000000:
        nLimit = 1000000;
        break;
    case 0x0E000000:
        nLimit = 1000000;
        break;
    case 0x0F000000:
        nLimit = 1000000;
        break;
    case 0x10000000:
        nLimit = 1000000;
        break;
    case 0x11000000:
        nLimit = 1;
        break;
    case 0x12000000:
        nLimit = 1000000;
        break;
    case 0x13000000:
        nLimit = 1000000;
        break;
    case 0x14000000:
        nLimit = 1000000;
        break;
    case 0x15000000:
        nLimit = 1000000;
        break;
    case 0x16000000:
        nLimit = 1000000;
        break;
    }

    if (nCount < nLimit) {
        bCanAdd = 1;
    }

    return bCanAdd;
}
