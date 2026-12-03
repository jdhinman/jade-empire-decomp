// Function: je_render_005bf120
// Address:  0x005bf120 (514 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:47.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bf120
/*
 * Notes:
 * Aurora MDL/renderer array list parser (`Aurora_Renderer_D3D9.cpp`, `sub_005bf120`). This `__cdecl` routine parses a list of 52-byte (`0x34`) renderer elements from an Aurora model stream into a dynamic `CExoArrayList`-style container (`RenderKeyList`: `+0x00 element` pointer, `+0x04 num` active count, `+0x08 array_size` capacity). It first calls `sscanf(line, "%d %c", &count, &marker)` on the header line to determine the encoding mode:
 * 1. Counted ASCII (`sscanf == 1`): resizes the list via `SetSize(count)` (`Allocate(count)` + `num = count`) and loops `i = 0 .. list->num - 1`, pulling lines with `GetNextLine` (`je_render_00613b50`) and parsing each 52-byte entry via `ParseElement` (`je_render_005b6a20`), stopping early on EOF/null line.
 * 2. Binary block (`sscanf >= 2`): allocates `count` entries, computes `byteSize = count * 52`, reads raw bytes via `ReadBinary` (`je_render_00613bb0`), copies them into `list->element` with intrinsic `memcpy`, and null-terminates `line[0] = '\0'`.
 * 3. Legacy `endlist`-terminated ASCII (`sscanf <= 0`): iterates `GetNextLine()` until null or a whitespace-trimmed line matching `"endlist"` (7 chars via `je_crt_006b2c80`), growing the list on demand (`Add(RenderKeyElem())`, doubling `array_size` or starting at 8) with MSVC `/EHsc` SEH state 0 guarding the temporary 52-byte element across `Allocate` and `operator=`, then trims past `"endlist"`.
 * ABI/codegen notes: compiled with MSVC .NET 2003 `/G7` (avoiding `inc` and decomposing `* 0x34` into shift/add); wrapping `Allocate` and `num = size` in by-value `SetSize(int)` avoids reloading address-taken `count` across `Allocate`, and `int data[13]` avoids triggering `/GS` stack cookies on a 52-byte local temporary.
 */

#include "je_common.h"
#include <string.h>

extern "C" int sscanf(const char*, const char*, ...);
extern "C" int _strnicmp(const char*, const char*, size_t);

struct RenderKeyElem {
    int data[13];
    RenderKeyElem();
    ~RenderKeyElem();
    RenderKeyElem& operator=(const RenderKeyElem& other);
};

struct RenderKeyList {
    RenderKeyElem* element;
    int num;
    int array_size;

    void Allocate(int size);

    void SetSize(int size) {
        Allocate(size);
        num = size;
    }

    void Add(const RenderKeyElem& elem) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = elem;
    }
};

char* GetNextLine();
void* ReadBinary(int size);
void ParseElement(char* line, RenderKeyElem* out);

static inline char* SkipWhitespace(char* s) {
    if (!s) return 0;
    while (*s == ' ' || *s == '\t') {
        ++s;
    }
    return s;
}

void sub_005bf120(char* line, RenderKeyList* list) {
    int count = 0;
    char marker;
    int n = sscanf(line, "%d %c", &count, &marker);
    if (n > 0) {
        list->SetSize(count);
        if (n == 1) {
            for (int i = 0; i < list->num; ++i) {
                char* nextLine = GetNextLine();
                if (!nextLine) {
                    break;
                }
                ParseElement(nextLine, list->element + i);
            }
        } else {
            int byteSize = count * sizeof(RenderKeyElem);
            memcpy(list->element, ReadBinary(byteSize), byteSize);
            line[0] = '\0';
        }
    } else {
        char* cur = GetNextLine();
        while (cur && _strnicmp(SkipWhitespace(cur), "endlist", 7) != 0) {
            while (list->num <= count) {
                list->Add(RenderKeyElem());
            }
            ParseElement(cur, list->element + count);
            count++;
            cur = GetNextLine();
        }
        SkipWhitespace(SkipWhitespace(cur) + 7);
    }
}
