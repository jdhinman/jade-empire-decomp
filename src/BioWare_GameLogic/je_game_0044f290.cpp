// Function: je_game_0044f290
// Address:  0x0044f290 (1609 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:30:22.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044f290
/*
 * Notes:
 * Role & Subsystem: CConversation::SendEntry(CGameObject* pOwner, unsigned int nEntryIdx, int nArg3) in BioWare Aurora Engine dialogue runtime (cconversation.cpp). Advances a conversation to entry nEntryIdx, resolves participants, posts subtitles, orients actors, triggers body/facial animations, dispatches audio/text presentation, updates dialog timing, and executes entry scripts.
 * 
 * Key Offsets: CConversation (+0x04 m_nEntryCount, +0x08 m_pEntries [0x84 B], +0x2c m_nField2C [-1 ambient sentinel], +0x38 m_nCurrentEntry, +0x3c m_bField3C, +0x40 m_nField40, +0x50..+0x5c fields/IDs, +0x60 m_bOrientParticipants, +0x68 m_nField68); CConversationEntry (+0x00 speaker, +0x04 listener, +0x08 CExoLocString m_LocText, +0x20 m_nField20, +0x24/+0x30 scripts, +0x6c CExoString m_sField6C, +0x78 m_bField78, +0x7c/+0x80 anim list/count); CClientApp (+0xa0 m_pInternal, +0xeba0 m_pConvMgr).
 * 
 * Algorithm & Codegen (MSVC 7.1 /O2 /EHsc /GS):
 * Validates nEntryIdx and resolves speaker/listener (tail-merging all three LogError branches when object-ID locals align scratch register phase). Posts subtitles via inline g_pApp->GetInternal()->AddSubtitle(...) so m_pInternal loads into ebx after CExoLocString copy construction and before virtual GetSpeakerName(). Orients non-flagged creatures, plays default talk anim 0x14a when m_nAnimCount == 0 and role flag 0x40 is set, iterates m_pAnimList (remapping animId >= 1000 via -1000, using 0x30-byte CAnimParams with int padding to avoid /GS cookies, and updating facial anims), dispatches entry with float fDelay, applies timing via pOwner->SetDialogTiming, runs scripts, and returns pOwner->FinalizeDialog().
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    ~CExoString();

    CExoString& operator=(const CExoString& other);
};

struct CExoLocString {
    CExoString m_sText;     // +0x00..+0x0b
    int m_nStrRef;          // +0x0c
    int m_nField10;         // +0x10 (total size 0x14)

    CExoLocString(const CExoLocString& other);

    int HasText() const {
        return m_nStrRef != -1 || (m_sText.m_sString && m_sText.m_sString[0] != '\0');
    }
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CAnimTag {
    int m_nValue;

    CAnimTag(int v = 0) : m_nValue(v) {}
    ~CAnimTag() {}
};

struct CAnimParams {
    int m_nPad[11];
    int m_nField2C; // +0x2c (total size 0x30)

    CAnimParams(int nArg1, CAnimTag tag, int nArg3);
    ~CAnimParams();
};

struct CModelPart {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc3A();
    virtual void VFunc3B();
    virtual void VFunc3C();
    virtual void VFunc3D();
    virtual void VFunc3E();
    virtual void VFunc3F();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc4A();
    virtual void VFunc4B();
    virtual void VFunc4C();
    virtual void VFunc4D();
    virtual void VFunc4E();
    virtual void VFunc4F();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc5A();
    virtual void VFunc5B();
    virtual void VFunc5C();
    virtual void VFunc5D();
    virtual void VFunc5E();
    virtual void VFunc5F();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc6A();
    virtual void VFunc6B();
    virtual void VFunc6C();
    virtual void VFunc6D();
    virtual void VFunc6E();
    virtual void VFunc6F();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void VFunc75();
    virtual void VFunc76();
    virtual void VFunc77();
    virtual void VFunc78();
    virtual void VFunc79();
    virtual void VFunc7A();
    virtual void VFunc7B();
    virtual void VFunc7C();
    virtual void VFunc7D();
    virtual void VFunc7E();
    virtual void VFunc7F();
    virtual void VFunc80();
    virtual void VFunc81();
    virtual void VFunc82();
    virtual unsigned int GetFaceAnimId(); // +0x20c (0x83 * 4)
};

struct CModel {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CModelPart* GetPart(int nPartId); // +0x0c
};

struct CCreatureAnim {
    void PlayAnimation(unsigned short nAnimId, float fSpeed, int nFlags, int nArg4, CAnimParams* pParams);
    void SetFaceAnim(int nAnimId, int bBlend, int nArg3);
    int IsInCombatOrBusy();
};

struct CDialogHandler {
    void SetDialogTiming(float fDelay, unsigned int nSpeakerId);
    int FinalizeEntry();
};

struct CGameObject {
    unsigned char m_nFlags04;       // +0x04
    unsigned char m_pad05[0x03];
    unsigned int m_nObjectId;       // +0x08

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual CCreatureAnim* GetCreatureAnim(); // +0x18 (6 * 4)
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual int GetSpeakerName() const; // +0x48 (0x12 * 4)
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual CDialogHandler* GetDialogHandler(); // +0x7c (0x1f * 4)
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual int IsCreature(); // +0x94 (0x25 * 4)
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual CModel* GetModel(); // +0xcc (0x33 * 4)

    void OrientToward(unsigned int nTargetId);
    void SetDialogTiming(float fDelay, unsigned int nSpeakerId) {
        if (GetDialogHandler()) {
            GetDialogHandler()->SetDialogTiming(fDelay, nSpeakerId);
        }
    }
    int FinalizeDialog() {
        if (GetDialogHandler()) {
            return GetDialogHandler()->FinalizeEntry();
        }
        return 0;
    }
};

struct CConversationRoleInfo {
    unsigned char m_pad00[0x1c];
    unsigned char m_nRoleFlags;
};

struct CConversationManager {
    CConversationRoleInfo* FindParticipant(CGameObject* pObj);
};

struct CClientExoAppInternal {
    unsigned char m_pad00[0x204];
    int m_nField204;

    void AddSubtitle(int nSpeaker, CExoLocString locText, int* pOut);
    CGameObject* GetObjectById(unsigned int* pId);
};

struct CClientApp {
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal; // +0xa0
    CClientExoAppInternal* GetInternal() const { return m_pInternal; }
    unsigned char m_padA4[0xeafc];
    CConversationManager* m_pConvMgr;   // +0xeba0
};

extern CClientApp* g_pApp;

struct CConvAnimItem {
    int m_nParticipant;             // +0x00
    unsigned short m_nAnimId;       // +0x04
    unsigned short m_nFaceAnimId;   // +0x06
};

struct CConvScriptInfo {
    unsigned char m_pad00[0x0c];
};

struct CConversationEntry {
    int m_nSpeaker;                 // +0x00
    int m_nListener;                // +0x04
    CExoLocString m_LocText;        // +0x08..+0x1b
    int m_nField1C;                 // +0x1c
    int m_nField20;                 // +0x20
    CConvScriptInfo m_Script24;     // +0x24..+0x2f
    CConvScriptInfo m_Script30;     // +0x30..+0x3b
    unsigned char m_pad3C[0x30];
    CExoString m_sField6C;          // +0x6c..+0x77
    unsigned char m_bField78;       // +0x78
    unsigned char m_pad79[0x03];
    CConvAnimItem* m_pAnimList;     // +0x7c
    unsigned int m_nAnimCount;      // +0x80 (total size 0x84)
};

struct CConversation {
    unsigned int m_nField00;        // +0x00
    unsigned int m_nEntryCount;     // +0x04
    CConversationEntry* m_pEntries; // +0x08
    unsigned char m_pad0C[0x20];
    int m_nField2C;                 // +0x2c
    unsigned char m_pad30[0x08];
    unsigned int m_nCurrentEntry;   // +0x38
    unsigned char m_bField3C;       // +0x3c
    unsigned char m_pad3D[0x03];
    int m_nField40;                 // +0x40
    unsigned char m_pad44[0x0c];
    unsigned int m_nField50;        // +0x50
    int m_nField54;                 // +0x54
    unsigned int m_nSpeakerObjId;   // +0x58
    unsigned int m_nListenerObjId;  // +0x5c
    int m_bOrientParticipants;      // +0x60
    int m_nField64;                 // +0x64
    int m_nField68;                 // +0x68

    CGameObject* ResolveParticipant(CGameObject* pOwner, int nParticipant, int bRequired);
    void NotifyEntryText(unsigned int nSpeakerId, CExoLocString* pText, int nField40, unsigned char bField3C);
    void DispatchEntry(unsigned int nSpeakerId, CExoLocString* pText, int nField40, unsigned char bField3C,
        CExoString* pAnimName, int nArg3, int nField54, float* pOutDelay, int bFlag9, int bFlag10, int bFlag11);
    void RunEntryScript(CGameObject* pOwner, CConvScriptInfo* pScript);

    int SendEntry(CGameObject* pOwner, unsigned int nEntryIdx, int nArg3);
};

int CConversation::SendEntry(CGameObject* pOwner, unsigned int nEntryIdx, int nArg3) {
    CExoString sAnimName;

    if (nEntryIdx >= m_nEntryCount) {
        if (nEntryIdx != 0xffffffff) {
            g_pExoBase->m_pDebug->LogError(0x304, ".\\cconversation.cpp", "Bad conversation entry index");
        }
        return 0;
    }

    CGameObject* pSpeaker = ResolveParticipant(pOwner, m_pEntries[nEntryIdx].m_nSpeaker, 1);
    if (!pSpeaker) {
        g_pExoBase->m_pDebug->LogError(0x30c, ".\\cconversation.cpp", "Speaker not found during conversation");
        return 0;
    }
    unsigned int nSpkObjId = pSpeaker->m_nObjectId;
    m_nSpeakerObjId = nSpkObjId;

    CGameObject* pListener = ResolveParticipant(pOwner, m_pEntries[nEntryIdx].m_nListener, 1);
    if (!pListener) {
        g_pExoBase->m_pDebug->LogError(0x314, ".\\cconversation.cpp", "Listener not found during conversation");
        return 0;
    }
    unsigned int nLstObjId = pListener->m_nObjectId;
    m_nListenerObjId = nLstObjId;

    if (m_pEntries[nEntryIdx].m_LocText.HasText()) {
        g_pApp->GetInternal()->AddSubtitle(pSpeaker->GetSpeakerName(), m_pEntries[nEntryIdx].m_LocText, &m_nField68);
    }

    if (m_nField2C != -1) {
        unsigned int nId = pSpeaker->m_nObjectId;
        NotifyEntryText(nId, &m_pEntries[nEntryIdx].m_LocText, m_nField40, m_bField3C);
    }

    m_nCurrentEntry = nEntryIdx;
    if (m_bOrientParticipants) {
        if (!(pSpeaker->m_nFlags04 & 8) && pSpeaker->IsCreature()) {
            pSpeaker->OrientToward(m_nListenerObjId);
        }
        unsigned int nListenerId = m_nListenerObjId;
        CClientExoAppInternal* pAppInt1 = g_pApp->m_pInternal;
        pListener = pAppInt1->GetObjectById(&nListenerId);
        if (!(pListener->m_nFlags04 & 8) && pListener->IsCreature()) {
            pListener->OrientToward(m_nSpeakerObjId);
        }
    }

    if (m_pEntries[m_nCurrentEntry].m_nAnimCount == 0 &&
        pSpeaker->GetCreatureAnim() &&
        pSpeaker->IsCreature() &&
        !(pSpeaker->m_nFlags04 & 8)) {
        CConversationManager* pConvMgr = g_pApp->m_pConvMgr;
        if (!pConvMgr) {
            g_pExoBase->m_pDebug->Assert(0x354, ".\\cconversation.cpp", 0);
        }
        CConversationRoleInfo* pRole = pConvMgr->FindParticipant(pSpeaker);
        if (pRole && (pRole->m_nRoleFlags & 0x40)) {
            pSpeaker->GetCreatureAnim()->PlayAnimation(0x14a, 1.0f, 0x800, 0, 0);
        }
    }

    int bAllowSpeakerAnim = 1;
    for (unsigned int i = 0; i < m_pEntries[m_nCurrentEntry].m_nAnimCount; i++) {
        CGameObject* pActor = ResolveParticipant(pOwner, m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nParticipant, 0);
        if ((pActor != pSpeaker || bAllowSpeakerAnim) &&
            pActor &&
            pActor->GetCreatureAnim() &&
            pActor->IsCreature() &&
            !(pActor->m_nFlags04 & 8)) {
            if (!pActor->GetCreatureAnim()->IsInCombatOrBusy() ||
                pActor->m_nObjectId == pSpeaker->m_nObjectId ||
                pActor->m_nObjectId == pListener->m_nObjectId) {
                if (m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nAnimId != 0xffff) {
                    unsigned short nAnimId = m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nAnimId;
                    if (nAnimId >= 1000) {
                        nAnimId -= 1000;
                    }
                    CAnimParams animParams(0, 0, 3);
                    animParams.m_nField2C = 0x14a;
                    pActor->GetCreatureAnim()->PlayAnimation(nAnimId, 1.0f, 0x800, 0, &animParams);
                    pActor->GetCreatureAnim();
                    if (pActor == pSpeaker) {
                        bAllowSpeakerAnim = 0;
                    }
                }

                if (m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nFaceAnimId != 0xffff &&
                    pActor->GetModel() &&
                    m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nFaceAnimId != pActor->GetModel()->GetPart(0xff)->GetFaceAnimId()) {
                    if (m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nAnimId == 0xffff) {
                        pActor->GetCreatureAnim()->SetFaceAnim(m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nFaceAnimId, 1, 0);
                    } else {
                        pActor->GetCreatureAnim()->SetFaceAnim(m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nFaceAnimId, 0, 0);
                    }
                } else if (m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nFaceAnimId == 0xffff) {
                    if (m_pEntries[m_nCurrentEntry].m_pAnimList[i].m_nAnimId == 0xffff) {
                        pActor->GetCreatureAnim()->SetFaceAnim(0, 1, 0);
                    } else {
                        pActor->GetCreatureAnim()->SetFaceAnim(0, 0, 0);
                    }
                }
            }
        }
    }

    sAnimName = m_pEntries[nEntryIdx].m_sField6C;
    float fDelay;
    unsigned int nSpeakerId = pSpeaker->m_nObjectId;
    if (m_nField2C != -1) {
        m_nField50 = nSpeakerId;
        unsigned int nSpk2 = pSpeaker->m_nObjectId;
        DispatchEntry(nSpk2, &m_pEntries[nEntryIdx].m_LocText, m_nField40, m_bField3C,
            &sAnimName, nArg3, m_nField54, &fDelay, 0, m_pEntries[nEntryIdx].m_bField78, 1);
    } else {
        DispatchEntry(nSpeakerId, &m_pEntries[nEntryIdx].m_LocText, m_nField40, m_bField3C,
            &sAnimName, nArg3, m_nField54, &fDelay, 1, 1, 1);
    }

    CClientExoAppInternal* pAppInt2 = g_pApp->m_pInternal;
    if (pAppInt2->m_nField204 && m_nField2C != -1) {
        fDelay = 0.0f;
    }
    if (m_nField2C == -1 && m_pEntries[nEntryIdx].m_nField20 == 0) {
        fDelay = 0.0f;
    }

    pOwner->SetDialogTiming(fDelay, pSpeaker->m_nObjectId);

    if (m_nField2C != -1) {
        RunEntryScript(pOwner, &m_pEntries[m_nCurrentEntry].m_Script30);
    }
    RunEntryScript(pOwner, &m_pEntries[m_nCurrentEntry].m_Script24);

    return pOwner->FinalizeDialog();
}
