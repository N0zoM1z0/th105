#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

namespace
{
// Addresses from the reviewed th105-game.map at image base 0x400000. Each site
// is the seven-byte instruction that lowers a fighter's health.
struct HealthSite
{
    DWORD address;
    BYTE expected[7];
};

const HealthSite HealthSites[] = {
    // CBattleManagerBase: scripted damage, clean hits, and chip damage on a
    // matched or a wrong-stance guard.
    {0x0043683B, {0x66, 0x29, 0x9E, 0x74, 0x01, 0x00, 0x00}},
    {0x004371B0, {0x66, 0x29, 0x97, 0x74, 0x01, 0x00, 0x00}},
    {0x00437344, {0x66, 0x29, 0x97, 0x74, 0x01, 0x00, 0x00}},
    {0x004375B4, {0x66, 0x29, 0x97, 0x74, 0x01, 0x00, 0x00}},
    // Komachi's health exchange: the opponent's side, then her own.
    {0x005063ED, {0x66, 0x89, 0x87, 0x74, 0x01, 0x00, 0x00}},
    {0x00506409, {0x66, 0x89, 0x86, 0x74, 0x01, 0x00, 0x00}},
    // Udonge's and Yuyuko's lingering drains.
    {0x00627471, {0x66, 0x89, 0x81, 0x74, 0x01, 0x00, 0x00}},
    {0x00673A47, {0x66, 0x89, 0x81, 0x74, 0x01, 0x00, 0x00}},
    {0x00673A55, {0x66, 0x89, 0xB9, 0x74, 0x01, 0x00, 0x00}},
};
const int SiteCount = sizeof(HealthSites) / sizeof(HealthSites[0]);
const DWORD GameMode = 0x00723220;    // th105::g_game_mode
const BYTE FirstNetworkMode = 4;      // GAME_MODE_NETWORK_SERVER
const BYTE LastNetworkMode = 6;       // GAME_MODE_NETWORK_WATCH
const DWORD PlayerIndexOffset = 0x334; // Character::player_index
const SIZE_T StubStride = 128;

// Story setup reads the first opponent's row here, right after it opened the
// character's story.csv: call StoryScenario::read_opponent_row.
const DWORD OpponentRowCall = 0x00430961;
const BYTE OpponentRowCallBytes[] = {0xE8, 0x6A, 0xA1, 0xFF, 0xFF};
const DWORD ReadOpponentRow = 0x0042AAD0;
const DWORD StoryScenarioPointer = 0x00723204; // th105::g_story_scenario
const DWORD PageIndexOffset = 0x594;           // StoryScenario::page_index
const DWORD PageCountOffset = 0x595;           // StoryScenario::page_count

// Story setup loads its first scenario page here. A page's script switches to
// the next page's stage as it ends, so skipping pages also skips that switch.
const DWORD FirstPageCall = 0x004309FC;
const BYTE FirstPageCallBytes[] = {0xE8, 0x4F, 0x9D, 0xFF, 0xFF};
const DWORD LoadNextStoryPage = 0x0042A750;
const DWORD ChangeStage = 0x004314A0; // Environment::change_stage: stage in esi, fade in eax
const BYTE PlayerCharacterOffset = 8; // MatchSetup::sides[0].character_key; setup is in ebx
// The last Stage command before each character's final page, by CharacterIds.hpp.
const BYTE FinalStages[] = {
    5, 5, 5, 5, 5, 5, // Reimu, Marisa, Sakuya, Alice, Patchouli, Youmu
    16, 5, 10, 5, 0,  // Remilia, Yuyuko, Yukari, Suika, Udonge
    3, 0, 0, 5,       // Aya, Komachi, Iku, Tenshi
};
const char ExpectedSha256[] = "a34ae7b197fee1cf503b8c777c5b2bbb163c91e76317ca438dc5c78c7a2fd099";

bool VerifyImage(HANDLE file)
{
    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    BYTE buffer[16 * 1024];
    BYTE digest[32];
    DWORD count, size = sizeof(digest);
    bool valid = false;
    if (CryptAcquireContextW(&provider, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT) &&
        CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash))
    {
        while (ReadFile(file, buffer, sizeof(buffer), &count, NULL) &&
               (count == 0 || CryptHashData(hash, buffer, count, 0)))
        {
            if (count == 0)
            {
                char hex[65];
                if (CryptGetHashParam(hash, HP_HASHVAL, digest, &size, 0) && size == sizeof(digest))
                {
                    for (unsigned int i = 0; i < sizeof(digest); ++i)
                        sprintf(hex + 2 * i, "%02x", static_cast<unsigned int>(digest[i]));
                    valid = strcmp(hex, ExpectedSha256) == 0;
                }
                break;
            }
        }
    }
    if (hash)
        CryptDestroyHash(hash);
    if (provider)
        CryptReleaseContext(provider, 0);
    return valid;
}

