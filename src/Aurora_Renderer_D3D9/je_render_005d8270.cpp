// Function: je_render_005d8270
// Address:  0x005d8270 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:36:15.939Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8270
/*
 * Notes:
 * Renderer text-file parser (used for material, shader, or ASCII MDL/configuration files). It opens szPath via 0x00613CD0, returning null if open fails. Otherwise it allocates a 0x124-byte config/model object (0x005F5210) and iterates over lines returned by 0x00613B80. For each line it skips leading spaces (0x20) and tabs (0x09), ignores blank lines and # comments (0x23), strips trailing newline/CR/tab/space characters from the end of the line, and dispatches the trimmed line to CConfig::ParseLine (0x005B72D0). After EOF it closes the file handle (0x00613E20), calls Finalize() (0x005F4D30), and returns the populated object. Modders authoring custom text config or material files can rely on # comments and full leading/trailing whitespace trimming.
 */

#include <string.h>

typedef int int32_t;

struct CConfig {
    char m_pad[0x124];

    CConfig();
    void ParseLine(const char* szLine);
    void Finalize();
};

extern void* __cdecl OpenFile(const char* szPath, const char* szMode, int32_t a, int32_t b);
extern char* __cdecl ReadLine(void* pFile);
extern void __cdecl CloseFile(void* pFile, int32_t a);

struct CConfigLoader {
    CConfig* Load(const char* szPath);
};

CConfig* CConfigLoader::Load(const char* szPath) {
    void* pFile = OpenFile(szPath, "r", 0, 1);
    if (pFile == 0) {
        return 0;
    }
    CConfig* pCfg = new CConfig();
    char* pLine = ReadLine(pFile);
    while (pLine != 0) {
        while (*pLine == ' ' || *pLine == '\t') {
            pLine++;
        }
        if (*pLine != '\0' && *pLine != '#') {
            char* pEnd = pLine + strlen(pLine) - 1;
            while ((int32_t)pEnd >= (int32_t)pLine && (*pEnd == '\n' || *pEnd == '\r' || *pEnd == '\t' || *pEnd == ' ')) {
                *pEnd = '\0';
                pEnd--;
            }
            pCfg->ParseLine(pLine);
        }
        pLine = ReadLine(pFile);
    }
    CloseFile(pFile, 0);
    pCfg->Finalize();
    return pCfg;
}
