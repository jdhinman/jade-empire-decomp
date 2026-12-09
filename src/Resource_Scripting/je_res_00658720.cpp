// Function: je_res_00658720
// Address:  0x00658720 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:36:12.932Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658720
/*
 * Notes:
 * C2DATokenParser::ExtractNextToken parses the next whitespace-delimited or double-quoted token from an in-memory 2DA text buffer. It takes an in-out text pointer (*ppText), an in-out remaining byte count (*pRemaining), a destination buffer pOutToken, and an output count *pOutSkipped for leading whitespace skipped.
 * 
 * If *pRemaining is zero, it writes a null terminator to pOutToken and returns 0. Otherwise, it skips a single leading null byte if present, then advances past spaces (0x20) and tabs (0x09), faithfully preserving the original operator-precedence loop condition ((nSkipped < *pRemaining && *pCur == ' ') || *pCur == '\t'). It writes nSkipped to *pOutSkipped and decrements *pRemaining. If the next character is a double quote ('"'), it consumes the opening quote, copies characters until a null byte, closing quote, or *pRemaining bytes are consumed, and consumes the closing quote if present. Otherwise it copies characters until a null byte, space, tab, LF, CR, or *pRemaining limit. Finally, it updates *ppText, subtracts nTokenLen from *pRemaining, null-terminates pOutToken, and returns nTokenLen > 0. Initializing nTokenLen and nSkipped before loading pCur triggers MSVC 7.1's zero-register cmp BYTE PTR [eax], cl encoding and exact loop alignment padding.
 */

class C2DATokenParser {
public:
    int ExtractNextToken(char** ppText, unsigned int* pRemaining, char* pOutToken, unsigned int* pOutSkipped);
};

int C2DATokenParser::ExtractNextToken(char** ppText, unsigned int* pRemaining, char* pOutToken, unsigned int* pOutSkipped) {
    if (*pRemaining == 0) {
        *pOutToken = '\0';
        return 0;
    }

    unsigned int nTokenLen = 0;
    unsigned int nSkipped = 0;
    char* pCur = *ppText;

    if (*pCur == '\0') {
        pCur++;
    }

    while ((nSkipped < *pRemaining && *pCur == ' ') || *pCur == '\t') {
        pCur++;
        nSkipped++;
    }

    *pOutSkipped = nSkipped;
    *pRemaining -= nSkipped;

    if (*pCur == '"') {
        pCur++;
        while (nTokenLen < *pRemaining && *pCur != '\0' && *pCur != '"') {
            *pOutToken = *pCur;
            nTokenLen++;
            pOutToken++;
            pCur++;
        }
        if (*pCur == '"') {
            pCur++;
            nTokenLen++;
        }
    } else {
        while (nTokenLen < *pRemaining && *pCur != '\0' && *pCur != ' ' && *pCur != '\t' && *pCur != '\n' && *pCur != '\r') {
            *pOutToken = *pCur;
            nTokenLen++;
            pOutToken++;
            pCur++;
        }
    }

    *ppText = pCur;
    *pRemaining -= nTokenLen;
    *pOutToken = '\0';
    return nTokenLen > 0;
}
