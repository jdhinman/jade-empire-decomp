// Function: je_crt_005012e0
// Address:  0x005012e0 (690 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:56:08.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005012e0
/*
 * Notes:
 * LoadColorCurves (0x005012e0, __cdecl) loads a 256-entry-per-channel color grading / curves lookup table resource (Aurora resource type 0x0BD0, standard 3-channel or 4-channel Photoshop .amp curve format) into caller-provided Red, Green, and Blue 256-byte LUT buffers.
 * 
 * Parameters & Key Types:
 * - pResRef (CResRef*, [ebp+0x08]): Resource reference to the color curves asset; validated via CResRef::IsValid().
 * - pRedLUT (unsigned char*, [ebp+0x0c]): 256-byte destination buffer for the red channel LUT.
 * - pGreenLUT (unsigned char*, [ebp+0x10]): 256-byte destination buffer for the green channel LUT.
 * - pBlueLUT (unsigned char*, [ebp+0x14]): 256-byte destination buffer for the blue channel LUT.
 * - Returns int: 1 on success, 0 if any pointer is null, the ResRef is invalid, Demand() fails, or the resource size is outside [0x300, 0x500].
 * 
 * Algorithm & Side Effects:
 * 1. Validates non-null LUT pointers and pResRef->IsValid().
 * 2. Allocates a 0x28-byte CResColorCurves object via `new`, registers it with g_pExoResMan->SetResObject(pResRef, 0xbd0, pRes), and calls virtual pRes->Demand() (vtable +0x04).
 * 3. Reads pRes->GetSize(). If nSize < 0x300 (768 bytes) or nSize > 0x500 (1280 bytes), releases and conditionally deletes pRes via RemoveFromTable() and returns 0.
 * 4. For 768-byte (3-channel) files, copies 256 bytes each to Red (+0), Green (+256), and Blue (+512).
 * 5. For larger (4/5-channel) files, copies the first 256 bytes into a local aMasterLUT[256], copies Red (+256), Green (+512), and Blue (+768), then composes every entry through the master curve (`pChan[i] = aMasterLUT[pChan[i]]`).
 * 6. Releases the resource (vtable +0x18), deletes it if g_pExoResMan->RemoveFromTable(pRes) returns 0, and returns 1.
 * 
 * Codegen Details:
 * - The 256-byte stack array triggers both `/GS` stack cookie checking and 8-byte stack alignment (`and esp, -8`).
 * - MSVC 7.1 `/O2` emits `rep movsd` (`ecx = 0x40`) for each 256-byte `memcpy` and automatically 4x-unrolls the 256-iteration composition loop into 64 iterations using differential pointer offsets.
 */

#include <string.h>

struct CResRef {
    char m_szResRef[16];
    int IsValid();
};

struct CResColorCurves {
    unsigned char m_pad04[0x24];

    CResColorCurves();
    virtual ~CResColorCurves();
    virtual int Demand();
    virtual void Reserved08();
    virtual void Reserved0C();
    virtual void Reserved10();
    virtual void Reserved14();
    virtual void Release();

    unsigned int GetSize();
    void* GetData();
};

struct CExoResMan {
    void SetResObject(const CResRef* pResRef, unsigned short nType, CResColorCurves* pRes);
    int RemoveFromTable(CResColorCurves* pRes);
};

extern CExoResMan* g_pExoResMan;

int __cdecl LoadColorCurves(
    CResRef* pResRef,
    unsigned char* pRedLUT,
    unsigned char* pGreenLUT,
    unsigned char* pBlueLUT)
{
    if (!pRedLUT || !pGreenLUT || !pBlueLUT || !pResRef->IsValid()) {
        return 0;
    }

    CResColorCurves* pRes = new CResColorCurves();
    g_pExoResMan->SetResObject(pResRef, 0xbd0, pRes);
    if (!pRes->Demand()) {
        pRes->Release();
        if (!g_pExoResMan->RemoveFromTable(pRes)) {
            delete pRes;
        }
        return 0;
    }

    unsigned int nSize = pRes->GetSize();
    if (nSize < 0x300 || nSize > 0x500) {
        pRes->Release();
        if (!g_pExoResMan->RemoveFromTable(pRes)) {
            delete pRes;
        }
        return 0;
    }

    unsigned char* pData = (unsigned char*)pRes->GetData();
    if (nSize == 0x300) {
        memcpy(pRedLUT, pData, 256);
        memcpy(pGreenLUT, pData + 256, 256);
        memcpy(pBlueLUT, pData + 512, 256);
    } else {
        unsigned char aMasterLUT[256];
        memcpy(aMasterLUT, pData, 256);
        memcpy(pRedLUT, pData + 256, 256);
        memcpy(pGreenLUT, pData + 512, 256);
        memcpy(pBlueLUT, pData + 768, 256);

        for (int i = 0; i < 256; i++) {
            pRedLUT[i] = aMasterLUT[pRedLUT[i]];
            pGreenLUT[i] = aMasterLUT[pGreenLUT[i]];
            pBlueLUT[i] = aMasterLUT[pBlueLUT[i]];
        }
    }

    pRes->Release();
    if (!g_pExoResMan->RemoveFromTable(pRes)) {
        delete pRes;
    }
    return 1;
}
