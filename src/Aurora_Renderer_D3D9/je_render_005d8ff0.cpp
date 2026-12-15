// Function: je_render_005d8ff0
// Address:  0x005d8ff0 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:28:26.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8ff0
/*
 * Notes:
 * CMaterialManager::RegisterMaterial (VA 0x005D8FF0, __thiscall, 330 bytes) registers or acquires a render material in the Aurora D3D9 material manager, deduplicating identical materials by reference count and optionally delegating material ID assignment to a global override callback.
 * 
 * Parameters & Key Struct Fields:
 * - pTemplate (CMaterial*, size 0x124 bytes): Input material descriptor.
 *   - +0x5C (int m_nRefCount): Material reference count (incremented on cache hit, initialized to 2 on new registration).
 *   - +0x60 (char[32] m_szTexture0): Primary texture name serialized by SerializeToString (0x005F4B20) and loaded by LoadTextures (0x005F4D30).
 *   - +0x120 (int m_nMaterialId): Assigned material table index.
 * - this+0x18 (int m_nMaterialCount): Current number of registered materials in CMaterialManager.
 * - g_pfnMaterialOverrideCallback (0x0079BB80): Optional __cdecl callback taking (int* pOutMaterialId, char* szDescription) and returning bool.
 * 
 * Algorithm & Side Effects:
 * 1. Searches existing materials via FindMaterial(pTemplate) (0x005D8500). On a hit, increments m_nRefCount and returns the existing CMaterial*.
 * 2. On a miss, heap-allocates a temporary 0x124-byte CMaterial via new CMaterial() (0x005F5210) and copies *pTemplate via default memberwise assignment (rep movsd, 0x49 dwords).
 * 3. If g_pfnMaterialOverrideCallback is null, assigns m_nMaterialCount to pCopy->m_nMaterialId and inserts via InsertMaterial(pCopy, nMaterialId) (0x005D8CD0). Otherwise serializes pCopy into a 2048-byte stack buffer, invokes the callback, and inserts on true or deletes pCopy on false.
 * 4. Deletes pCopy (non-virtual ~CMaterial at 0x005F4EC0 + operator delete), sets pResult->m_nRefCount = 2, calls pResult->LoadTextures(), and returns pResult.
 * 
 * Compiler Codegen:
 * MSVC 7.1 emits both an SEH frame (for throwing new CMaterial()) and a /GS security cookie (for char szDescription[2048]), producing an 0x80C-byte local frame.
 */

class CMaterial {
public:
    unsigned char m_pad00[0x5c];
    int m_nRefCount;                // 0x5c
    unsigned char m_pad60[0xc0];
    int m_nMaterialId;              // 0x120

    CMaterial();
    ~CMaterial();
    void SerializeToString(char* szOutBuffer);
    void LoadTextures();
};

typedef bool (__cdecl *MaterialOverrideCallback)(int* pOutMaterialId, char* szDescription);
extern MaterialOverrideCallback g_pfnMaterialOverrideCallback;

class CMaterialManager {
public:
    unsigned char m_pad00[0x18];
    int m_nMaterialCount;           // 0x18

    CMaterial* FindMaterial(CMaterial* pTemplate);
    CMaterial* InsertMaterial(CMaterial* pMaterial, int nMaterialId);
    CMaterial* RegisterMaterial(CMaterial* pTemplate);
};

CMaterial* CMaterialManager::RegisterMaterial(CMaterial* pTemplate) {
    CMaterial* pExisting = FindMaterial(pTemplate);
    CMaterial* pResult = 0;
    if (pExisting == 0) {
        CMaterial* pCopy = new CMaterial();
        *pCopy = *pTemplate;

        if (g_pfnMaterialOverrideCallback == 0) {
            int nMaterialId = m_nMaterialCount;
            pCopy->m_nMaterialId = nMaterialId;
            pResult = InsertMaterial(pCopy, nMaterialId);
        } else {
            int nMaterialId = 0;
            char szDescription[2048];
            szDescription[0] = '\0';
            pCopy->SerializeToString(szDescription);
            if (g_pfnMaterialOverrideCallback(&nMaterialId, szDescription)) {
                pCopy->m_nMaterialId = nMaterialId;
                pResult = InsertMaterial(pCopy, nMaterialId);
            } else {
                delete pCopy;
            }
        }

        delete pCopy;
        pResult->m_nRefCount = 2;
        pResult->LoadTextures();
        return pResult;
    } else {
        pExisting->m_nRefCount++;
        return pExisting;
    }
}
