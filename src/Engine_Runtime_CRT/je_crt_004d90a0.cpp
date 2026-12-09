// Function: je_crt_004d90a0
// Address:  0x004d90a0 (712 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:26:38.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d90a0
/*
 * Notes:
 * Subsystem & Role:
 * `CNWSObject::SaveActionQueue` (`Engine_Runtime_CRT.cpp`) serializes a BioWare Aurora Engine game object's queued action linked list (`QueuedActions`) and each action's typed parameter array (`ParameterList`) into a GFF resource structure for savegames.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CNWSObject*`): holds `CExoLinkedList<CNWSObjectActionNode> m_lQueuedActions` at offset `+0x14`.
 * - `pRes` (`CResGFF*`): destination GFF writer.
 * - `pStruct` (`CResStruct*`): parent GFF structure receiving `"QueuedActions"`.
 * - `CNWSObjectActionNode`: `unsigned long m_nActionId` (`+0x00`), `unsigned long m_aParamTypes[12]` (`+0x04`), 12-entry 4-byte parameter value union `m_aParamValues[12]` (`+0x34`), `unsigned short m_nGroupId` (`+0x64`), `unsigned short m_nNumParameters` (`+0x66`), and `unsigned char m_bInterruptable` (`+0x68`).
 * - `CAppManager` (`g_pAppManager`): exposes `CVirtualMachine* m_pVM` at `+0x9c`.
 * 
 * Algorithm & Side Effects:
 * Adds the `"QueuedActions"` list via `pRes->AddList` and traverses `m_lQueuedActions` from `GetHeadPos()` using `GetAtPos` and `GetNext`. For each action node, creates a list element (`type=0`) and writes non-zero `"Id"`, `"GroupId"`, `"Num Parameters"`, and `"Inturruptable"` fields using 4-argument default-skipping `WriteField*` helpers. When `m_nNumParameters > 0`, creates `"ParameterList"` and iterates `i = 0 .. m_nNumParameters - 1`, writing `"ParameterType"` and dispatching `"ParameterValue"` via a 5-case `switch`: `1`=INT, `2`=FLOAT, `4`=CExoString (skipping `""`), `3`=DWORD/ObjectID, and `5`=child struct + `g_pAppManager->m_pVM->SaveScriptSituation`.
 * 
 * Codegen Notes:
 * MSVC 7.1 emits a 5-entry direct jump table in source case order `(1, 2, 4, 3, 5)`, inlines all six 4-argument `WriteField*` default-skipping wrappers (generating SEH state `0` around the temporary `CExoString("")` in case 4), and reuses the `pRes` and `pStruct` stack parameter slots for the inner loop index and case-2 float comparison spill.
 */

// CNWSObject::SaveActionQueue - BioWare Aurora Engine Object Queued Actions GFF Serialization

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(const char* szStr);
    ~CExoString();
    int operator==(const CExoString& rOther) const;
};

struct CResStruct {
    unsigned long m_nStructIndex;
    CResStruct() : m_nStructIndex(0xffffffff) {}
};

struct CResList {
    unsigned long m_nListIndex;
    unsigned long m_nFieldIndex;
    CResList() : m_nListIndex(0xffffffff), m_nFieldIndex(0xffffffff) {}
};

class CResGFF {
public:
    void AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    void AddListElement(CResStruct* pStruct, CResList* pList, unsigned long nType);
    void AddStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, const char* szLabel, unsigned long nType);

    void WriteFieldBYTE(CResStruct* pStruct, unsigned char nVal, const char* szLabel);
    void WriteFieldWORD(CResStruct* pStruct, unsigned short nVal, const char* szLabel);
    void WriteFieldDWORD(CResStruct* pStruct, unsigned long nVal, const char* szLabel);
    void WriteFieldINT(CResStruct* pStruct, int nVal, const char* szLabel);
    void WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szLabel);
    void WriteFieldCExoString(CResStruct* pStruct, const CExoString& sVal, const char* szLabel);

    void WriteFieldBYTE(CResStruct* pStruct, unsigned char nVal, const char* szLabel, unsigned char nDefault) {
        if (nVal != nDefault) {
            WriteFieldBYTE(pStruct, nVal, szLabel);
        }
    }
    void WriteFieldWORD(CResStruct* pStruct, unsigned short nVal, const char* szLabel, unsigned short nDefault) {
        if (nVal != nDefault) {
            WriteFieldWORD(pStruct, nVal, szLabel);
        }
    }
    void WriteFieldDWORD(CResStruct* pStruct, unsigned long nVal, const char* szLabel, unsigned long nDefault) {
        if (nVal != nDefault) {
            WriteFieldDWORD(pStruct, nVal, szLabel);
        }
    }
    void WriteFieldINT(CResStruct* pStruct, int nVal, const char* szLabel, int nDefault) {
        if (nVal != nDefault) {
            WriteFieldINT(pStruct, nVal, szLabel);
        }
    }
    void WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szLabel, float fDefault) {
        if (fVal != fDefault) {
            WriteFieldFLOAT(pStruct, fVal, szLabel);
        }
    }
    void WriteFieldCExoString(CResStruct* pStruct, const CExoString& sVal, const char* szLabel, const CExoString& sDefault) {
        if (!(sVal == sDefault)) {
            WriteFieldCExoString(pStruct, sVal, szLabel);
        }
    }
};

