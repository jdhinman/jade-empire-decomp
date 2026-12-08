// Function: je_game_0049a720
// Address:  0x0049a720 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:04:48.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a720
/*
 * Notes:
 * Sub0049a720 is a small sentinel-returning helper from the BioWare game-logic translation unit (96 bytes, local frame 0x8, ret 0x8 so two dead stack arguments). Behaviour: it asks the id producer (global manager +0x9c, method je_crt_00694ca0) for the current id; that method writes the id through its int* argument and returns 0 when the subsystem has nothing queued, in which case this helper returns -100 (0xffffff9c) as a failure sentinel. On success the id is copied into a second stack slot (a by-value key copy, which is why the target emits lea edx,[esp+4] before the store) and handed to the keyed map at manager +0xa0 (je_game_004611b0). The map returns a node pointer or zero; zero means silently return 0. A non-zero node carries a notification target pointer at +0x524, and when that pointer is set the helper calls its parameterless method (je_game_00450340) and still returns 0. Register mapping: EAX carries the manager global and later every callee result, ECX is the __thiscall receiver of all three calls, EDX only materialises the address of the stack arguments. The two zero returns and the final fall-through share one epilogue, which is why the -100 path is the only inline exit. For a port: model the manager as a struct padded to 0x9c, document the +0xa0 map and the +0x524 notify slot, and keep the -100 sentinel because callers almost certainly treat any negative result as 'no id available'.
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

int __stdcall Sub0049a720(int a, int b)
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
