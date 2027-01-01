// Function: je_anim_004fd830
// Address:  0x004fd830 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:35.506Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fd830
/*
 * Notes:
 * CCombatAuxController::SetActive at 0x004FD830, thiscall with one int argument, ret 4. RemoveFromArea and several per-frame updates call it with 0 to deactivate auxiliary combat state. The controller stores a signed member count at +0x00 and a flag/context dword at +0x0c. For each index it asks GetMember(index, bActive); a null member is skipped. A live member supplies a slot pointer at +0x1b8, and that slot is invoked with the address of the controller's +0x0c field, so callees can read or write the shared flag. Modders changing aux-controller layout must keep count at 0, the forwarded flag at +0x0c, and the member slot at +0x1b8. Passing a different bActive value is forwarded unchanged into GetMember, so activation and deactivation share this walk. Empty controllers with count <= 0 return immediately without touching members. The function has no return value.
 */

struct CSlot {
    void Apply(void* pFlag);
};

struct CMember {
    char m_pad[0x1b8];
    CSlot* m_pSlot;
};

struct CCombatAux {
    int m_nCount;
    char m_pad[8];
    int m_nFlag;
    CMember* GetMember(int i, int bActive);
    void SetActive(int bActive);
};

void CCombatAux::SetActive(int bActive)
{
    for (int i = 0; i < m_nCount; ++i) {
        CMember* p = GetMember(i, bActive);
        if (p != 0)
            p->m_pSlot->Apply(&m_nFlag);
    }
}
