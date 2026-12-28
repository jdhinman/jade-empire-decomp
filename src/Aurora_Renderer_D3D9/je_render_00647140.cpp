// Function: je_render_00647140
// Address:  0x00647140 (1025 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T18:39:32.250Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647140
/*
 * Notes:
 * Parses a text definition file and registers one record per entry in a lazily created global manager. __cdecl(const char* filename, uint8_t flag), returns S_OK or E_FAIL. The whole file is read into a zero-terminated heap buffer. Each entry has an optional ';' comment line, a name line, two pairs of lines (name path scale / name path), then a mode line. For each pair both paths are resolved, the first byte of the first file is read as a version, and the resource is registered; the returned ids and scales go into a 12-byte record {flag, res0, res1, mode, scale0, scale1} inserted under key flag. Names such as Shader* come from earlier contributors; a prior handoff note identifies the function as MetaFontCollection::Init, so read them as font registrations. Bytes below zero count as blanks because char is signed. The parse-error returns leak the buffer and file handle, as in the original. Compiler note: under /G7 an equivalent do-while skip loop gains a mov edi,edi alignment pad; the pre-tested for loop does not.
 */

#include "je_common.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct PathString {
    uint32_t m_data[3];
    ~PathString();
    const char* GetCStr();
};

struct ShaderRecord {
    uint8_t m_flag;
    uint8_t m_res0;
    uint8_t m_res1;
    uint8_t m_mode;
    float m_scale0;
    float m_scale1;
    ShaderRecord() {}
    ShaderRecord(const ShaderRecord& o) {
        m_mode = o.m_mode;
        m_res1 = o.m_res1;
        m_res0 = o.m_res0;
        m_scale0 = o.m_scale0;
        m_flag = o.m_flag;
        m_scale1 = o.m_scale1;
    }
};

struct ShaderMapEntry {
    uint8_t key;
    ShaderRecord value;
    ShaderMapEntry() {}
    ShaderMapEntry(uint8_t k, const ShaderRecord& v) : value(v), key(k) {}
};

struct InsertResult {
    void* node;
    bool inserted;
    InsertResult();
};

struct ShaderManager {
    uint32_t m_fields[3];
    ShaderManager();
    InsertResult Insert(const ShaderMapEntry& entry);
};

extern ShaderManager* g_pShaderManager;
extern char* SkipToNextLine(char* text);
extern PathString ResolveShaderPath(const char* name);
extern uint8_t CompileShaderStage(const char* stageName, const char* entryPoint, uint32_t versionByte);

static inline void LogMissingShader(const char*) {}

long __cdecl sub_00647140(const char* filename, uint8_t flag) {
    HANDLE hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_RANDOM_ACCESS, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        return E_FAIL;
    }
    if (g_pShaderManager == NULL) {
        g_pShaderManager = new ShaderManager();
    }
    DWORD dwFileSizeHigh;
    DWORD fileSize = GetFileSize(hFile, &dwFileSizeHigh);
    char* buf = new char[fileSize + 1];
    memset(buf, 0, fileSize + 1);
    DWORD dwBytesRead;
    if (!ReadFile(hFile, buf, fileSize, &dwBytesRead, NULL)) {
        delete[] buf;
        CloseHandle(hFile);
        return E_FAIL;
    }
    char* p = buf;
    while (p != NULL && *p != '\0') {
        if (*p == ';') {
            p = SkipToNextLine(p);
        }
        float fTemp = 1.0f;
        float fScale0 = 1.0f;
        float fScale1 = 1.0f;
        uint8_t bRes1;
        uint8_t bRes0;
        char* cur = SkipToNextLine(p);
        if (cur == NULL) {
            SetLastError(ERROR_INVALID_DATA);
            return E_FAIL;
        }
        char buf0[20];
        char buf2[20];
        char buf1[256];
        char buf3[256];
        for (int i = 0; i < 2; ++i) {
            if (sscanf(cur, "%s %s %f", buf0, buf1, &fTemp) < 2) {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }
            char* next = SkipToNextLine(cur);
            if (next == NULL) {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }
            if (sscanf(next, "%s %s", buf2, buf3) < 2) {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }
            cur = SkipToNextLine(next);
            if (cur == NULL) {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }
            PathString path1 = ResolveShaderPath(buf1);
            PathString path2 = ResolveShaderPath(buf3);
            HANDLE hStage = CreateFileA(path1.GetCStr(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_RANDOM_ACCESS, NULL);
            if (hStage != INVALID_HANDLE_VALUE) {
                DWORD dwRead2;
                uint32_t verByte;
                if (ReadFile(hStage, &verByte, 1, &dwRead2, NULL)) {
                    if (i == 0) {
                        bRes0 = CompileShaderStage(buf1, buf3, verByte);
                        fScale0 = fTemp;
                    } else if (i == 1) {
                        bRes1 = CompileShaderStage(buf1, buf3, verByte);
                        fScale1 = fTemp;
                    }
                } else {
                    SetLastError(ERROR_INVALID_DATA);
                    LogMissingShader(path1.GetCStr());
                }
                CloseHandle(hStage);
            } else {
                LogMissingShader(path1.GetCStr());
            }
        }
        int modeVal;
        sscanf(cur, "%s %d", buf1, &modeVal);
        char* nl = strchr(cur, '\n');
        if (nl == NULL) {
            p = NULL;
        } else {
            for (++nl; *nl == '\t' || *nl == '\n' || *nl == ' ' || *nl == '\r' || *nl < 0; ++nl) {}
            p = nl;
        }
        ShaderRecord rec;
        rec.m_flag = flag;
        rec.m_res0 = bRes0;
        rec.m_res1 = bRes1;
        rec.m_mode = (uint8_t)modeVal;
        rec.m_scale0 = fScale0;
        rec.m_scale1 = fScale1;
        g_pShaderManager->Insert(ShaderMapEntry(flag, rec));
    }
    delete[] buf;
    CloseHandle(hFile);
    return S_OK;
}
