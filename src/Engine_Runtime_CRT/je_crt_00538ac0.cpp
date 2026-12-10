// Function: je_crt_00538ac0
// Address:  0x00538ac0 (325 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:00:09.265Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538ac0
/*
 * Notes:
 * CGuiStylePreview::UpdatePreviewModel (0x00538ac0, 325 bytes) ensures the currently selected character/style preview entry's RIM archive is loaded and refreshes the 3D model preview widget with the entry's model and idle "ready" animation.
 * 
 * Parameters:
 * - this (ecx): CGuiStylePreview* with int32_t m_nActiveTimer (+0x16CC), CModelPreviewWidget* m_pModelWidget (+0x5BFC), int32_t m_nSelectedIndex (+0x5C24), and CExoArrayList<SPreviewEntry> m_aEntries (+0x5C40; 36-byte entries with CExoString m_sModelName at +0x0C and CResName m_sRimPath at +0x18).
 * 
 * Algorithm and side effects:
 * 1. If m_nActiveTimer >= 0, resets it to -1.
 * 2. If m_nSelectedIndex >= 0:
 *    - Checks g_pExoResMan (0x0076ad7c)->IsRimLoaded(&m_aEntries[m_nSelectedIndex].m_sRimPath) via GetRimState (0x006555b0) == 3. If not yet loaded, calls DemandRim(pPath, 0, 0, 1) (0x00657a00).
 *    - If m_pModelWidget (+0x5BFC) is non-null, calls ResetPreviewState (0x00538480), ClearModel(0) (vtable +0x2C), LoadModel(m_sModelName.GetCStr(0)) (0x00653f10, vtable +0x28), and PlayAnimation("ready", 1.0f, 0, 0, 0.5f, 0) (vtable +0x18).
 * 
 * Codegen notes: Inline CExoResMan::IsRimLoaded() returning bool (GetRimState(pName) == 3) keeps the exobase.h (0x72B) bounds-check assert in eax and places mov ecx, g_pExoResMan ahead of push 0; push eax in the DemandRim call.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CExoDebugLogger {
public:
    void AssertFailure(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoDebugSystem {
    uint8_t m_pad00[0x08];
    CExoDebugLogger* m_pLogger;
};

extern CExoDebugSystem* g_pDebugSystem;

template <typename T>
struct CExoArrayList {
    int32_t m_nLength;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pDebugSystem->m_pLogger->AssertFailure(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CExoString {
    uint8_t m_pad00[0x0C];

    const char* GetCStr(int32_t nArg);
};

struct CResName {
    uint8_t m_pad00[0x0C];
};

struct SPreviewEntry {
    uint8_t m_pad00[0x0C];
    CExoString m_sModelName;
    CResName m_sRimPath;
};

class CExoResMan {
public:
    int32_t GetRimState(CResName* pName);
    void DemandRim(CResName* pName, int32_t a2, int32_t a3, int32_t a4);
    bool IsRimLoaded(CResName* pName) { return GetRimState(pName) == 3; }
};

extern CExoResMan* g_pExoResMan;

class CModelPreviewWidget {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int32_t a3, int32_t a4, float fBlend, int32_t a6);
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void LoadModel(const char* szModel);
    virtual void ClearModel(int32_t nFlags);
};

class CGuiStylePreview {
public:
    uint8_t m_pad00[0x16CC];
    int32_t m_nActiveTimer;
    uint8_t m_pad16D0[0x452C];
    CModelPreviewWidget* m_pModelWidget;
    uint8_t m_pad5C00[0x24];
    int32_t m_nSelectedIndex;
    uint8_t m_pad5C28[0x18];
    CExoArrayList<SPreviewEntry> m_aEntries;

    void ResetPreviewState();
    void UpdatePreviewModel();
};

void CGuiStylePreview::UpdatePreviewModel() {
    if (m_nActiveTimer >= 0) {
        m_nActiveTimer = -1;
    }

    if (m_nSelectedIndex >= 0) {
        if (!g_pExoResMan->IsRimLoaded(&m_aEntries[m_nSelectedIndex].m_sRimPath)) {
            g_pExoResMan->DemandRim(&m_aEntries[m_nSelectedIndex].m_sRimPath, 0, 0, 1);
        }

        if (m_pModelWidget) {
            ResetPreviewState();
            m_pModelWidget->ClearModel(0);
            m_pModelWidget->LoadModel(m_aEntries[m_nSelectedIndex].m_sModelName.GetCStr(0));
            m_pModelWidget->PlayAnimation("ready", 1.0f, 0, 0, 0.5f, 0);
        }
    }
}
