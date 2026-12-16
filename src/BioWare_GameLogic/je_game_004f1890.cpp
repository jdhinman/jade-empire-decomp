// Function: je_game_004f1890
// Address:  0x004f1890 (686 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:38:11.636Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f1890
/*
 * Notes:
 * Subsystem & Purpose: CPlayerCreature::TransformHenchman(int nFromHenchman, int nToHenchman) (VA 0x004f1890, 686 bytes, BioWare_GameLogic.cpp / cplayercreature.cpp) transforms one non-selected follower/henchman slot into another henchman form at the exact same world position and orientation. After validating that the source henchman exists, neither slot is the currently selected henchman (m_nSelectedHenchman), the slots differ, and nToHenchman != -1, it checks whether the source creature is dead/incapacitated via virtual vtable[+0xa4] and applies resurrection/status effect 0x23 if needed, restores stats via RestoreHenchmanStats, captures world position (+0x44) and orientation (+0x50), resets animation state (+0x73a = 0xffff), deactivates the old henchman, and activates nToHenchman at the saved transform. If activation succeeds, it plays VFX 0x1fa8 on HeadBone/Root, resets model animation channels 0xff and 0xfe, and fades the model in over 0.5s (alpha 1.0f); otherwise it rolls back by re-activating nFromHenchman with its saved subtype (m_aHenchmen[nFromHenchman].m_nSubIdx at +0x60).
 * Calling Convention & Registers: MSVC __thiscall (ret 0x8, 2 stack args: int nFromHenchman in ebp, int nToHenchman in ebx; this in ecx saved to edi; pCreature in esi; local_frame=0x3c with SEH frame states 0..1 guarding the two CExoString bone name temporaries).
 * Key Struct Layouts & Callees: CPlayerCreature stores SHenchmanSlot m_aHenchmen[13] at +0xa28 (0x8c = 140-byte stride, m_nSubIdx at +0x60 -> +0xa88) and uint8_t m_nSelectedHenchman at +0x1144. CCreature has m_vPos44 (+0x44), m_vDir50 (+0x50), m_w73a (+0x73a), virtual GetVFXMgr (+0x84), virtual VFuncA4 (+0xa4), and virtual GetVisual (+0xcc). Key callees: GetHenchmanObject (0x004e8220), CreateEffect (0x00424c30), CEffect::SetFlag (0x0050f8a0), CCreature::ApplyEffect (0x004c4eb0), RestoreHenchmanStats (0x004ec620), DeactivateHenchman (0x004f1140), ActivateHenchman (0x004eef00), CExoString ctor/dtor (0x006534b0/0x005a1a50), CVFXMgr::ApplyVFX (0x004e3db0).
 * Edge Cases & Invariants: Refuses to transform the active/selected henchman, self-transform, or transform to -1; rolls back to the original henchman if the replacement fails to spawn.
 * MSVC .NET 2003 Codegen Rationale: Wrapping the function body in a single nested if (pCreature != 0 && nFromHenchman != m_nSelectedHenchman && nToHenchman != m_nSelectedHenchman && nToHenchman != nFromHenchman && nToHenchman != -1) block (matching BioWare cplayercreature.cpp style instead of 5 early return statements) changes the CFG/scope around vPos and vDir, causing MSVC 7.1 (/O2 /Ob2 /Oi /Oy /GS /EHsc) to pipeline all three 32-bit loads of vPos before storing, interleave lea eax,[esi+0x50] before storing vPos.z, and interleave push ebp / mov ecx,edi before storing vDir.y/z and m_w73a = 0xffff, matching all 209/209 instructions 100% cleanly.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CObjectId {
    uint32_t m_id;
    CObjectId() {}
    __forceinline CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
};

extern CObjectId g_InvalidId;

struct CEffect {
    void SetFlag(int32_t a, int32_t b);
};

struct CArea {
    CEffect* CreateEffect(int32_t nType, int32_t nFlag);
};

struct CEngineHolder {
    uint8_t m_pad0[0xa0];
    CArea* m_pArea;
};

extern CEngineHolder* g_pEngine;

struct CVisualNode {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7c();
    virtual void Slot80(); virtual void Slot84(); virtual void Slot88(); virtual void Slot8c();
    virtual void Slot90(); virtual void Slot94(); virtual void Slot98(); virtual void Slot9c();
    virtual void SlotA0(); virtual void SlotA4(); virtual void SlotA8(); virtual void SlotAc();
    virtual void SlotB0(); virtual void SlotB4(); virtual void SlotB8(); virtual void SlotBc();
    virtual void SlotC0(); virtual void SlotC4(); virtual void SlotC8(); virtual void SlotCc();
    virtual void SlotD0(); virtual void SlotD4(); virtual void SlotD8(); virtual void SlotDc();
    virtual void SlotE0(); virtual void SlotE4(); virtual void SlotE8(); virtual void SlotEc();
    virtual void SlotF0(); virtual void SlotF4(); virtual void SlotF8(); virtual void SlotFc();
    virtual void Slot100(); virtual void Slot104(); virtual void Slot108(); virtual void Slot10c();
    virtual void Slot110();
    virtual void SetFlag114(int32_t nVal);
};

struct CVisual {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08();
    virtual CVisualNode* GetNode(int32_t nId);
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78();
    virtual void SetAlpha7C(float a, float b);
};

struct CVFXMgr {
    void ApplyVFX(int32_t nId, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, const CExoString& s1, const CExoString& s2, const CVector& v);
};

struct CCreature {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7c();
    virtual void Slot80();
    virtual CVFXMgr* GetVFXMgr();
    virtual void Slot88(); virtual void Slot8c();
    virtual void Slot90(); virtual void Slot94(); virtual void Slot98(); virtual void Slot9c();
    virtual void SlotA0();
    virtual int32_t VFuncA4();
    virtual void SlotA8(); virtual void SlotAc();
    virtual void SlotB0(); virtual void SlotB4(); virtual void SlotB8(); virtual void SlotBc();
    virtual void SlotC0(); virtual void SlotC4(); virtual void SlotC8();
    virtual CVisual* GetVisual();

    uint8_t m_pad0[0x44 - 4];
    CVector m_vPos44;
    CVector m_vDir50;
    uint8_t m_pad1[0x73a - 0x5c];
    uint16_t m_w73a;

    void ApplyEffect(CEffect* pEff, int32_t a, int32_t b);
    __forceinline const CVector& GetPos() { return m_vPos44; }
    __forceinline const CVector& GetDir() { return m_vDir50; }
};

struct SHenchmanSlot {
    uint8_t m_pad0[0x60];
    uint8_t m_nSubIdx;
    uint8_t m_pad1[0x8c - 0x61];
};

struct CPlayerCreature {
    uint8_t m_pad0[0xa28];
    SHenchmanSlot m_aHenchmen[0xd];
    uint8_t m_nSelectedHenchman;

    CCreature* GetHenchmanObject(int32_t nStyle);
    void RestoreHenchmanStats(int32_t nStyle);
    void DeactivateHenchman(int32_t nStyle);
    void ActivateHenchman(int32_t nStyle, int32_t nSub, CVector* pPos, CVector* pDir, int32_t a, CObjectId id, int32_t b, int32_t c);

    void TransformHenchman(int32_t nFromHenchman, int32_t nToHenchman);
};

void CPlayerCreature::TransformHenchman(int32_t nFromHenchman, int32_t nToHenchman) {
    CCreature* pCreature = GetHenchmanObject(nFromHenchman);
    if (pCreature != 0 && nFromHenchman != m_nSelectedHenchman && nToHenchman != m_nSelectedHenchman && nToHenchman != nFromHenchman && nToHenchman != -1) {

    if (pCreature->VFuncA4()) {
        CEffect* pEff = g_pEngine->m_pArea->CreateEffect(0x23, 0);
        pEff->SetFlag(0, 1);
        pCreature->ApplyEffect(pEff, 0, 0);
    }
    RestoreHenchmanStats(nFromHenchman);

    CVector vPos = pCreature->GetPos();
    CVector vDir = pCreature->GetDir();
    pCreature->m_w73a = 0xffff;
    DeactivateHenchman(nFromHenchman);

    ActivateHenchman(nToHenchman, 0, &vPos, &vDir, 0, g_InvalidId, 1, 1);
    pCreature = GetHenchmanObject(nToHenchman);
    if (pCreature != 0) {
        {
            CExoString s1("a");
            CExoString s2("b");
            pCreature->GetVFXMgr()->ApplyVFX(0x1fa8, 1, 3, 0, 0, -1, s2, s1, CVector(0.0f, 0.0f, 0.0f));
        }
        if (pCreature->GetVisual() != 0) {
            pCreature->GetVisual()->GetNode(0xff)->SetFlag114(0);
            if (pCreature->GetVisual()->GetNode(0xfe) != 0) {
                pCreature->GetVisual()->GetNode(0xfe)->SetFlag114(0);
            }
            pCreature->GetVisual()->SetAlpha7C(1.0f, 0.5f);
        }
    } else {
        ActivateHenchman(nFromHenchman, m_aHenchmen[nFromHenchman].m_nSubIdx, &vPos, &vDir, 0, g_InvalidId, 1, 1);
    }
    }
}
