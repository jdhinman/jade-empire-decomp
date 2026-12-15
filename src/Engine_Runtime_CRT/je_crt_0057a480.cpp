// Function: je_crt_0057a480
// Address:  0x0057a480 (445 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:48:09.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057a480
/*
 * Notes:
 * CPanelPcStyleMap::ApplyStyleMapping commits a pending combat-style-to-quickslot assignment on the PC Style Map UI panel, logs the mapping, updates the active player creature's quickslot array, and resets the panel selection state.
 * 
 * Class Layout & Globals:
 * - this (CPanelPcStyleMap*): five 0x54C-byte UI widgets at +0x6A8, +0xBF4, +0x1140, +0x168C, +0x1BD8; GUI sound controller at +0x23B0; m_nSelectedStyle (+0x23E8); m_nSelectedQuickSlot (+0x23EC); m_aStyles (CExoArrayList<CStyleEntry*> at +0x23F0).
 * - CStyleEntry: m_nStyleId (+0x00), m_nNameStrRef (+0x78).
 * - CClientCreature: m_aQuickSlots[10] at +0x810.
 * - g_pExoBase (0x0076C588): provides m_pExoDebug (+0x08) and GetTlkTable() (+0x10).
 * - g_pClientExoApp (0x0076C924): provides player manager (+0xA0) -> GetActivePlayerCreature (0x00424700).
 * 
 * Algorithm:
 * 1. If both m_nSelectedStyle >= 0 and m_nSelectedQuickSlot >= 0: resolves the style's localized name via GetTlkTable()->GetSimpleString(m_nNameStrRef, 1, 0) and logs it to DebugPrint ("CPanelPcStyleMap: Style \"%s\" mapped to QuickSlot[%i]\n"); asserts m_nSelectedQuickSlot < 10 (CPanelPcStyleMap.cpp:0x385); writes m_nStyleId into pPlayer->m_aQuickSlots[m_nSelectedQuickSlot] and calls RefreshQuickSlots().
 * 2. Re-enables style widgets (+0x6A8, +0xBF4) and resets m_nSelectedStyle = -1 if >= 0.
 * 3. Re-enables quickslot widgets (+0x1BD8, +0x1140, +0x168C) and resets m_nSelectedQuickSlot = -1 if >= 0.
 * 4. Plays GUI confirmation sound 0x12B via m_cGuiSound.PlayGuiSound.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) installs an SEH frame for the by-value CExoString temporary passed to C++ varargs DebugPrint, inlines the first m_aStyles[] lookup while calling 0x0040A8E0 for the second, and matches exact scratch-register scheduling via inline CExoBase::GetTlkTable().
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    ~CExoString();
};

class CExoDebug
{
public:
    void Assert(int nLineNumber, const char* szFileName, const char* szMessage);
};

class CTlkTable
{
public:
    CExoString GetSimpleString(unsigned long nStrRef, int bUseMale, int bUnk);
};

struct CExoBase
{
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
    unsigned char m_pad0C[4];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlkTable() const { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;

struct CClientCreature
{
    unsigned char m_pad00[0x810];
    int m_aQuickSlots[10];
};

class CClientPlayerManager
{
public:
    CClientCreature* GetActivePlayerCreature();
};

struct CClientExoApp
{
    unsigned char m_pad00[0xa0];
    CClientPlayerManager* m_pPlayerManager;
};

extern CClientExoApp* g_pClientExoApp;

void DebugPrint(const char* szFormat, ...);

struct CStyleEntry
{
    int m_nStyleId;
    unsigned char m_pad04[0x74];
    unsigned long m_nNameStrRef;
};

template <class T>
class CExoArrayList
{
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum)
        {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CStyleMapWidget
{
    unsigned char m_pad00[0x54c];
};

class CStyleMapSound
{
public:
    unsigned char m_pad00[0x38];
    void PlayGuiSound(int nSoundId);
};

class CPanelPcStyleMap
{
public:
    unsigned char m_pad00[0x6a8];
    CStyleMapWidget m_cWidgetStyleList;
    CStyleMapWidget m_cWidgetStyleDesc;
    CStyleMapWidget m_cWidgetQuickSlot1;
    CStyleMapWidget m_cWidgetQuickSlot2;
    CStyleMapWidget m_cWidgetQuickSlot3;
    unsigned char m_pad2124[0x28c];
    CStyleMapSound m_cGuiSound;
    int m_nSelectedStyle;
    int m_nSelectedQuickSlot;
    CExoArrayList<CStyleEntry*> m_aStyles;

    void SetWidgetActive(CStyleMapWidget* pWidget, int bActive);
    void RefreshQuickSlots();
    void ApplyStyleMapping();
};

void CPanelPcStyleMap::ApplyStyleMapping()
{
    if (m_nSelectedStyle >= 0 && m_nSelectedQuickSlot >= 0)
    {
        DebugPrint(
            "CPanelPcStyleMap: Style \"%s\" mapped to QuickSlot[%i]\n",
            g_pExoBase->GetTlkTable()->GetSimpleString(m_aStyles[m_nSelectedStyle]->m_nNameStrRef, 1, 0),
            m_nSelectedQuickSlot + 1);

        if (m_nSelectedQuickSlot >= 10)
        {
            g_pExoBase->m_pExoDebug->Assert(0x385, ".\\CPanelPcStyleMap.cpp", 0);
        }

        CClientCreature* pPlayer = g_pClientExoApp->m_pPlayerManager->GetActivePlayerCreature();
        if (pPlayer != 0)
        {
            pPlayer->m_aQuickSlots[m_nSelectedQuickSlot] = m_aStyles[m_nSelectedStyle]->m_nStyleId;
            RefreshQuickSlots();
        }
    }

    if (m_nSelectedStyle >= 0)
    {
        SetWidgetActive(&m_cWidgetStyleList, 1);
        SetWidgetActive(&m_cWidgetStyleDesc, 1);
        m_nSelectedStyle = -1;
    }

    if (m_nSelectedQuickSlot >= 0)
    {
        SetWidgetActive(&m_cWidgetQuickSlot3, 1);
        SetWidgetActive(&m_cWidgetQuickSlot1, 1);
        SetWidgetActive(&m_cWidgetQuickSlot2, 1);
        m_nSelectedQuickSlot = -1;
    }

    m_cGuiSound.PlayGuiSound(0x12b);
}