bool MatchesMemory(HANDLE process, DWORD address, const BYTE *expected, SIZE_T size)
{
    BYTE actual[StubStride];
    SIZE_T count = 0;
    return size <= sizeof(actual) &&
           ReadProcessMemory(process, reinterpret_cast<LPCVOID>(address), actual, size, &count) &&
           count == size && memcmp(actual, expected, size) == 0;
}

bool WriteCode(HANDLE process, DWORD address, const BYTE *code, SIZE_T size)
{
    LPVOID site = reinterpret_cast<LPVOID>(address);
    DWORD savedProtection, ignored;
    if (!VirtualProtectEx(process, site, size, PAGE_EXECUTE_READWRITE, &savedProtection))
        return false;
    SIZE_T count = 0;
    const bool wrote = WriteProcessMemory(process, site, code, size, &count) && count == size &&
                       MatchesMemory(process, address, code, size);
    const bool restored = VirtualProtectEx(process, site, size, savedProtection, &ignored) != FALSE;
    return wrote && restored && FlushInstructionCache(process, site, size);
}

void PutDword(BYTE *&cursor, DWORD value)
{
    memcpy(cursor, &value, sizeof(value));
    cursor += sizeof(value);
}

// Skip the health write for player one, except in network modes, where both
// peers must simulate the same damage. The code after each site sets its own
// flags, so the comparisons need not preserve them.
SIZE_T BuildStub(BYTE *stub, DWORD stubAddress, const HealthSite &site)
{
    BYTE *p = stub;
    const BYTE base = site.expected[2] & 7; // the instruction's fighter register
    *p++ = 0x83; // cmp dword ptr [GameMode], FirstNetworkMode
    *p++ = 0x3D;
    PutDword(p, GameMode);
    *p++ = FirstNetworkMode;
    *p++ = 0x72; // jb side
    *p++ = 9;
    *p++ = 0x83; // cmp dword ptr [GameMode], LastNetworkMode
    *p++ = 0x3D;
    PutDword(p, GameMode);
    *p++ = LastNetworkMode;
    *p++ = 0x76; // jbe write
    *p++ = 9;
    *p++ = 0x80; // side: cmp byte ptr [fighter + PlayerIndexOffset], 0
    *p++ = 0xB8 | base;
    PutDword(p, PlayerIndexOffset);
    *p++ = 0;
    *p++ = 0x74; // je done
    *p++ = sizeof(site.expected);
    memcpy(p, site.expected, sizeof(site.expected)); // write: the original instruction
    p += sizeof(site.expected);
    *p++ = 0xE9; // done: jmp back
    PutDword(p, site.address + sizeof(site.expected) -
                    (stubAddress + static_cast<DWORD>(p - stub) + sizeof(DWORD)));
    return p - stub;
}

void PutRelative(BYTE *&cursor, const BYTE *stub, DWORD stubAddress, DWORD target)
{
    PutDword(cursor, target - (stubAddress + static_cast<DWORD>(cursor - stub) + sizeof(DWORD)));
}

