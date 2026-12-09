// Function: je_ui_0051d4c0
// Address:  0x0051d4c0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:38:39.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d4c0
/*
 * Notes:
 * List removal helper in UI_GUI_Menus.cpp (VA 0x0051d4c0, 99 bytes, __thiscall, one 4-byte stack argument cleaned by the callee with ret 4). The owning object embeds a CGuiList at +0x30; the list layout is int m_nCount at +0x0, int m_nCapacity at +0x4 and int* m_pItems at +0x8. The routine scans m_pItems linearly against nKey using m_nCount as the bound and returns early through the miss path when the count is not positive or the item is absent. On a hit it issues two member calls on the list with the list address in ecx: the first receives the found index in a pushed argument, the second receives the address of the stack copy of nKey, so the key object stays owned by the caller and is passed by const pointer. The miss path resolves the global application slot (g_pApp at a fixed data address), loads the exception object pointer from offset +8, and calls Throw(926, source file, message) before returning, which is the standard JE assertion/error idiom. FindIndex inlines completely under /Ob2, so no search call exists in the object code; the compiler strength-reduces m_pItems[i] to a walking pointer and keeps the counter in eax, which is reused as the argument of the first member call. Because the miss branch ends in a return, the epilogue is duplicated for the two exits.
 */

struct CException
{
    void Throw(int nLine, const char* szFile, const char* szMsg);
};

struct CApp
{
    char pad_00[8];
    CException* m_pException;
};

extern CApp* g_pApp;

struct CGuiList
{
    int m_nCount;
    int m_nCapacity;
    int* m_pItems;

    int FindIndex(int nKey);
    void Select(int nIndex);
    void AddKey(const int* pKey);
};

struct CGuiMenu
{
    char pad_0000[0x30];
    CGuiList m_List;

    void Remove(int nKey);
};

int CGuiList::FindIndex(int nKey)
{
    for (int i = 0; i < m_nCount; i++)
    {
        if (m_pItems[i] == nKey)
            return i;
    }
    return -1;
}

void CGuiMenu::Remove(int nKey)
{
    int nIndex = m_List.FindIndex(nKey);
    if (nIndex == -1)
    {
        g_pApp->m_pException->Throw(926, ".\\cguimenu.cpp",
            "CGuiMenu::Remove - key not found in list");
        return;
    }
    m_List.Select(nIndex);
    m_List.AddKey(&nKey);
}
