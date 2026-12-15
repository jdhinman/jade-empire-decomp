// Function: je_crt_0046dd90
// Address:  0x0046dd90 (349 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:05:45.014Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046dd90
/*
 * Notes:
 * CCreatureStats::LoadResistances populates a creature's style-resistance properties from the resistance 2DA table (table ID 0x5c) based on the "ResistanceID" column in the creature/appearance 2DA table (table ID 3).
 * 
 * Parameters & Key Offsets:
 * - this (ECX / EDI): CCreatureStats* owning m_aStyleResistances (CExoArrayList<SStyleResistance*>) at +0x104.
 * - nCreatureRow ([esp+4]): row index in 2DA table 3 from which "ResistanceID" is queried.
 * - g_pRules->m_p2DArrays (+0x00): C2DArrays* accessed via Get2DArrays()->Get2DA(id).
 * - C2DA::m_cColumns (+0x1c): column list sub-object whose virtual GetCount() (vtable +0x4) returns total column count.
 * 
 * Behavior & Side Effects:
 * 1. Fetches the resistance 2DA table (ID 0x5c) and queries 2DA table 3 row nCreatureRow column "ResistanceID" into nResistanceID.
 * 2. If found and nResistanceID >= 0, loops column index i from 1 to pResist2DA->m_cColumns.GetCount() - 1.
 * 3. Reads each float entry via GetFLOATEntry(nResistanceID, i, &fValue). For non-zero values (fValue != 0.0f), invokes SetProperty(i + 999, fValue):
 *    - Calls GetPropertyPtr(nPropertyId); if a built-in property slot exists, writes *pProp = fValue.
 *    - Otherwise, if nPropertyId >= 1000, allocates an 8-byte SStyleResistance { nPropertyId - 1000, fValue } and appends it to m_aStyleResistances.
 * 
 * Compiler Codegen Notes:
 * - Implicit CExoString("ResistanceID") conversion with nested if checks ensures ~CExoString() runs before testing the return value and nResistanceID >= 0 under /EHsc.
 * - Accessing m_p2DArrays through an inline Get2DArrays() getter matches the early ECX load at L21 and aligns the scratch register round-robin phase across the entire loop.
 * - MSVC strength-reduces loop variable i into ESI = i + 999 (starting at 0x3e8) and spills the inlined SetProperty float parameter into the dead nCreatureRow stack slot.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString(const char* sSource);
    ~CExoString();
};

class C2DAColumnList {
public:
    virtual ~C2DAColumnList();
    virtual int GetCount() const;
};

class C2DA {
public:
    unsigned char m_pad00[0x1c];
    C2DAColumnList m_cColumns;

    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
    int GetFLOATEntry(int nRow, int nColumn, float* pValue);
};

class C2DArrays {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DArrays* m_p2DArrays;

    C2DArrays* Get2DArrays() {
        return m_p2DArrays;
    }
};

extern CRules* g_pRules;

struct SStyleResistance {
    int m_nResistStyle;
    float m_fResistAmount;
};

class CStyleResistanceList {
public:
    void Add(SStyleResistance* const& pItem);
};

class CCreatureStats {
public:
    unsigned char m_pad00[0x104];
    CStyleResistanceList m_aStyleResistances;

    float* GetPropertyPtr(int nPropertyId);

    __forceinline void SetProperty(int nPropertyId, float fValue) {
        float* pProp = GetPropertyPtr(nPropertyId);
        if (pProp != 0) {
            *pProp = fValue;
        } else if (nPropertyId >= 1000) {
            SStyleResistance* pResist = new SStyleResistance;
            pResist->m_nResistStyle = nPropertyId - 1000;
            SStyleResistance* pAdd = pResist;
            pResist->m_fResistAmount = fValue;
            m_aStyleResistances.Add(pAdd);
        }
    }

    void LoadResistances(int nCreatureRow);
};

void CCreatureStats::LoadResistances(int nCreatureRow) {
    C2DA* pResist2DA = g_pRules->Get2DArrays()->Get2DA(0x5c);
    int nResistanceID = 0;
    float fValue;

    if (g_pRules->Get2DArrays()->Get2DA(3)->GetINTEntry(nCreatureRow, "ResistanceID", &nResistanceID)) {
        if (nResistanceID >= 0) {
            for (int i = 1; i < pResist2DA->m_cColumns.GetCount(); i++) {
                if (pResist2DA->GetFLOATEntry(nResistanceID, i, &fValue)) {
                    if (fValue != 0.0f) {
                        SetProperty(i + 999, fValue);
                    }
                }
            }
        }
    }
}