// Read and drop every opponent row but the last, counting the pages as the
// game would, then read the last row for real. This also applies to playback, so
// that replays recorded from the final stage find the same opponent.
SIZE_T BuildFinalStageStub(BYTE *stub, DWORD stubAddress)
{
    BYTE *p = stub;
    *p++ = 0x57; // push edi
    *p++ = 0xA1; // mov eax, [StoryScenarioPointer]
    PutDword(p, StoryScenarioPointer);
    *p++ = 0x0F; // movzx edi, byte ptr [eax + PageCountOffset]
    *p++ = 0xB6;
    *p++ = 0xB8;
    PutDword(p, PageCountOffset);
    BYTE *const next = p;
    *p++ = 0x4F; // next: dec edi
    *p++ = 0x7E; // jle last
    BYTE *const toLast = p++;
    *p++ = 0xFF; // push dword ptr [esp + 8], the destination side
    *p++ = 0x74;
    *p++ = 0x24;
    *p++ = 0x08;
    *p++ = 0xE8; // call ReadOpponentRow
    PutRelative(p, stub, stubAddress, ReadOpponentRow);
    *p++ = 0xA1; // mov eax, [StoryScenarioPointer]
    PutDword(p, StoryScenarioPointer);
    *p++ = 0xFE; // inc byte ptr [eax + PageIndexOffset]
    *p++ = 0x80;
    PutDword(p, PageIndexOffset);
    *p++ = 0xEB; // jmp next
    *p = static_cast<BYTE>(next - (p + 1));
    ++p;
    *toLast = static_cast<BYTE>(p - (toLast + 1));
    *p++ = 0x5F; // last: pop edi
    *p++ = 0xE9; // jmp ReadOpponentRow
    PutRelative(p, stub, stubAddress, ReadOpponentRow);
    return p - stub;
}

// Enter the final page's stage, then load the page.
SIZE_T BuildStageStub(BYTE *stub, DWORD stubAddress)
{
    BYTE *p = stub;
    *p++ = 0x56; // push esi
    *p++ = 0x8B; // mov esi, [ebx + PlayerCharacterOffset]
    *p++ = 0x73;
    *p++ = PlayerCharacterOffset;
    *p++ = 0x0F; // movzx esi, byte ptr [esi + stages]
    *p++ = 0xB6;
    *p++ = 0xB6;
    BYTE *stages = p;
    p += sizeof(DWORD);
    *p++ = 0x33; // xor eax, eax
    *p++ = 0xC0;
    *p++ = 0xE8; // call ChangeStage
    PutRelative(p, stub, stubAddress, ChangeStage);
    *p++ = 0x5E; // pop esi
    *p++ = 0xE9; // jmp LoadNextStoryPage
    PutRelative(p, stub, stubAddress, LoadNextStoryPage);
    PutDword(stages, stubAddress + static_cast<DWORD>(p - stub));
    memcpy(p, FinalStages, sizeof(FinalStages));
    return p + sizeof(FinalStages) - stub;
}

bool RedirectCall(HANDLE process, DWORD address, DWORD target)
{
    BYTE call[5] = {0xE8};
    const DWORD distance = target - (address + sizeof(call));
    memcpy(call + 1, &distance, sizeof(distance));
    return WriteCode(process, address, call, sizeof(call));
}

bool InstallFinalStagePatch(HANDLE process)
{
    if (!MatchesMemory(process, OpponentRowCall, OpponentRowCallBytes, sizeof(OpponentRowCallBytes)) ||
        !MatchesMemory(process, FirstPageCall, FirstPageCallBytes, sizeof(FirstPageCallBytes)))
        return false;
    LPVOID block = VirtualAllocEx(process, NULL, 2 * StubStride, MEM_COMMIT | MEM_RESERVE,
                                  PAGE_EXECUTE_READWRITE);
    if (!block)
        return false;
    const DWORD rowStub = reinterpret_cast<DWORD>(block);
    const DWORD stageStub = rowStub + StubStride;
    BYTE stub[StubStride];
    return WriteCode(process, rowStub, stub, BuildFinalStageStub(stub, rowStub)) &&
           WriteCode(process, stageStub, stub, BuildStageStub(stub, stageStub)) &&
           RedirectCall(process, OpponentRowCall, rowStub) &&
           RedirectCall(process, FirstPageCall, stageStub);
}

