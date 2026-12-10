// Function: je_ai_00425cd0
// Address:  0x00425cd0 (294 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:22:53.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425cd0
/*
 * Notes:
 * CServerExoAppInternal::EndSpeakerAnimation (0x00425CD0, 294 bytes, AI_Pathing_WalkMesh.cpp) cleans up dialogue speech audio, animation, and combat stance state for the currently tracked speaker object and resets the speaker object ID to INVALID_OBJECT_ID (0xFFFFFFFF).
 * 
 * Parameters & Key Offsets:
 * - this (CServerExoAppInternal*, ecx -> edi): server application internal state; +0x324 m_nSpeakerObjectId (uint32_t).
 * - nAnimId (int32_t, [esp+4]): post-speech animation identifier passed to CNWSCreature::PlayActionAnim (0x004B72A0).
 * - Callees: GetGameObject (0x00461950), CObjectAudioController::StopVoice (0x00676460 at animState+0xAC), CNWSCreature::HasCondition (0x004B81F0), ClearSpeechState (0x004B81B0), SetCombatStance (0x004B8550, reading m_nDefaultStance at +0x730), CNWSObject::GetDialogState (0x004186E0), CAuroraString::Equals (0x006538E0 on m_sTag at +0x20).
 * 
 * Algorithm & Side Effects:
 * 1. Looks up the current speaker via GetGameObject(&nObjId) and, if both the object and its animation state (vtable +0x7C) exist, calls StopVoice(1).
 * 2. If AsCreature() (vtable +0x18) is non-null, checks HasCondition(9) and HasCondition(8); if neither condition is set, plays nAnimId at speed 1.0f with zero flags.
 * 3. Always calls ClearSpeechState(). When unblocked, restores combat stance: Wild Flower ("j00h_wflower") with dialog state -1 receives stance 0, while all other creatures receive m_nDefaultStance (+0x730).
 * 4. Resets m_nSpeakerObjectId to 0xFFFFFFFF along every exit path.
 * 
 * Codegen Details:
 * - MSVC 7.1 shrink-wraps ebx inside the AsCreature() branch to hold bBlocked (and later -1 for the dialog state comparison and speaker ID reset) and tail-duplicates the final m_nSpeakerObjectId = 0xFFFFFFFF epilogue across the three return blocks.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CAuroraString {
public:
    int32_t Equals(const char* szOther);
};

class CObjectAudioController {
public:
    int32_t m_nState;
    void StopVoice(int32_t bImmediate);
};

class CObjectAnimState {
public:
    unsigned char m_pad00[0xAC];
    CObjectAudioController m_audio;
};

class CNWSCreature {
public:
    unsigned char m_pad00[0x730];
    int32_t m_nDefaultStance;

    int32_t HasCondition(int32_t nCondId);
    void PlayActionAnim(int32_t nAnimId, float fSpeed, int32_t nArg3, int32_t nArg4, int32_t nArg5);
    void ClearSpeechState();
    void SetCombatStance(int32_t nStance, int32_t nArg2, int32_t nArg3);
};

class CNWSObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CObjectAnimState* GetAnimState();

    unsigned char m_pad04[0x1C];
    CAuroraString m_sTag;

    int32_t GetDialogState();
};

class CServerExoAppInternal {
public:
    unsigned char m_pad00[0x324];
    uint32_t m_nSpeakerObjectId;

    CNWSObject* GetGameObject(uint32_t* pObjId);
    void EndSpeakerAnimation(int32_t nAnimId);
};

void CServerExoAppInternal::EndSpeakerAnimation(int32_t nAnimId) {
    uint32_t nObjId = m_nSpeakerObjectId;
    CNWSObject* pObj = GetGameObject(&nObjId);
    if (pObj && pObj->GetAnimState()) {
        CObjectAnimState* pAnim = pObj->GetAnimState();
        pAnim->m_audio.StopVoice(1);
        if (pObj->AsCreature()) {
            CNWSCreature* pCreature = pObj->AsCreature();
            int32_t bBlocked = (pCreature->HasCondition(9) || pCreature->HasCondition(8));
            if (!bBlocked) {
                pObj->AsCreature()->PlayActionAnim(nAnimId, 1.0f, 0, 0, 0);
            }
            pObj->AsCreature()->ClearSpeechState();
            if (!bBlocked) {
                if (pObj->GetDialogState() == -1 && pObj->m_sTag.Equals("j00h_wflower")) {
                    pObj->AsCreature()->SetCombatStance(0, 0, 0);
                } else {
                    int32_t nStance = pObj->AsCreature()->m_nDefaultStance;
                    pObj->AsCreature()->SetCombatStance(nStance, 0, 0);
                }
            }
        }
    }
    m_nSpeakerObjectId = 0xFFFFFFFF;
}
