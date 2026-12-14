// Function: je_game_00474e60
// Address:  0x00474e60 (264 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:28.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474e60
/*
 * Notes:
 * CHexGridParser::GetHexGridCosts parses a sequence of nCount byte cost tokens from a text buffer [pCurr, pEnd), skipping whitespace between tokens, storing parsed costs into pOutCosts if non-null, and reporting buffer underrun diagnostics when input ends prematurely.
 * 
 * Subsystem & Parameters:
 * - Part of the hex-grid pathfinding parser subsystem (CHexGridParser, originally in hexgridparser.cpp, __thiscall, cleans 0x10 bytes via ret 0x10).
 * - Parameters: char* pCurr, char* pEnd, unsigned char* pOutCosts (may be null to skip/validate), int nCount.
 * - Returns the updated buffer pointer pCurr on success, (char*)-1 if all nCount tokens were parsed and pCurr reached pEnd, or NULL on buffer underrun.
 * 
 * Key Helpers & Diagnostics:
 * - Calls CHexGridParser::ParseCostToken(pCurr, pEnd, &nBytesRead) (0x474E00) for each token.
 * - Logs errors via g_pErrorSystem->m_pReporter->Report (0x5A3290) at lines 0xE4 (228) and 0xEA (234) of .\hexgridparser.cpp on underrun.
 * 
 * Algorithm & Edge Cases:
 * - Skips leading whitespace ('\t', ' ', '\n', '\r', '\0'); note the original operator-precedence quirk where pCurr < pEnd only guards '\t'.
 * - Loops up to nCount times while pCurr < pEnd, parsing each byte cost and advancing pCurr by nBytesRead plus trailing whitespace.
 * - If i != nCount or the initial buffer was already exhausted, zeroes pCurr, logs a buffer underrun error, and returns NULL.
 * 
 * Compiler Codegen Notes:
 * - Setting pCurr = 0 before calling Report() and returning pCurr reproduces MSVC 7.1's exact xor esi, esi / call Report / mov eax, esi sequence and shared tail return across all 103 instructions.
 */

class CErrorReporter {
public:
    void Report(int nLine, const char* szFile, const char* szMessage);
};

struct CErrorSystem {
    unsigned char m_pad00[0x8];
    CErrorReporter* m_pReporter;
};

extern CErrorSystem* g_pErrorSystem;

class CHexGridParser {
public:
    unsigned char ParseCostToken(char* pCurr, char* pEnd, int* pBytesRead);
    char* GetHexGridCosts(char* pCurr, char* pEnd, unsigned char* pOutCosts, int nCount);
};

char* CHexGridParser::GetHexGridCosts(char* pCurr, char* pEnd, unsigned char* pOutCosts, int nCount)
{
    while (pCurr < pEnd && *pCurr == '\t' || *pCurr == ' ' || *pCurr == '\n' || *pCurr == '\r' || *pCurr == '\0')
    {
        ++pCurr;
    }

    if (pCurr < pEnd)
    {
        int i = 0;
        int nBytesRead = 0;
        while (i < nCount && pCurr < pEnd)
        {
            if (pOutCosts != 0)
            {
                pOutCosts[i] = ParseCostToken(pCurr, pEnd, &nBytesRead);
            }
            else
            {
                ParseCostToken(pCurr, pEnd, &nBytesRead);
            }
            ++i;
            pCurr += nBytesRead;
            while (pCurr < pEnd && *pCurr == '\t' || *pCurr == ' ' || *pCurr == '\n' || *pCurr == '\r' || *pCurr == '\0')
            {
                ++pCurr;
            }
        }

        if (i == nCount)
        {
            if (pCurr >= pEnd)
            {
                return (char*)-1;
            }
        }
        else
        {
            pCurr = 0;
            g_pErrorSystem->m_pReporter->Report(0xE4, ".\\hexgridparser.cpp", "CHexGridParser::GetHexGridCosts(): Buffer underrun");
        }
    }
    else
    {
        pCurr = 0;
        g_pErrorSystem->m_pReporter->Report(0xEA, ".\\hexgridparser.cpp", "CHexGridParser::GetHexGridCosts(): Buffer underrun");
    }

    return pCurr;
}
