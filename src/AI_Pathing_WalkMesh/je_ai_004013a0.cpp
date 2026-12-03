// Function: je_ai_004013a0
// Address:  0x004013a0 (580 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:14:42.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004013a0
/*
 * Notes:
 * AIPathRecord::sub_004013a0 (AI_Pathing_WalkMesh.cpp, 580 bytes, __thiscall with 2 stack arguments `CResGFF* pGFF` and `CResStruct* pStruct`, `ret 0x8`) serializes an AI pathing/action record and its tagged variant payload into a BioWare GFF structure, always returning 1 (TRUE). Record layout (0x1c bytes): `+0x00`..`+0x0c` hold four optional DWORD metadata fields written in order `+0x00`, `+0x04`, `+0x0c`, `+0x08` when non-zero via `CResGFF::WriteFieldDWORD` (`je_res_00652600`); `+0x10` holds the record/action type discriminator (0..7), also written when non-zero; `+0x14`..`+0x1b` is an embedded `CParam` sub-object containing a 32-bit payload type tag (`+0x14`, values 0..6) and a payload pointer (`+0x18`). Edge cases: if the payload tag is 5 or 6, payload serialization is skipped immediately and the function returns 1. Otherwise, a jump table on `+0x10` dispatches cases 0..7: cases 0..4 validate the expected payload tag (2, 0, 3, 1, 4 respectively) and non-null pointer via inline `CParam` accessors, create a child `CResStruct` (pre-initialized to `0xFFFFFFFF`) with `CResGFF::AddStruct` (`je_res_00652490`), and serialize the payload (`je_game_005104d0`, `je_crt_00478ac0`, `je_crt_00456bd0`, `CResGFF::WriteFieldObj` / `je_res_00652760`, or `g_pApp->m_pSubSystem` at `+0x9c` via `je_res_00697470`). Cases 5..7 are no-ops, and out-of-range values (> 7) invoke the debug assert logger at `[g_pDebug+0x8]` with line `0x53a` (1338). ABI/codegen rationale: modeling `+0x14`..`+0x1b` as a nested `CParam` sub-object with inline typed getters matches MSVC .NET 2003 (`/O2 /Ob2 /Oy`) exactly: sub-object `this+0x14` addressing prevents GCSE from hoisting `+0x14` into `eax` across the switch, preserves `esi` for `this` (17 uses vs 15 for `pGFF` in `edi`), hoists `[esi+0x18]` into `esi` before `AddStruct`, and aligns the `eax`/`ecx`/`edx` scratch register rotation through the default case.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_id;
};

struct CResGFF {
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szFieldID);
    int32_t AddStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, const char* szFieldID, uint32_t nType);
    int32_t WriteFieldPayload(CResStruct* pStruct, void* pValue, const char* szFieldID);
};

struct CEventPayloadType2 {
    int32_t Save(CResGFF* pGFF, CResStruct* pStruct);
};

struct CEventPayloadType0 {
    int32_t Save(CResGFF* pGFF, CResStruct* pStruct);
};

struct CEventPayloadType3 {
    int32_t Save(CResGFF* pGFF, CResStruct* pStruct);
};

struct CEventSerializer {
    int32_t SavePayload(void* pPayload, CResGFF* pGFF, CResStruct* pStruct);
};

struct CAppManager {
    uint8_t pad_00[0x9c];
    CEventSerializer* m_pEventSerializer;
};

struct CDebugLogger {
    void LogError(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    uint8_t pad_00[0x8];
    CDebugLogger* m_pLogger;
};

extern CAppManager* g_pAppManager;
extern CDebugSystem* g_pDebugSystem;

class CServerAIEvent {
public:
    uint32_t m_nCalendarDay;
    uint32_t m_nTimeOfDay;
    uint32_t m_nCallerObjectId;
    uint32_t m_nObjectId;
    uint32_t m_nEventId;
    volatile uint32_t m_nEventDataType;
    void* m_pEventData;

    int32_t sub_004013a0(CResGFF* pGFF, CResStruct* pStruct);
};

int32_t CServerAIEvent::sub_004013a0(CResGFF* pGFF, CResStruct* pStruct) {
    CResStruct subStruct;
    subStruct.m_id = 0xFFFFFFFF;

    if (m_nCalendarDay != 0) {
        pGFF->WriteFieldDWORD(pStruct, m_nCalendarDay, "CalendarDay");
    }
    if (m_nTimeOfDay != 0) {
        pGFF->WriteFieldDWORD(pStruct, m_nTimeOfDay, "TimeOfDay");
    }
    if (m_nObjectId != 0) {
        pGFF->WriteFieldDWORD(pStruct, m_nObjectId, "ObjectId");
    }
    if (m_nCallerObjectId != 0) {
        pGFF->WriteFieldDWORD(pStruct, m_nCallerObjectId, "CallerObjectId");
    }
    if (m_nEventId != 0) {
        pGFF->WriteFieldDWORD(pStruct, m_nEventId, "EventId");
    }

    uint32_t nDataType = m_nEventDataType;
    if (nDataType == 5 || nDataType == 6) {
        return 1;
    }

    switch (m_nEventId) {
    case 0:
        if (m_nEventDataType == 2) {
            CEventPayloadType2* pData = static_cast<CEventPayloadType2*>(m_pEventData);
            if (pData != 0) {
                pGFF->AddStruct(&subStruct, pStruct, "EventData", 0);
                pData->Save(pGFF, &subStruct);
            }
        }
        break;
    case 1:
        if (m_nEventDataType == 0) {
            CEventPayloadType0* pData = static_cast<CEventPayloadType0*>(m_pEventData);
            if (pData != 0) {
                pGFF->AddStruct(&subStruct, pStruct, "EventData", 0);
                pData->Save(pGFF, &subStruct);
            }
        }
        break;
    case 2:
        if (m_nEventDataType == 3) {
            CEventPayloadType3* pData = static_cast<CEventPayloadType3*>(m_pEventData);
            if (pData != 0) {
                pGFF->AddStruct(&subStruct, pStruct, "EventData", 0);
                pData->Save(pGFF, &subStruct);
            }
        }
        break;
    case 3:
        if (m_nEventDataType == 1) {
            void* pData = m_pEventData;
            if (pData != 0) {
                pGFF->AddStruct(&subStruct, pStruct, "EventData", 0);
                pGFF->WriteFieldPayload(&subStruct, pData, "EventData");
            }
        }
        break;
    case 4:
        if (m_nEventDataType == 4) {
            void* pData = m_pEventData;
            if (pData != 0) {
                pGFF->AddStruct(&subStruct, pStruct, "EventData", 0);
                g_pAppManager->m_pEventSerializer->SavePayload(pData, pGFF, &subStruct);
            }
        }
        break;
    case 5:
    case 6:
    case 7:
        break;
    default:
        g_pDebugSystem->m_pLogger->LogError(0x53a, "AI_Pathing_WalkMesh.cpp", "Invalid event ID");
        break;
    }

    return 1;
}
