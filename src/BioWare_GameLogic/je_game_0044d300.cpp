// Function: je_game_0044d300
// Address:  0x0044d300 (3982 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:19:02.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044d300
/*
 * Notes:
 * Loads a complete conversation dialogue tree (.dlg GFF resource) in CConversation::LoadConversation(CResGFF* pRes, int bLoadReplies) (cconversation.cpp, BioWare_GameLogic subsystem).
 * 
 * Key Struct Layout:
 * - CConversation: +0x04 m_nNumEntries, +0x08 CConversationEntry* m_pEntries (0x84B stride), +0x0c m_nNumReplies, +0x10 CConversationReply* m_pReplies (0x2cB stride), +0x14 m_nNumStarting, +0x18 CConversationLink* m_pStarting (0x18B stride), +0x1c CResRef m_resEndConversation, +0x48 CConversationTag* m_pTags (0x10B stride), +0x4c m_nNumTags.
 * - CConversationEntry (0x84B): +0x00 m_nSpeakerIndex (-1), +0x04 m_nListenerIndex (-2), +0x08 CExoLocString m_sText (20B), +0x1c/+0x20 m_pReplies/m_nNumReplies, +0x24..+0x77 script/camera/voiceover CExoStrings, +0x78 m_bSkippable, +0x7c/+0x80 CConversationAnim* (8B: index, animation, emotion).
 * - CConversationLink (0x18B): +0x00 CExoString m_sActive, +0x0c m_bReverseCond, +0x10 m_nDesignerNumber, +0x14 m_nIndex.
 * 
 * Algorithm & Modding Hooks:
 * Reads root "EndConversation" ResRef, loads uppercased "TagList", reads "ReplyList" count, then allocates and populates "EntryList" (speaker/listener indices, localized "Text" with m_nFlag cleared, script/camera defaults "camscrentdef"/"camscrrepdef", "VoiceOver", "Skippable", optional "RepliesList" links when bLoadReplies!=0 with bounds check against m_nNumReplies logging line 0x120, and "AnimationList"). When bLoadReplies!=0, allocates and loads "ReplyList" ("Text", "Script", "Animation" default 0xFFFF, "Emotion", and "EntriesList" validated at line 0x15a); otherwise clears m_nNumReplies. Finally loads "StartingList" (validated at line 0x174) and returns 1. Modders editing .dlg files can customize default camera scripts ("camscrentdef"/"camscrrepdef"), skippable flags, or conditional link evaluation here.
 */

struct CExoDebug {
    void Warning(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_pad0[2];
    CExoDebug* m_pDebug; // 0x08
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString& operator=(const char* sz);
    CExoString MakeUpperCase() const;
};

struct CResRef {
    int m_resRef[4];

    CResRef(const char* sz);
    CResRef operator=(const CResRef& rhs);
    const char* GetResRefStr() const;
};

struct CExoLocString {
    CExoString m_sString;   // 0x00..0x0b
    int m_nStrRef;          // 0x0c
    int m_nFlag;            // 0x10

    CExoLocString() : m_nStrRef(-1), m_nFlag(1) {}
    ~CExoLocString() {}

    CExoLocString& operator=(const CExoLocString& rhs) {
        m_nStrRef = rhs.m_nStrRef;
        m_sString = rhs.m_sString;
        m_nFlag = rhs.m_nFlag;
        return *this;
    }

    void SetFlag(int nFlag) { m_nFlag = nFlag; }
};

struct CResStruct {
    int m_nIndex;
    CResStruct() : m_nIndex(-1) {}
};

struct CResList {
    int m_nIndex;
    int m_nCount;
    CResList() : m_nIndex(-1), m_nCount(-1) {}
};

struct CResGFF {
    int GetTopLevelStruct(CResStruct* pStruct);
    int GetList(CResList* pList, CResStruct* pStruct, const char* szName);
    unsigned long GetListCount(CResList* pList);
    int GetListElement(CResStruct* pStruct, CResList* pList, unsigned long nIndex);

    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szName, int& bSuccess, const CResRef& defaultVal);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szName, int& bSuccess, const CExoString& defaultVal);
    CExoLocString ReadFieldCExoLocString(CResStruct* pStruct, const char* szName, int& bSuccess, const CExoLocString& defaultVal);
    int ReadFieldINT(CResStruct* pStruct, const char* szName, int& bSuccess, int defaultVal);
    unsigned long ReadFieldDWORD(CResStruct* pStruct, const char* szName, int& bSuccess, unsigned long defaultVal);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* szName, int& bSuccess, unsigned char defaultVal);
    unsigned short ReadFieldWORD(CResStruct* pStruct, const char* szName, int& bSuccess, unsigned short defaultVal);
};

