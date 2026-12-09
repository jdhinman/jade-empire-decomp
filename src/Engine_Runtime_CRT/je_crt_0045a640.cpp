// Function: je_crt_0045a640
// Address:  0x0045a640 (1428 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:30:03.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a640
/*
 * Notes:
 * Subsystem & Role: CQuestManager::SaveQuest serializes one quest entry from the journal manager into a BioWare Aurora GFF struct for save-game persistence.
 * 
 * Parameters & Key Offsets:
 * - this (CQuestManager*): holds CExoArrayList<CQuest*> m_aQuests at +0x10 (count +0x10, capacity +0x14, elements +0x18).
 * - pStruct (CResStruct*), pRes (CResGFF*), nQuestIndex (int): destination GFF struct, GFF writer, and quest index.
 * - CQuest: m_lsQuestName (+0x00, 20 B), m_lsQuestDescription (+0x14, 20 B), m_refQuestResRef (+0x28, 16 B), flags bitfield (+0x38: bit 0 QuestType, bit 1 Active, bit 2 Complete, bit 4 Updated), m_nTimeLo (+0x40), m_nTimeHi (+0x44), m_aTasks (+0x48), m_aTaskGroups (+0x54).
 * - CQuestTask: four CExoLocStrings (+0x00 Name, +0x14 Summary, +0x28 Pre, +0x3c Post), m_nIdentifier (+0x54, short), m_nTaskIndex (+0x56, signed char), m_nNextTaskGroup (+0x58, signed char), bitfield (+0x59: Complete, NotifyActive, NotifyComplete).
 * - CQuestTaskGroup: m_refOnComplete (+0x00), m_nIdentifier (+0x14, short), bitfield (+0x16: bit 1 Active, bit 2 ANDGroup), m_aTaskIndices (+0x18).
 * 
 * Algorithm & Invariants: Validates 0 <= nQuestIndex < m_aQuests.m_nNum and non-null pStruct/pRes (returns 0 otherwise). Writes QuestType unconditionally, skips default-valued fields via inline 4-arg CResGFF::WriteField* helpers (QuestActive requires Active && !Complete), then populates TaskList and TaskGroupList (with nested TaskIndexList). Returns 1.
 * 
 * Codegen Details: MSVC 7.1 (/O2 /Ob2) calls the inline 4-arg WriteFieldCExoLocString/WriteFieldCResRef helpers out-of-line at top level and inlines them inside loops. Implicit "" to const CResRef& conversion prevents forwarding the constructor's eax return value, preserving exact scratch-register phase; 6 SEH unwind states match the 6 CExoLocString temporaries.
 */

// CQuestManager::SaveQuest - BioWare Aurora Engine Quest GFF Serialization

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    ~CExoString();
};

class CExoLocString {
public:
    CExoString m_sString;
    int m_nID;
    int m_bHasLoaded;

    CExoLocString() : m_sString(), m_nID(-1), m_bHasLoaded(1) {}
    int operator==(const CExoLocString& rOther) const;
};

class CResRef {
public:
    char m_resRef[16];

    CResRef(const char* szName);
    int operator==(const CResRef& rOther) const;
};

class CResStruct {
public:
    int m_nID;

    CResStruct() : m_nID(-1) {}
};

class CResList {
public:
    int m_nField00;
    int m_nField04;

    CResList() : m_nField00(-1), m_nField04(-1) {}
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex);
};

class CResGFF {
public:
    int AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    int AddListElement(CResStruct* pStruct, CResList* pList, unsigned long nStructID);

    int WriteFieldDWORD(CResStruct* pStruct, unsigned long nValue, const char* szLabel);
    int WriteFieldINT(CResStruct* pStruct, int nValue, const char* szLabel);
    int WriteFieldCResRef(CResStruct* pStruct, const CResRef& rValue, const char* szLabel);
    int WriteFieldCExoLocString(CResStruct* pStruct, const CExoLocString& rValue, const char* szLabel);

