// Function: je_crt_004f9bf0
// Address:  0x004f9bf0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:01:36.701Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9bf0
/*
 * Notes:
 * Serializes a store/merchant object's pricing multipliers (`CStoreObject::SaveStore`) into a GFF struct (`CResGFF`), omitting fields that remain at their default value of `1.0f`.
 * 
 * Parameters & Key Fields:
 * - `this` (`CStoreObject*`, `__thiscall` in `ECX`):
 *   - `+0x58` (`m_fBuyMultiplier`, `float`): Price multiplier applied when buying items.
 *   - `+0x5c` (`m_fSellMultiplier`, `float`): Price multiplier applied when selling items.
 * - `pGFF` (`CResGFF*`): Destination GFF writer.
 * - `pStruct` (`CResStruct*`): Target GFF struct node.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `SaveBaseObject(pGFF, pStruct)` (`0x4d8840`); returns `0` immediately on failure.
 * 2. Writes `"BuyMultiplier"` via `CResGFF::WriteFieldFLOAT` (`0x652710`) if `m_fBuyMultiplier != 1.0f`.
 * 3. Writes `"SellMultiplier"` via `CResGFF::WriteFieldFLOAT` if `m_fSellMultiplier != 1.0f`.
 * 4. Returns `1` on success.
 * 
 * Compiler Codegen:
 * Calling an inline default-value wrapper `WriteFieldFLOATDefault(pStruct, fValue, szLabel, 1.0f)` causes MSVC 7.1 to spill `fValue` into the dead argument slot `[esp+0x14]` and perform x87 `fld 1.0f; fld [esp+0x14]; fucompp` instead of an integer bit-pattern `cmp eax, 0x3f800000`, matching 100.00%.
 */

struct CResStruct;

struct CResGFF {
    void WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szLabel);

    void WriteFieldFLOATDefault(CResStruct* pStruct, float fValue, const char* szLabel, float fDefault) {
        if (fValue != fDefault) {
            WriteFieldFLOAT(pStruct, fValue, szLabel);
        }
    }
};

struct CStoreObject {
    unsigned char m_pad00[0x58];
    float m_fBuyMultiplier;
    float m_fSellMultiplier;

    int SaveBaseObject(CResGFF* pGFF, CResStruct* pStruct);
    int SaveStore(CResGFF* pGFF, CResStruct* pStruct);
};

int CStoreObject::SaveStore(CResGFF* pGFF, CResStruct* pStruct) {
    if (!SaveBaseObject(pGFF, pStruct)) {
        return 0;
    }
    pGFF->WriteFieldFLOATDefault(pStruct, m_fBuyMultiplier, "BuyMultiplier", 1.0f);
    pGFF->WriteFieldFLOATDefault(pStruct, m_fSellMultiplier, "SellMultiplier", 1.0f);
    return 1;
}
