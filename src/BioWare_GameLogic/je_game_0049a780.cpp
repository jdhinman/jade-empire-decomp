// Function: je_game_0049a780
// Address:  0x0049a780 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:05:55.076Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a780
/*
 * Notes:
 * Sub0049a780 is the twin of Sub0049a720 in BioWare_GameLogic: 96 bytes, local frame 0x8, ret 0x8, so two stack arguments the body never reads. Flow: fetch the id producer from the global manager at +0x9c (je_crt_00694ca0) and ask it to fill an int through its pointer argument; a zero return means nothing is queued, and the helper bails out with the -100 (0xffffff9c) sentinel. Otherwise the id is copied into a fresh stack slot as a by-value key and handed to the keyed map at manager +0xa0 (je_game_004611b0). A null node result means quiet success, return 0. A non-null node carries a notification object pointer at +0x524; when set, its parameterless method is called (je_game_00450310 here, je_game_00450340 in the preceding twin) and the helper still returns 0. Registers: EAX owns the manager global and every callee result, ECX is the thiscall receiver of all three calls, EDX only carries stack-argument addresses. Because the notification object is called directly with no vtable load, +0x524 holds a concrete class, not a polymorphic interface. For porting: pad the manager struct to 0x9c, document the +0xa0 map and the +0x524 notify slot, and keep the negative sentinel so callers that distinguish 'no id available' from 'id without notification' behave the same.
 */

// BioWare_GameLogic: id lookup through two manager services, then a notify.

struct CIdSource {                 // manager sub-object at +0x9c
    int GetId(int* out);
};

struct CKeyMap {                   // manager sub-object at +0xa0
    void* Find(int* key);
};

struct CNotifyTarget {             // payload at node +0x524
    void Notify();
};

struct CNode {
    char pad000[0x524];
    CNotifyTarget* m_pNotify;
};

struct CLogicMgr {
    char pad000[0x9c];
    CIdSource* m_pIdSource;
    CKeyMap* m_pKeyMap;
};

extern CLogicMgr* g_pLogicMgr;

int __stdcall Sub0049a780(int a, int b)
{
    int id;
    CIdSource* pIdSource = g_pLogicMgr->m_pIdSource;
    if (!pIdSource->GetId(&id))
        return -100;

    int key = id;
    CKeyMap* pKeyMap = g_pLogicMgr->m_pKeyMap;
    CNode* pNode = (CNode*)pKeyMap->Find(&key);
    if (!pNode)
        return 0;

    CNotifyTarget* pNotify = pNode->m_pNotify;
    if (pNotify)
        pNotify->Notify();

    return 0;
}
