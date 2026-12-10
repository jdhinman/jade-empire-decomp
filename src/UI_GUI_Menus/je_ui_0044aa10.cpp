// Function: je_ui_0044aa10
// Address:  0x0044aa10 (828 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:45:46.556Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044aa10
/*
 * Notes:
 * Subsystem & Role:
 * CCombatLogHelper::LogEvent (0x0044aa10, 828 bytes) formats and emits a structured comma-separated diagnostic/telemetry log entry driven by 2DA table 0x52 (82) in BioWare's Aurora engine for Jade Empire: Special Edition.
 * 
 * Parameters & Key Structures:
 * - int32_t nEventRow ([esp+0x5c]): Row index into 2DA table 0x52 used to query the event "Tag" string and "TimeStamp" integer flag.
 * - const CExoString& sParam1..sParam4 ([esp+0x60..0x6c]): Four optional string payload fields appended to the formatted line when non-empty.
 * - CExoString (12 bytes): char* m_sString (+0x00), uint32_t m_nBufferLength (+0x04), int32_t m_nReserved (+0x08).
 * - C2DAManager (global g_p2DAManager at 0x76c928): holds C2DATableList* m_pTables (+0x00); GetTable(0x52) retrieves the C2DA* table for GetStringEntry and GetIntEntry.
 * - CExoBase (global g_pExoBase at 0x76c588): holds CExoDebug* m_pDebug (+0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs local CExoString sMessage and sTag, then queries 2DA table 0x52 row nEventRow column "Tag" into sTag.
 * 2. If sTag is non-empty (m_sString != NULL && m_sString[0] != '\0'), initializes sMessage to sTag + ", ".
 * 3. Conditionally appends sParam1 (without leading comma) and then ", " + sParam2, ", " + sParam3, ", " + sParam4 whenever each parameter is non-empty.
 * 4. Reads integer column "TimeStamp" (defaulting to 0) from 2DA table 0x52 row nEventRow.
 * 5. Dispatches the formatted C-string sMessage.CStr() to g_pExoBase->m_pDebug->WriteToLog (branching on nTimeStamp > 0, where release build debug-log variants converge onto the same CExoDebug variadic __cdecl log function).
 * 
 * Edge Cases & Codegen Details:
 * - Uses a 16-state MSVC 7.1 C++ EH frame (sub esp, 0x40, try states 0..15) covering sMessage, sTag, column name temporaries, and chained CExoString::operator+ return temporaries across three reused 12-byte stack slots ([esp+0x28], [esp+0x34], [esp+0x40]).
 * - Binding C2DATableList* pTables = g_p2DAManager->m_pTables inside the scoped column-lookup blocks hoists mov ecx, [reg] before argument pushes at both 2DA calls and aligns the x86 scratch-register round-robin phase (eax/ecx/edx) across all five string-concatenation blocks to an exact 228/228 byte match.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nReserved;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
    const char* CStr() const;

    int32_t IsEmpty() const {
        return m_sString == 0 || m_sString[0] == '\0';
    }
};

struct C2DA {
    int32_t GetStringEntry(int32_t nRow, const CExoString& sCol, CExoString* pOut);
    int32_t GetIntEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DATableList {
    C2DA* GetTable(int32_t nTableId);
};

struct C2DAManager {
    C2DATableList* m_pTables;
};

extern C2DAManager* g_p2DAManager;

struct CExoDebug {
    void __cdecl WriteToLog(const char* szFmt, ...);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class CCombatLogHelper {
public:
    void LogEvent(
        int32_t nEventRow,
        const CExoString& sParam1,
        const CExoString& sParam2,
        const CExoString& sParam3,
        const CExoString& sParam4
    );
};

void CCombatLogHelper::LogEvent(
    int32_t nEventRow,
    const CExoString& sParam1,
    const CExoString& sParam2,
    const CExoString& sParam3,
    const CExoString& sParam4
) {
    CExoString sMessage;
    CExoString sTag;

    {
        CExoString sCol("Tag");
        C2DATableList* pTables = g_p2DAManager->m_pTables;
        pTables->GetTable(0x52)->GetStringEntry(nEventRow, sCol, &sTag);
    }
    if (!sTag.IsEmpty()) {
        sMessage = sTag + ", ";
    }
    if (!sParam1.IsEmpty()) {
        sMessage = sMessage + sParam1;
    }
    if (!sParam2.IsEmpty()) {
        sMessage = sMessage + ", " + sParam2;
    }
    if (!sParam3.IsEmpty()) {
        sMessage = sMessage + ", " + sParam3;
    }
    if (!sParam4.IsEmpty()) {
        sMessage = sMessage + ", " + sParam4;
    }

    int32_t nTimeStamp = 0;
    {
        CExoString sCol("TimeStamp");
        C2DATableList* pTables = g_p2DAManager->m_pTables;
        pTables->GetTable(0x52)->GetIntEntry(nEventRow, sCol, &nTimeStamp);
    }

    CExoDebug* pDebug;
    if (nTimeStamp > 0) {
        pDebug = g_pExoBase->m_pDebug;
    } else {
        pDebug = g_pExoBase->m_pDebug;
    }
    pDebug->WriteToLog(sMessage.CStr());
}