class CVirtualMachine {
public:
    void SaveScriptSituation(void* pScript, CResGFF* pRes, CResStruct* pStruct);
};

class CAppManager {
public:
    unsigned char m_nPad00[0x9c];
    CVirtualMachine* m_pVM; // +0x9c
};

extern CAppManager* g_pAppManager;

struct CNWSObjectActionNode {
    unsigned long m_nActionId;          // +0x00
    unsigned long m_aParamTypes[12];    // +0x04
    union {
        int m_nVal;
        float m_fVal;
        unsigned long m_oidVal;
        CExoString* m_psVal;
        void* m_pScript;
    } m_aParamValues[12];               // +0x34
    unsigned short m_nGroupId;          // +0x64
    unsigned short m_nNumParameters;    // +0x66
    unsigned char m_bInterruptable;     // +0x68
};

struct CExoLinkedListNode;

template <class T>
class CExoLinkedList {
public:
    CExoLinkedListNode* m_pHead;

    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    T* GetAtPos(CExoLinkedListNode* pPos);
    void GetNext(CExoLinkedListNode*& pPos);
};

class CNWSObject {
public:
    unsigned char m_nPad00[0x14];
    CExoLinkedList<CNWSObjectActionNode> m_lQueuedActions; // +0x14

    void SaveActionQueue(CResGFF* pRes, CResStruct* pStruct);
};

void CNWSObject::SaveActionQueue(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct cActionStruct;
    CResStruct cParamStruct;
    CResStruct cScriptStruct;
    CResList cActionList;
    CResList cParamList;

    pRes->AddList(&cActionList, pStruct, "QueuedActions");

    CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();
    while (pPos != 0) {
        CNWSObjectActionNode* pNode = m_lQueuedActions.GetAtPos(pPos);
        pRes->AddListElement(&cActionStruct, &cActionList, 0);
        pRes->WriteFieldDWORD(&cActionStruct, pNode->m_nActionId, "Id", 0);
        pRes->WriteFieldDWORD(&cActionStruct, pNode->m_nGroupId, "GroupId", 0);
        pRes->WriteFieldWORD(&cActionStruct, pNode->m_nNumParameters, "Num Parameters", 0);
        pRes->WriteFieldBYTE(&cActionStruct, pNode->m_bInterruptable, "Inturruptable", 0);

        if (pNode->m_nNumParameters > 0) {
            pRes->AddList(&cParamList, &cActionStruct, "ParameterList");
            for (unsigned long i = 0; i < pNode->m_nNumParameters; i++) {
                pRes->AddListElement(&cParamStruct, &cParamList, 0);
                pRes->WriteFieldDWORD(&cParamStruct, pNode->m_aParamTypes[i], "ParameterType", 0);
                switch (pNode->m_aParamTypes[i]) {
                case 1:
                    pRes->WriteFieldINT(&cParamStruct, pNode->m_aParamValues[i].m_nVal, "ParameterValue", 0);
                    break;
                case 2:
                    pRes->WriteFieldFLOAT(&cParamStruct, pNode->m_aParamValues[i].m_fVal, "ParameterValue", 0.0f);
                    break;
                case 4:
                    pRes->WriteFieldCExoString(&cParamStruct, *pNode->m_aParamValues[i].m_psVal, "ParameterValue", "");
                    break;
                case 3:
                    pRes->WriteFieldDWORD(&cParamStruct, pNode->m_aParamValues[i].m_oidVal, "ParameterValue", 0);
                    break;
                case 5:
                    pRes->AddStruct(&cScriptStruct, &cParamStruct, "ParameterValue", 0);
                    g_pAppManager->m_pVM->SaveScriptSituation(pNode->m_aParamValues[i].m_pScript, pRes, &cScriptStruct);
                    break;
                }
            }
        }

        m_lQueuedActions.GetNext(pPos);
    }
}
