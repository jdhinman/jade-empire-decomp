// Function: je_crt_00458420
// Address:  0x00458420 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:13:12.752Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458420
/*
 * Notes:
 * Trigger/trap activation handler for a creature entering or interacting with an object. It filters out null targets, creatures with state flags 0x9 or 0x8, and creatures with state flag 0x48 when m_n84 (+0x84) is zero. When triggered, it clears m_n70 (+0x70), invokes virtual slot +0x0c(0xff) on m_pSub48 (+0x48) followed by virtual slot +0x18 ("anim", 1.0f, 1, 0, -1.0f, 0) to play the visual/animation effect, then iterates all entries in the embedded list at +0x34, applying each entry's uint16_t ID (+0x00) and uint8_t parameter (+0x03) to the creature before clearing the list.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

struct CAnim {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18(const char* sz, float f1, int32_t a, int32_t b, float f2, int32_t c);
};

struct CSub48 {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CAnim* V0C(int32_t nVal);
};

struct CEntry {
    uint16_t m_w00;
    uint8_t m_b02;
    uint8_t m_b03;
};

struct CEntryList {
    char m_pad0[0x14];

    CEntry* GetFirst();
    CEntry* GetNext();
    void Clear();
};

struct CCreature {
    int32_t HasState(int32_t nState);
    void Apply(int32_t nA, int32_t nB, int32_t nC);
};

struct CTrigger {
    char m_pad0[0x34];
    CEntryList m_list34;
    CSub48* m_pSub48;
    char m_pad4C[0x70 - 0x4c];
    int32_t m_n70;
    char m_pad74[0x84 - 0x74];
    int32_t m_n84;

    void OnEnter(CCreature* pCreature);
};

void CTrigger::OnEnter(CCreature* pCreature) {
    if (pCreature == 0) {
        return;
    }
    if (pCreature->HasState(0x9) || pCreature->HasState(0x8)) {
        return;
    }
    if (pCreature->HasState(0x48) && m_n84 == 0) {
        return;
    }
    CExoString sUnused;
    m_n70 = 0;
    m_pSub48->V0C(0xff)->V18("anim", 1.0f, 1, 0, -1.0f, 0);
    CEntry* pEntry = m_list34.GetFirst();
    while (pEntry != 0) {
        int32_t nA = pEntry->m_w00;
        uint16_t wB = pEntry->m_b03;
        pCreature->Apply(nA, wB, 0);
        pEntry = m_list34.GetNext();
    }
    m_list34.Clear();
}