    int WriteFieldDWORD(CResStruct* pStruct, unsigned long nValue, const char* szLabel, unsigned long nDefault) {
        if (nValue == nDefault)
            return 1;
        return WriteFieldDWORD(pStruct, nValue, szLabel);
    }

    int WriteFieldINT(CResStruct* pStruct, int nValue, const char* szLabel, int nDefault) {
        if (nValue == nDefault)
            return 1;
        return WriteFieldINT(pStruct, nValue, szLabel);
    }

    int WriteFieldCResRef(CResStruct* pStruct, const CResRef& rValue, const char* szLabel, const CResRef& rDefault) {
        if (rValue == rDefault)
            return 1;
        return WriteFieldCResRef(pStruct, rValue, szLabel);
    }

    int WriteFieldCExoLocString(CResStruct* pStruct, const CExoLocString& rValue, const char* szLabel, const CExoLocString& rDefault) {
        if (rValue == rDefault)
            return 1;
        return WriteFieldCExoLocString(pStruct, rValue, szLabel);
    }
};

class CQuestTask {
public:
    CExoLocString m_lsTaskName;
    CExoLocString m_lsTaskSummary;
    CExoLocString m_lsQuestSummaryPre;
    CExoLocString m_lsQuestSummaryPost;
    int m_nField50;
    short m_nIdentifier;
    signed char m_nTaskIndex;
    unsigned char m_nPad57;
    signed char m_nNextTaskGroup;
    unsigned char m_bComplete : 1;
    unsigned char m_bNotifyActive : 1;
    unsigned char m_bNotifyComplete : 1;
};

class CQuestTaskGroup {
public:
    CResRef m_refOnComplete;
    int m_nField10;
    short m_nIdentifier;
    unsigned char m_bBit0 : 1;
    unsigned char m_bActive : 1;
    unsigned char m_bANDGroup : 1;
    unsigned char m_nPad17;
    CExoArrayList<int> m_aTaskIndices;
};

class CQuest {
public:
    CExoLocString m_lsQuestName;
    CExoLocString m_lsQuestDescription;
    CResRef m_refQuestResRef;
    unsigned char m_bQuestType : 1;
    unsigned char m_bActive : 1;
    unsigned char m_bComplete : 1;
    unsigned char m_bBit3 : 1;
    unsigned char m_bUpdated : 1;
    unsigned char m_nPad39[7];
    unsigned long m_nTimeLo;
    unsigned long m_nTimeHi;
    CExoArrayList<CQuestTask*> m_aTasks;
    CExoArrayList<CQuestTaskGroup*> m_aTaskGroups;

    CQuestTask* GetTask(int nIndex);
    CQuestTaskGroup* GetTaskGroup(int nIndex);
    CQuestTask* GetTaskInGroup(int nGroupIndex, int nTaskIndex);
};

class CQuestManager {
public:
    unsigned char m_nPad00[0x10];
    CExoArrayList<CQuest*> m_aQuests;

    int SaveQuest(CResStruct* pStruct, CResGFF* pRes, int nQuestIndex);
};

