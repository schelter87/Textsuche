/*
 * Textsuche – portabler Windows-Starter
 * MIT License · (c) 2026 schelter87
 *
 * Legt die eingebettete Textsuche (index.html) im Temp-Ordner ab und öffnet sie
 * in einem eigenen Fenster (App-Modus von Microsoft Edge). Ist Edge nicht
 * vorhanden, wird der Standard-Browser verwendet.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

#define IDR_HTML 101

static void fail(const wchar_t *msg) {
    MessageBoxW(NULL, msg, L"Textsuche", MB_OK | MB_ICONERROR);
}

static BOOL exists(const wchar_t *p) {
    DWORD a = GetFileAttributesW(p);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

/* msedge.exe suchen: erst Registry (App Paths), dann Standardordner */
static BOOL findEdge(wchar_t *out, DWORD cap) {
    static const wchar_t *key = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\msedge.exe";
    HKEY roots[2] = { HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER };
    for (int i = 0; i < 2; i++) {
        DWORD sz = cap * sizeof(wchar_t);
        if (RegGetValueW(roots[i], key, NULL, RRF_RT_REG_SZ, NULL, out, &sz) == ERROR_SUCCESS && exists(out))
            return TRUE;
    }
    static const wchar_t *vars[3] = { L"ProgramFiles(x86)", L"ProgramFiles", L"LOCALAPPDATA" };
    for (int i = 0; i < 3; i++) {
        wchar_t base[MAX_PATH];
        DWORD n = GetEnvironmentVariableW(vars[i], base, MAX_PATH);
        if (!n || n >= MAX_PATH - 50) continue;
        wsprintfW(out, L"%s\\Microsoft\\Edge\\Application\\msedge.exe", base);
        if (exists(out)) return TRUE;
    }
    return FALSE;
}

/* Windows-Pfad -> file:///-URL (Sonderzeichen werden kodiert) */
static void toFileUrl(const wchar_t *path, wchar_t *url, size_t cap) {
    size_t o = 0;
    const wchar_t *pre = L"file:///";
    while (*pre && o < cap - 1) url[o++] = *pre++;
    for (const wchar_t *c = path; *c && o < cap - 4; c++) {
        wchar_t ch = *c;
        if (ch == L'\\') url[o++] = L'/';
        else if (ch == L' ' || ch == L'#' || ch == L'%' || ch == L'?' || ch == L'"') {
            wsprintfW(url + o, L"%%%02X", (unsigned)ch); o += 3;
        } else url[o++] = ch;
    }
    url[o] = 0;
}

int WINAPI wWinMain(HINSTANCE h, HINSTANCE p, PWSTR cmd, int show) {
    (void)p; (void)cmd; (void)show;

    HRSRC r = FindResourceW(h, MAKEINTRESOURCEW(IDR_HTML), MAKEINTRESOURCEW(10) /* RT_RCDATA */);
    HGLOBAL g = r ? LoadResource(h, r) : NULL;
    DWORD size = r ? SizeofResource(h, r) : 0;
    const void *data = g ? LockResource(g) : NULL;
    if (!data || !size) { fail(L"Interne Daten fehlen."); return 1; }

    /* %TEMP%\Textsuche\Textsuche.html */
    wchar_t dir[MAX_PATH], path[MAX_PATH];
    DWORD n = GetTempPathW(MAX_PATH, dir);
    if (!n || n > MAX_PATH - 40) { fail(L"Temp-Ordner nicht gefunden."); return 1; }
    lstrcatW(dir, L"Textsuche");
    CreateDirectoryW(dir, NULL);
    wsprintfW(path, L"%s\\Textsuche.html", dir);

    HANDLE f = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f != INVALID_HANDLE_VALUE) {
        DWORD w = 0;
        BOOL ok = WriteFile(f, data, size, &w, NULL);
        CloseHandle(f);
        if (!ok || w != size) { fail(L"Datei konnte nicht geschrieben werden."); return 1; }
    } else if (!exists(path)) {
        fail(L"Datei konnte nicht angelegt werden."); return 1;
    } /* sonst: Datei ist gerade geöffnet – vorhandene Kopie verwenden */

    /* 1. Versuch: eigenes Fenster über den App-Modus von Edge */
    wchar_t edge[MAX_PATH], url[MAX_PATH * 3], args[MAX_PATH * 3 + 64];
    if (findEdge(edge, MAX_PATH)) {
        toFileUrl(path, url, sizeof url / sizeof url[0]);
        wsprintfW(args, L"--app=\"%s\" --window-size=1320,860", url);
        if ((INT_PTR)ShellExecuteW(NULL, L"open", edge, args, NULL, SW_SHOWNORMAL) > 32)
            return 0;
    }

    /* 2. Versuch: Standard-Browser */
    if ((INT_PTR)ShellExecuteW(NULL, L"open", path, NULL, NULL, SW_SHOWNORMAL) > 32)
        return 0;

    fail(L"Es konnte kein Browser geöffnet werden.");
    return 1;
}