struct CConversationTag {
    CExoString m_sTag;      // 0x00..0x0b
    int m_nUnk;             // 0x0c (total 0x10)

    CConversationTag();
    ~CConversationTag();
};

struct CConversationLink {
    CExoString m_sActive;       // 0x00..0x0b
    int m_bReverseCond;         // 0x0c
    int m_nDesignerNumber;      // 0x10
    unsigned long m_nIndex;     // 0x14 (total 0x18)

    CConversationLink();
    ~CConversationLink();
};

struct CConversationAnim {
    int m_nIndex;               // 0x00
    unsigned short m_nAnimation;// 0x04
    unsigned short m_nEmotion;  // 0x06 (total 0x08)

    CConversationAnim() : m_nIndex(-1), m_nAnimation(0) {}
};

struct CConversationEntry {
    int m_nSpeakerIndex;            // 0x00
    int m_nListenerIndex;           // 0x04
    CExoLocString m_sText;          // 0x08..0x1b
    CConversationLink* m_pReplies;  // 0x1c
    unsigned long m_nNumReplies;    // 0x20
    CExoString m_sScriptEntry;      // 0x24..0x2f
    CExoString m_sScriptCamEntry;   // 0x30..0x3b
    CExoString m_sCameraEntry;      // 0x3c..0x47
    CExoString m_sScript;           // 0x48..0x53
    CExoString m_sScriptCamReplies; // 0x54..0x5f
    CExoString m_sCameraReplies;    // 0x60..0x6b
    CExoString m_sVoiceOver;        // 0x6c..0x77
    unsigned char m_bSkippable;     // 0x78
    unsigned char m_pad0[3];        // 0x79..0x7b
    CConversationAnim* m_pAnims;    // 0x7c
    unsigned long m_nNumAnims;      // 0x80 (total 0x84)

    CConversationEntry();
    ~CConversationEntry();
};

struct CConversationReply {
    CExoLocString m_sText;          // 0x00..0x13
    CConversationLink* m_pEntries;  // 0x14
    unsigned long m_nNumEntries;    // 0x18
    CExoString m_sScript;           // 0x1c..0x27
    unsigned short m_nAnimation;    // 0x28
    unsigned short m_nEmotion;      // 0x2a (total 0x2c)

    CConversationReply();
    ~CConversationReply();
};

struct CConversation {
    int m_pad0;                         // 0x00
    unsigned long m_nNumEntries;        // 0x04
    CConversationEntry* m_pEntries;     // 0x08
    unsigned long m_nNumReplies;        // 0x0c
    CConversationReply* m_pReplies;     // 0x10
    unsigned long m_nNumStarting;       // 0x14
    CConversationLink* m_pStarting;     // 0x18
    CResRef m_resEndConversation;       // 0x1c..0x2b
    int m_pad1[7];                      // 0x2c..0x47
    CConversationTag* m_pTags;          // 0x48
    unsigned long m_nNumTags;           // 0x4c

    int LoadConversation(CResGFF* pRes, int bLoadReplies);
};

