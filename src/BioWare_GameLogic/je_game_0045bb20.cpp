// Function: je_game_0045bb20
// Address:  0x0045bb20 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:36:28.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045bb20
/*
 * Notes:
 * CLoader::LoadFromGFF loads a BioWare GFF resource of type 0xbc4 by ResRef and constructs a game object from its top-level struct. It allocates a 0xa0-byte CResGFF on the heap under an EH guard (state 0) passing (0xbc4, tag, resRef). If CResGFF::m_bLoaded (+0x94) is zero, it deletes the GFF object via its virtual scalar deleting destructor and returns null. Otherwise, it fetches the top-level struct ID via GetTopLevelStruct(&nStructId) and calls CreateFromGFF(&nStructId, pGFF). When a valid object is returned, it copies the source ResRef into offset +0x28 (using by-value CResRef::operator=) and, if both 32-bit fields at +0x44 and +0x40 are zero (e.g., an uninitialized 64-bit timestamp or GUID), invokes the imported stdcall initializer on &m_val40 before deleting pGFF and returning pRes. Modders adding custom 0xbc4 GFF assets can hook CreateFromGFF or LoadFromGFF to inspect or override loaded records.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef operator=(const CResRef& rhs);
};

class CResGFF {
public:
    uint8_t m_pad04[0x90];
    int32_t m_bLoaded;
    uint8_t m_pad98[0x08];

    CResGFF(uint32_t nType, const char* szTag, const CResRef& resRef);
    virtual ~CResGFF();
    void GetTopLevelStruct(int32_t* pStructId);
};

class CResult {
public:
    uint8_t m_pad00[0x28];
    CResRef m_resRef28;
    uint8_t m_pad38[0x08];
    uint32_t m_val40;
    uint32_t m_val44;
};

extern void (__stdcall *g_pfnInit)(uint32_t* pOut);

class CLoader {
public:
    CResult* CreateFromGFF(int32_t* pStructId, CResGFF* pGFF);
    CResult* LoadFromGFF(const CResRef& resRef);
};

CResult* CLoader::LoadFromGFF(const CResRef& resRef) {
    int32_t nStructId = -1;
    CResGFF* pGFF = new CResGFF(0xbc4, "TAG", resRef);
    if (pGFF->m_bLoaded == 0) {
        delete pGFF;
        return 0;
    }
    pGFF->GetTopLevelStruct(&nStructId);
    CResult* pRes = CreateFromGFF(&nStructId, pGFF);
    if (pRes) {
        pRes->m_resRef28 = resRef;
        if (pRes->m_val44 == 0 && pRes->m_val40 == 0) {
            g_pfnInit(&pRes->m_val40);
        }
    }
    delete pGFF;
    return pRes;
}
