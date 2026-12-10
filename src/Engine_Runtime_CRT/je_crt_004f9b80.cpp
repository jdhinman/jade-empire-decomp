// Function: je_crt_004f9b80
// Address:  0x004f9b80 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:05:41.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9b80
/*
 * Notes:
 * CStoreTemplate::LoadStoreMultipliers deserializes a merchant store's BuyMultiplier and SellMultiplier floating-point price modifiers from a GFF resource structure after loading base object fields.
 * 
 * Parameters: CGffReader* pGff (GFF parser instance) and CGffStruct* pStruct (current GFF struct handle).
 * 
 * Algorithm: initializes a local integer bSuccess to 0 and calls LoadBaseFields(pGff, pStruct); if base loading fails (returns 0), returns 0 immediately. Otherwise, reads float field "BuyMultiplier" (default 1.0f / 0x3F800000) into m_fBuyMultiplier (offset +0x58) and float field "SellMultiplier" (default 1.0f) into m_fSellMultiplier (offset +0x5C) via CGffReader::ReadFloat(pStruct, szField, &bSuccess, 1.0f), and returns 1.
 * 
 * Under MSVC 7.1 /O2, allocating bSuccess via push ecx at prologue, zeroing it right before LoadBaseFields, and preserving pGff/pStruct/this in ebx/edi/esi across both ReadFloat calls matches all 40 instructions with zero stack delta.
 */

class CGffStruct;

class CGffReader {
public:
    float ReadFloat(CGffStruct* pStruct, const char* szFieldName, int* pSuccess, float fDefault);
};

class CStoreTemplate {
public:
    int m_nPad0[22];
    float m_fBuyMultiplier;
    float m_fSellMultiplier;

    int LoadBaseFields(CGffReader* pGff, CGffStruct* pStruct);
    int LoadStoreMultipliers(CGffReader* pGff, CGffStruct* pStruct);
};

int CStoreTemplate::LoadStoreMultipliers(CGffReader* pGff, CGffStruct* pStruct) {
    int bSuccess = 0;
    if (!LoadBaseFields(pGff, pStruct)) {
        return 0;
    }
    m_fBuyMultiplier = pGff->ReadFloat(pStruct, "BuyMultiplier", &bSuccess, 1.0f);
    m_fSellMultiplier = pGff->ReadFloat(pStruct, "SellMultiplier", &bSuccess, 1.0f);
    return 1;
}