int CConversation::LoadConversation(CResGFF* pRes, int bLoadReplies) {
    int bSuccess;
    unsigned long i;
    unsigned long j;
    CResStruct rootStruct;
    CResStruct elemStruct;
    CResStruct subElemStruct;
    CResList outerList;
    CResList innerList;

    pRes->GetTopLevelStruct(&rootStruct);

    m_resEndConversation = pRes->ReadFieldCResRef(&rootStruct, "EndConversation", bSuccess, "");

    pRes->GetList(&outerList, &rootStruct, "TagList");
    m_nNumTags = pRes->GetListCount(&outerList);
    if (m_nNumTags) {
        m_pTags = new CConversationTag[m_nNumTags];
    }
    for (i = 0; i < m_nNumTags; i++) {
        pRes->GetListElement(&elemStruct, &outerList, i);
        m_pTags[i].m_sTag = pRes->ReadFieldCExoString(&elemStruct, "Tag", bSuccess, "").MakeUpperCase();
    }

    pRes->GetList(&outerList, &rootStruct, "ReplyList");
    m_nNumReplies = pRes->GetListCount(&outerList);

    pRes->GetList(&outerList, &rootStruct, "EntryList");
    m_nNumEntries = pRes->GetListCount(&outerList);
    m_pEntries = new CConversationEntry[m_nNumEntries];

    for (i = 0; i < m_nNumEntries; i++) {
        pRes->GetListElement(&elemStruct, &outerList, i);
        m_pEntries[i].m_nSpeakerIndex = pRes->ReadFieldINT(&elemStruct, "SpeakerIndex", bSuccess, -1);
        m_pEntries[i].m_nListenerIndex = pRes->ReadFieldINT(&elemStruct, "ListenerIndex", bSuccess, -2);
        m_pEntries[i].m_sText = pRes->ReadFieldCExoLocString(&elemStruct, "Text", bSuccess, CExoLocString());
        m_pEntries[i].m_sText.SetFlag(0);
        m_pEntries[i].m_sScriptEntry = pRes->ReadFieldCResRef(&elemStruct, "ScriptEntry", bSuccess, "").GetResRefStr();
        m_pEntries[i].m_sScriptCamEntry = pRes->ReadFieldCResRef(&elemStruct, "ScriptCamEntry", bSuccess, "camscrentdef").GetResRefStr();
        m_pEntries[i].m_sCameraEntry = pRes->ReadFieldCExoString(&elemStruct, "CameraEntry", bSuccess, "").MakeUpperCase();
        m_pEntries[i].m_sScript = pRes->ReadFieldCResRef(&elemStruct, "Script", bSuccess, "").GetResRefStr();
        m_pEntries[i].m_sScriptCamReplies = pRes->ReadFieldCResRef(&elemStruct, "ScriptCamReplies", bSuccess, "camscrrepdef").GetResRefStr();
        m_pEntries[i].m_sCameraReplies = pRes->ReadFieldCExoString(&elemStruct, "CameraReplies", bSuccess, "").MakeUpperCase();
        m_pEntries[i].m_sVoiceOver = pRes->ReadFieldCExoString(&elemStruct, "VoiceOver", bSuccess, "");
        m_pEntries[i].m_bSkippable = pRes->ReadFieldBYTE(&elemStruct, "Skippable", bSuccess, 1);

        pRes->GetList(&innerList, &elemStruct, "RepliesList");
        m_pEntries[i].m_nNumReplies = pRes->GetListCount(&innerList);
        if (bLoadReplies) {
            if (m_pEntries[i].m_nNumReplies) {
                m_pEntries[i].m_pReplies = new CConversationLink[m_pEntries[i].m_nNumReplies];
            }
            for (j = 0; j < m_pEntries[i].m_nNumReplies; j++) {
                pRes->GetListElement(&subElemStruct, &innerList, j);
                m_pEntries[i].m_pReplies[j].m_sActive = pRes->ReadFieldCResRef(&subElemStruct, "Active", bSuccess, "").GetResRefStr();
                m_pEntries[i].m_pReplies[j].m_bReverseCond = (pRes->ReadFieldBYTE(&subElemStruct, "ReverseCond", bSuccess, 0) != 0);
                m_pEntries[i].m_pReplies[j].m_nDesignerNumber = pRes->ReadFieldINT(&subElemStruct, "DesignerNumber", bSuccess, 0);
                m_pEntries[i].m_pReplies[j].m_nIndex = pRes->ReadFieldDWORD(&subElemStruct, "Index", bSuccess, 0);
                if (m_pEntries[i].m_pReplies[j].m_nIndex > m_nNumReplies) {
                    g_pExoBase->m_pDebug->Warning(0x120, ".\\cconversation.cpp", "Bad conversation reply index in file");
                }
            }
        }

        pRes->GetList(&innerList, &elemStruct, "AnimationList");
        m_pEntries[i].m_nNumAnims = pRes->GetListCount(&innerList);
        if (m_pEntries[i].m_nNumAnims) {
            m_pEntries[i].m_pAnims = new CConversationAnim[m_pEntries[i].m_nNumAnims];
        }
        for (j = 0; j < m_pEntries[i].m_nNumAnims; j++) {
            pRes->GetListElement(&subElemStruct, &innerList, j);
            m_pEntries[i].m_pAnims[j].m_nIndex = pRes->ReadFieldINT(&subElemStruct, "Index", bSuccess, 0x7fffffff);
            m_pEntries[i].m_pAnims[j].m_nAnimation = pRes->ReadFieldWORD(&subElemStruct, "Animation", bSuccess, 0);
            m_pEntries[i].m_pAnims[j].m_nEmotion = pRes->ReadFieldWORD(&subElemStruct, "Emotion", bSuccess, 0);
        }
    }

    if (bLoadReplies) {
        pRes->GetList(&outerList, &rootStruct, "ReplyList");
        m_pReplies = new CConversationReply[m_nNumReplies];
        for (i = 0; i < m_nNumReplies; i++) {
            pRes->GetListElement(&elemStruct, &outerList, i);
            m_pReplies[i].m_sText = pRes->ReadFieldCExoLocString(&elemStruct, "Text", bSuccess, CExoLocString());
            m_pReplies[i].m_sText.SetFlag(0);
            m_pReplies[i].m_sScript = pRes->ReadFieldCResRef(&elemStruct, "Script", bSuccess, "").GetResRefStr();
            m_pReplies[i].m_nAnimation = pRes->ReadFieldWORD(&elemStruct, "Animation", bSuccess, 0xffff);
            m_pReplies[i].m_nEmotion = pRes->ReadFieldWORD(&elemStruct, "Emotion", bSuccess, 0);

            pRes->GetList(&innerList, &elemStruct, "EntriesList");
            m_pReplies[i].m_nNumEntries = pRes->GetListCount(&innerList);
            if (m_pReplies[i].m_nNumEntries) {
                m_pReplies[i].m_pEntries = new CConversationLink[m_pReplies[i].m_nNumEntries];
            }
            for (j = 0; j < m_pReplies[i].m_nNumEntries; j++) {
                pRes->GetListElement(&subElemStruct, &innerList, j);
                m_pReplies[i].m_pEntries[j].m_sActive = pRes->ReadFieldCResRef(&subElemStruct, "Active", bSuccess, "").GetResRefStr();
                m_pReplies[i].m_pEntries[j].m_bReverseCond = (pRes->ReadFieldBYTE(&subElemStruct, "ReverseCond", bSuccess, 0) != 0);
                m_pReplies[i].m_pEntries[j].m_nDesignerNumber = pRes->ReadFieldINT(&subElemStruct, "DesignerNumber", bSuccess, 0);
                m_pReplies[i].m_pEntries[j].m_nIndex = pRes->ReadFieldDWORD(&subElemStruct, "Index", bSuccess, 0);
                if (m_pReplies[i].m_pEntries[j].m_nIndex > m_nNumEntries) {
                    g_pExoBase->m_pDebug->Warning(0x15a, ".\\cconversation.cpp", "Bad conversation entry index in file");
                }
            }
        }
    } else {
        m_nNumReplies = 0;
    }

    pRes->GetList(&innerList, &rootStruct, "StartingList");
    m_nNumStarting = pRes->GetListCount(&innerList);
    if (m_nNumStarting == 0) {
        m_pStarting = 0;
    } else {
        m_pStarting = new CConversationLink[m_nNumStarting];
    }
    for (i = 0; i < m_nNumStarting; i++) {
        pRes->GetListElement(&subElemStruct, &innerList, i);
        m_pStarting[i].m_sActive = pRes->ReadFieldCResRef(&subElemStruct, "Active", bSuccess, "").GetResRefStr();
        m_pStarting[i].m_bReverseCond = (pRes->ReadFieldBYTE(&subElemStruct, "ReverseCond", bSuccess, 0) != 0);
        m_pStarting[i].m_nDesignerNumber = pRes->ReadFieldINT(&subElemStruct, "DesignerNumber", bSuccess, 0);
        m_pStarting[i].m_nIndex = pRes->ReadFieldDWORD(&subElemStruct, "Index", bSuccess, 0);
        if (m_pStarting[i].m_nIndex > m_nNumEntries) {
            g_pExoBase->m_pDebug->Warning(0x174, ".\\cconversation.cpp", "Bad conversation entry index in file");
        }
    }

    return 1;
}