bool InstallPracticePatch(HANDLE process)
{
    for (int i = 0; i < SiteCount; ++i)
        if (!MatchesMemory(process, HealthSites[i].address, HealthSites[i].expected,
                           sizeof(HealthSites[i].expected)))
            return false;

    LPVOID block = VirtualAllocEx(process, NULL, StubStride * SiteCount, MEM_COMMIT | MEM_RESERVE,
                                  PAGE_EXECUTE_READWRITE);
    if (!block)
        return false;
    for (int i = 0; i < SiteCount; ++i)
    {
        const HealthSite &site = HealthSites[i];
        const DWORD stubAddress = reinterpret_cast<DWORD>(block) + i * StubStride;
        BYTE stub[StubStride];
        const SIZE_T size = BuildStub(stub, stubAddress, site);
        BYTE jump[sizeof(site.expected)] = {0xE9, 0, 0, 0, 0, 0x90, 0x90};
        const DWORD distance = stubAddress - (site.address + 5);
        memcpy(jump + 1, &distance, sizeof(distance));
        if (!WriteCode(process, stubAddress, stub, size) ||
            !WriteCode(process, site.address, jump, sizeof(jump)))
            return false;
    }
    return true;
}
}

int wmain(int argc, wchar_t **argv)
{
    const bool checkOnly = argc == 2 && wcscmp(argv[1], L"--check") == 0;
    const bool finalStage = argc == 2 && wcscmp(argv[1], L"--final-stage") == 0;
    if (argc != 1 && !checkOnly && !finalStage)
    {
        fputs("Usage: th105-practice.exe [--check | --final-stage]\n", stderr);
        return 1;
    }
    wchar_t folder[MAX_PATH];
    DWORD length = GetModuleFileNameW(NULL, folder, MAX_PATH);
    if (!length || length >= MAX_PATH)
        return 1;
    wchar_t *separator = wcsrchr(folder, L'\\');
    if (!separator)
        return 1;
    *separator = L'\0';
    wchar_t game[MAX_PATH];
    if (_snwprintf(game, MAX_PATH, L"%ls\\th105-reconstructed.exe", folder) < 0)
        return 1;

    HANDLE file = CreateFileW(game, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE || !VerifyImage(file))
    {
        if (file != INVALID_HANDLE_VALUE)
            CloseHandle(file);
        fputs("The adjacent th105-reconstructed.exe differs from the reviewed playable build.\n", stderr);
        return 1;
    }
    if (checkOnly)
    {
        CloseHandle(file);
        puts("Reviewed TH105 playable executable verified.");
        return 0;
    }

    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION child = {};
    if (!CreateProcessW(game, NULL, NULL, NULL, FALSE, CREATE_SUSPENDED, NULL, folder, &startup, &child))
    {
        CloseHandle(file);
        fprintf(stderr, "Could not start the reviewed game (Win32 error %lu).\n", GetLastError());
        return 1;
    }
    const bool ready = InstallPracticePatch(child.hProcess) &&
                       (!finalStage || InstallFinalStagePatch(child.hProcess)) &&
                       ResumeThread(child.hThread) == 1;
    CloseHandle(file);
    if (!ready)
    {
        TerminateProcess(child.hProcess, 1);
        fputs("Practice patch verification failed. The suspended game was closed.\n", stderr);
    }
    else
    {
        printf("Player one invincibility enabled in process %lu.\n", child.dwProcessId);
        if (finalStage)
            puts("Story starts at the final stage.");
    }
    CloseHandle(child.hThread);
    CloseHandle(child.hProcess);
    return ready ? 0 : 1;
}
