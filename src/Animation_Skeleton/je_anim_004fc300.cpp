// Function: je_anim_004fc300
// Address:  0x004fc300 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:40.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fc300
/*
 * Notes:
 * CCombatGroup::Check at 0x004FC300, thiscall, no stack args, plain ret. The only caller is the +0x1c pointer setter at 0x004FD800, which asks Check() before Notify when the last owner is cleared. Check loads the app manager, takes the client/server subobject at +0xa0, and calls GetPlayerCreature. If the player's dword at +0x12e4 is nonzero, HasHostilePair is invoked with 0; otherwise with 1, enabling the neutral-but-flagged hostility path documented on 0x004FBB60. Check returns 1 when HasHostilePair returns nonzero or when the group's own +0x1c field is nonzero; otherwise it returns 0. 0x004FD590 names +0x1c as a track/count field on the same family of objects. Modders changing player combat state at +0x12e4 change whether neutral pairs count as hostile for this teardown gate. The function assumes GetPlayerCreature returns a live object; there is no null check in the listing. Return value is strictly 0 or 1.
 */

struct CCreature {
    char m_pad[0x12e4];
    int m_nField12e4;
};

struct CClientExoApp {
    CCreature* GetPlayerCreature();
};

struct CAppManager {
    char m_pad[0xa0];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

struct CCombatGroup {
    char m_pad[0x1c];
    int m_nTrackCount;
    int HasHostilePair(int bCheckNeutral);
    int Check();
};

int CCombatGroup::Check()
{
    int bCheckNeutral = 1;
    CCreature* pPlayer = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
    if (pPlayer->m_nField12e4 != 0)
        bCheckNeutral = 0;
    if (HasHostilePair(bCheckNeutral) || m_nTrackCount)
        return 1;
    return 0;
}
