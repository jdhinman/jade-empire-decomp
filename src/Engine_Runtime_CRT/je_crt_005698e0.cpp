// Function: je_crt_005698e0
// Address:  0x005698e0 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:51:16.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005698e0
/*
 * Notes:
 * sub_005698e0 is a __thiscall factory with two ignored dword args. It allocates a new 0x64-byte timed/scheduled entry object via the CRT operator new (je_crt_006b27aa) and initialises it inline. It sets type 7 at +0x0; owner and target ids at +0x4/+0x8 to -1 (invalid); user data +0xc to 0; a timer block at +0x10..+0x20 (slot -1, elapsed 0, duration 0, repeat 0, active byte 0); and a link id at +0x60 to -1. The 0x24..0x5f range is left uninitialised and is presumably filled in by the receiver. It then registers the entry with a global list/manager object (pointer global, method reached through a sibling tail jump) as AddEntry(entry, 0). If the allocation fails it registers NULL. Type 7 is presumably one specific entry kind in a type-switched scheduler (timed UI fade, delayed command, etc.); the -1 owner and target mean it is not bound to any game object. Modders adding their own scheduled entries can mirror this layout: the 0x64-byte size, the field defaults and the type id at +0 are what the registry expects.
 */

struct CTimedEntry
{
    int           m_nType;
    int           m_nOwnerId;
    int           m_nTargetId;
    int           m_nUserData;
    int           m_nSlot;
    int           m_nElapsed;
    int           m_nDuration;
    int           m_nRepeat;
    unsigned char m_bActive;
    char          m_aData[0x60 - 0x21];
    int           m_nLinkId;

    CTimedEntry()
    {
        m_nSlot = -1;
        m_nElapsed = 0;
        m_nDuration = 0;
        m_nRepeat = 0;
        m_bActive = 0;
        m_nOwnerId = -1;
        m_nTargetId = -1;
        m_nUserData = 0;
        m_nLinkId = -1;
        m_nType = 7;
    }
};

struct CTimedEntryList
{
    void AddEntry(CTimedEntry* pEntry, int nFlags);
};

extern CTimedEntryList* g_pTimedEntries;

struct CTimedEntryFactory
{
    void CreateDefault(int nUnused0, int nUnused1);
};

void CTimedEntryFactory::CreateDefault(int nUnused0, int nUnused1)
{
    g_pTimedEntries->AddEntry(new CTimedEntry, 0);
}