int CQuestManager::SaveQuest(CResStruct* pStruct, CResGFF* pRes, int nQuestIndex) {
    if (nQuestIndex < 0 || nQuestIndex >= m_aQuests.m_nNum)
        return 0;

    if (!pStruct || !pRes)
        return 0;

    CResStruct sTaskStruct;
    CResStruct sTaskGroupStruct;
    CResList sTaskGroupList;
    CResList sTaskList;
    CResList sTaskIndexList;

    CQuest* pQuest = m_aQuests[nQuestIndex];

    pRes->WriteFieldINT(pStruct, pQuest->m_bQuestType, "QuestType");
    pRes->WriteFieldCExoLocString(pStruct, pQuest->m_lsQuestName, "QuestName", CExoLocString());
    pRes->WriteFieldCExoLocString(pStruct, pQuest->m_lsQuestDescription, "QuestDescription", CExoLocString());
    pRes->WriteFieldCResRef(pStruct, pQuest->m_refQuestResRef, "QuestResRef", "");
    pRes->WriteFieldINT(pStruct, pQuest->m_bActive && !pQuest->m_bComplete, "QuestActive", 0);
    pRes->WriteFieldINT(pStruct, pQuest->m_bComplete, "QuestComplete", 0);
    pRes->WriteFieldDWORD(pStruct, pQuest->m_nTimeHi, "TimeHi", 0);
    pRes->WriteFieldDWORD(pStruct, pQuest->m_nTimeLo, "TimeLo", 0);
    pRes->WriteFieldINT(pStruct, pQuest->m_bUpdated, "QuestUpdated", 0);

    pRes->AddList(&sTaskList, pStruct, "TaskList");
    int nNumTasks = pQuest->m_aTasks.m_nNum;
    for (int i = 0; i < nNumTasks; i++) {
        CQuestTask* pTask = pQuest->GetTask(i);
        pRes->AddListElement(&sTaskStruct, &sTaskList, 0);
        pRes->WriteFieldCExoLocString(&sTaskStruct, pTask->m_lsTaskName, "TaskName", CExoLocString());
        pRes->WriteFieldCExoLocString(&sTaskStruct, pTask->m_lsTaskSummary, "TaskSummary", CExoLocString());
        pRes->WriteFieldCExoLocString(&sTaskStruct, pTask->m_lsQuestSummaryPost, "QuestSummaryPost", CExoLocString());
        pRes->WriteFieldCExoLocString(&sTaskStruct, pTask->m_lsQuestSummaryPre, "QuestSummaryPre", CExoLocString());
        pRes->WriteFieldINT(&sTaskStruct, pTask->m_bComplete, "Complete", 0);
        pRes->WriteFieldINT(&sTaskStruct, pTask->m_nNextTaskGroup, "NextTaskGroup", 0);
        pRes->WriteFieldINT(&sTaskStruct, pTask->m_nIdentifier, "Identifier", 0);
        pRes->WriteFieldINT(&sTaskStruct, pTask->m_bNotifyActive, "NotifyActive", 0);
        pRes->WriteFieldINT(&sTaskStruct, pTask->m_bNotifyComplete, "NotifyComplete", 0);
    }

    pRes->AddList(&sTaskGroupList, pStruct, "TaskGroupList");
    int nNumGroups = pQuest->m_aTaskGroups.m_nNum;
    for (int i = 0; i < nNumGroups; i++) {
        pRes->AddListElement(&sTaskGroupStruct, &sTaskGroupList, 0);
        pRes->AddList(&sTaskIndexList, &sTaskGroupStruct, "TaskIndexList");

        int nNumGroupTasks = pQuest->GetTaskGroup(i)->m_aTaskIndices.m_nNum;
        for (int j = 0; j < nNumGroupTasks; j++) {
            pRes->AddListElement(&sTaskStruct, &sTaskIndexList, 0);
            pRes->WriteFieldINT(&sTaskStruct, pQuest->GetTaskInGroup(i, j)->m_nTaskIndex, "Task", 0);
        }

        pRes->WriteFieldINT(&sTaskGroupStruct, pQuest->GetTaskGroup(i)->m_bActive, "Active", 0);
        pRes->WriteFieldINT(&sTaskGroupStruct, pQuest->GetTaskGroup(i)->m_bANDGroup, "ANDGroup", 0);
        pRes->WriteFieldCResRef(&sTaskGroupStruct, pQuest->GetTaskGroup(i)->m_refOnComplete, "OnComplete", "");
        pRes->WriteFieldINT(&sTaskGroupStruct, pQuest->GetTaskGroup(i)->m_nIdentifier, "Identifier", 0);
    }

    return 1;
}
