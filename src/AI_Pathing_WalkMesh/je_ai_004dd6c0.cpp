// Function: je_ai_004dd6c0
// Address:  0x004dd6c0 (1157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:48:35.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004dd6c0
/*
 * Notes:
 * Role: CNWSObject::LoadActions deserializes an object's queued action list from a GFF save structure in the Aurora AI/pathing subsystem.
 * 
 * Parameters & layout: __thiscall taking (CResGFF* pGFF, CResStruct* pStruct). Uses a 0xb4-byte SEH-protected stack frame holding CResStruct/CResList handles, CScriptLocation* pLoc, and a local CNWSObjectActionNode (0x6c B: m_nActionId +0x00, m_pParamTypes[12] +0x04, m_pParams[12] +0x34, m_nGroupActionId +0x64, m_nNumParams +0x66, m_bInterruptable +0x68).
 * 
 * Algorithm: Reads the "QueuedActions" list and iterates each element. For each action, reads "Id", "GroupId", "Num Parameters", and "Inturruptable". When m_nNumParams > 0, reads "ParameterList" and decodes each parameter by "ParameterType" via a 5-case jump table (1=int32, 2=float, 3=CExoString, 4=CObjectId, 5=CScriptLocation via CVirtualMachine::LoadLocation), queues the action through the 26-argument AddAction call, then frees scalar parameter allocations (types 1/2/4) while nulling ownership-transferred pointers (types 3/5) before ~CNWSObjectActionNode runs.
 * 
 * Codegen: Defining __declspec(noinline) ~CNWSObjectActionNode in the same TU lets MSVC 7.1 (/O2 /G7) prove &node does not escape to globals, keeping node.m_nNumParams enregistered in bp across calls and reloading it only after node.m_pParams[j] = 0.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocationTag;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int32_t m_nId;
    int32_t m_nExtra;
    CResList() : m_nId(-1), m_nExtra(-1) {}
};

struct CResGFF {
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szField);
    uint32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pOut, CResList* pList, uint32_t nIdx);
    int32_t GetStructFromStruct(CResStruct* pOut, CResStruct* pStruct, const char* szField);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
    uint16_t ReadFieldWORD(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint16_t nDef);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint8_t nDef);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, float fDef);
    uint32_t ReadFieldDWORD(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint32_t nDef);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoString& sDef);
};

extern uint32_t g_InvalidObjectId;

struct CObjectId {
    uint32_t m_id;
    CObjectId() : m_id(g_InvalidObjectId) {}
};

struct CScriptLocation {};

struct CVirtualMachine {
    void LoadLocation(CScriptLocation** ppOut, CResGFF* pGFF, CResStruct* pStruct);
};

struct CAppManager {
    uint8_t m_padBase[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

struct CNWSObjectActionNode {
    int32_t m_nActionId;
    int32_t m_pParamTypes[12];
    void* m_pParams[12];
    uint16_t m_nGroupActionId;
    uint16_t m_nNumParams;
    int32_t m_bInterruptable;

    CNWSObjectActionNode() {
        for (int32_t i = 0; i < 12; ++i) {
            m_pParamTypes[i] = 0;
            m_pParams[i] = 0;
        }
        m_nNumParams = 0;
    }
    __declspec(noinline) ~CNWSObjectActionNode();
};

__declspec(noinline) CNWSObjectActionNode::~CNWSObjectActionNode()
{
    for (uint32_t i = 0; i < m_nNumParams; ++i) {
        if (m_pParams[i]) {
            if (m_pParamTypes[i] == 4) {
                delete (CExoString*)m_pParams[i];
            } else {
                delete (int32_t*)m_pParams[i];
            }
        }
    }
}

struct CNWSObject {
    void AddAction(
        int32_t nActionId, uint16_t nGroupActionId,
        int32_t t0, void* p0, int32_t t1, void* p1, int32_t t2, void* p2,
        int32_t t3, void* p3, int32_t t4, void* p4, int32_t t5, void* p5,
        int32_t t6, void* p6, int32_t t7, void* p7, int32_t t8, void* p8,
        int32_t e0, int32_t e1, int32_t e2, int32_t e3, int32_t e4, int32_t e5
    );
    void LoadActions(CResGFF* pGFF, CResStruct* pStruct);
};

void CNWSObject::LoadActions(CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct actionStruct;
    CResStruct paramStruct;
    CResStruct locStruct;
    CResList actionList;
    CResList paramList;
    CScriptLocation* pLoc = 0;

    if (pGFF->GetList(&actionList, pStruct, "QueuedActions")) {
        for (uint32_t i = 0; i < pGFF->GetListCount(&actionList); ++i) {
            if (pGFF->GetListElement(&actionStruct, &actionList, i)) {
                CNWSObjectActionNode node;
                int32_t bSuccess;
                node.m_nActionId = pGFF->ReadFieldINT(&actionStruct, "Id", bSuccess, 0);
                node.m_nGroupActionId = pGFF->ReadFieldWORD(&actionStruct, "GroupId", bSuccess, 0);
                node.m_nNumParams = pGFF->ReadFieldWORD(&actionStruct, "Num Parameters", bSuccess, 0);
                node.m_bInterruptable = pGFF->ReadFieldBYTE(&actionStruct, "Inturruptable", bSuccess, 0);

                if (node.m_nNumParams > 0) {
                    pGFF->GetList(&paramList, &actionStruct, "ParameterList");
                    for (uint32_t j = 0; j < node.m_nNumParams; ++j) {
                        pGFF->GetListElement(&paramStruct, &paramList, j);
                        int32_t nType = pGFF->ReadFieldINT(&paramStruct, "ParameterType", bSuccess, 0);
                        node.m_pParamTypes[j] = nType;
                        switch (nType) {
                            case 1: {
                                int32_t* pVal = new int32_t;
                                *pVal = pGFF->ReadFieldINT(&paramStruct, "ParameterValue", bSuccess, 0);
                                node.m_pParams[j] = pVal;
                                break;
                            }
                            case 2: {
                                float* pVal = new float;
                                *pVal = pGFF->ReadFieldFLOAT(&paramStruct, "ParameterValue", bSuccess, 0.0f);
                                node.m_pParams[j] = pVal;
                                break;
                            }
                            case 3: {
                                CExoString* pVal = new CExoString();
                                *pVal = pGFF->ReadFieldCExoString(&paramStruct, "ParameterValue", bSuccess, "");
                                node.m_pParams[j] = pVal;
                                break;
                            }
                            case 4: {
                                CObjectId* pVal = new CObjectId();
                                pVal->m_id = pGFF->ReadFieldDWORD(&paramStruct, "ParameterValue", bSuccess, 0);
                                node.m_pParams[j] = pVal;
                                break;
                            }
                            case 5: {
                                bSuccess = pGFF->GetStructFromStruct(&locStruct, &paramStruct, "ParameterValue");
                                CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
                                pVM->LoadLocation(&pLoc, pGFF, &locStruct);
                                node.m_pParams[j] = pLoc;
                                break;
                            }
                        }
                    }

                    AddAction(
                        node.m_nActionId, node.m_nGroupActionId,
                        node.m_pParamTypes[0], node.m_pParams[0],
                        node.m_pParamTypes[1], node.m_pParams[1],
                        node.m_pParamTypes[2], node.m_pParams[2],
                        node.m_pParamTypes[3], node.m_pParams[3],
                        node.m_pParamTypes[4], node.m_pParams[4],
                        node.m_pParamTypes[5], node.m_pParams[5],
                        node.m_pParamTypes[6], node.m_pParams[6],
                        node.m_pParamTypes[7], node.m_pParams[7],
                        node.m_pParamTypes[8], node.m_pParams[8],
                        0, 0, 0, 0, 0, 0
                    );

                    for (uint32_t j = 0; j < node.m_nNumParams; ++j) {
                        switch (node.m_pParamTypes[j]) {
                            case 1:
                            case 2:
                            case 4:
                                delete (int32_t*)node.m_pParams[j];
                                break;
                            case 3:
                            case 5:
                                node.m_pParams[j] = 0;
                                break;
                        }
                    }
                }
            }
        }
    }
}
