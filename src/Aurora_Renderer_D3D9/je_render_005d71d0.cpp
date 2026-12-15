// Function: je_render_005d71d0
// Address:  0x005d71d0 (349 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:01:52.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d71d0
/*
 * Notes:
 * LoadCompressedTexture (VA 0x005D71D0, 349 bytes) resolves whether a requested texture should be loaded as a compressed texture resource (type 0x0BC9) rather than a TGA (type 0x0003) according to Aurora Engine resource-location priority, then loads and extracts it.
 * 
 * Parameters and stack layout (__cdecl):
 * - pszResRef ([esp+0x3C]): const char* texture resource name.
 * - a1..a10 ([esp+0x40..0x64]): ten 32-bit texture loading/extraction parameters forwarded to CResTexture::Extract.
 * - Local frame (0x20 bytes): nLocTga ([esp+0x0C]), nLocCompressed ([esp+0x10]), operator new temp ([esp+0x14]), and 16-byte CResRef ([esp+0x1C]).
 * 
 * Algorithm and side effects:
 * 1. Constructs CResRef(pszResRef) and queries g_pExoResMan->Exists for resource types 0x0BC9 (compressed texture) and 0x0003 (TGA), resetting each location to 0 if not found.
 * 2. Evaluates BioWare resource location priority: Override (2) > Module (4) > Hak (3) > Bif (1). If the compressed resource wins (or exists in Bif when neither is higher), proceeds; otherwise returns NULL so the caller falls back to TGA.
 * 3. Allocates a 0x1C-byte CResTexture via new CResTexture(pszResRef, 0) (guarded by EH state 0, constructing CResRef directly in the call argument slot via implicit conversion). Returns NULL if allocation fails.
 * 4. Calls pTex->Demand(); on failure deletes pTex via its virtual deleting destructor and returns NULL.
 * 5. Calls pTex->Extract(a1..a10) and returns pTex->GetTextureData().
 * 
 * Codegen note: Representing CResRef with uint32_t[4] avoids triggering MSVC 7.1's /GS stack cookie (no local char array >= 5 bytes), and declaring nLocTga before nLocCompressed matches the exact zero-initialization order at [esp+0x18]/[esp+0x1C] for a 123/123 match.
 */

class CResRef {
public:
    CResRef(const char* pszName);

    uint32_t m_resRef[4];
};

class CExoResMan {
public:
    int32_t Exists(const CResRef& cResRef, uint16_t nType, uint32_t* pLocation);
};

extern CExoResMan* g_pExoResMan;

class CResTexture {
public:
    CResTexture(CResRef cResRef, int32_t bAutoRequest);
    virtual ~CResTexture();

    int32_t Demand();
    void Extract(int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5,
                 int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10);
    void* GetTextureData();

    unsigned char m_pad04[0x18];
};

void* LoadCompressedTexture(
    const char* pszResRef,
    int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5,
    int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10)
{
    CResRef cResRef(pszResRef);
    uint32_t nLocTga = 0;
    uint32_t nLocCompressed = 0;

    if (!g_pExoResMan->Exists(cResRef, 0x0BC9, &nLocCompressed)) {
        nLocCompressed = 0;
    }
    if (!g_pExoResMan->Exists(cResRef, 0x0003, &nLocTga)) {
        nLocTga = 0;
    }

    if (nLocCompressed == 2) {
    } else if (nLocTga == 2) {
        return 0;
    } else if (nLocCompressed == 4) {
    } else if (nLocTga == 4) {
        return 0;
    } else if (nLocCompressed == 3) {
    } else if (nLocTga == 3) {
        return 0;
    } else if (nLocCompressed != 1) {
        return 0;
    }

    CResTexture* pTex = new CResTexture(pszResRef, 0);
    if (!pTex) {
        return 0;
    }

    if (!pTex->Demand()) {
        delete pTex;
        return 0;
    }

    pTex->Extract(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
    return pTex->GetTextureData();
}
