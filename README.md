# Textsuche · Text Search

**Deutsch** · [English](#english)

Ein kleines, lokales Werkzeug zum Lesen und Durchsuchen von `.txt`-Dateien – eine einzige HTML-Datei, läuft komplett offline im Browser. Es wird nichts hochgeladen.

## Funktionen

- Eine oder mehrere `.txt`-Dateien per Drag & Drop oder Dateiauswahl laden (andere Dateitypen werden ignoriert)
- **Linke Spalte:** Text lesen, jede Datei in einem eigenen Reiter
- **Rechte Spalte:** Suchbegriffe eingeben (einer pro Zeile oder mit Komma getrennt) – jeder Begriff in eigener Farbe
- Optionen: Groß-/Kleinschreibung, nur ganze Wörter, in allen Dateien suchen
- Treffer-Navigation (Weiter/Zurück, auch über Dateigrenzen), Trefferliste mit Zeilennummern, Trefferliste kopieren
- Hell-/Dunkelmodus, hoher Kontrast, Zoom, Schriftarten, Schriftgröße, Zeilenabstand, eigene Farben, Rahmenstärke und Ecken-Rundung
- Sprache umschaltbar: Deutsch / English
- Erkennt UTF-8, UTF-16 und ältere Windows-Dateien (ANSI / Windows-1252)

## Online nutzen & herunterladen

▶ **Online:** <https://schelter87.github.io/Textsuche/> · ℹ️ [Über / Hilfe](https://schelter87.github.io/Textsuche/#ueber)

⬇️ **Herunterladen** (eine Datei, danach offline nutzbar):

- Auf der Online-Seite oben auf **„⬇️ Herunterladen“** klicken – oder
- [**index.html direkt herunterladen**](https://github.com/schelter87/Textsuche/raw/main/index.html) (Rechtsklick → „Ziel speichern unter …“) – oder
- hier im Repo auf `index.html` klicken und rechts oben auf das Symbol **„Download raw file“** – oder
- grüner Knopf **„Code“ → „Download ZIP“**

Die Datei per Doppelklick im Browser öffnen. Keine Installation, kein Internet nötig.

Tastenkürzel: `F3` / `Strg+G` nächster Treffer · `Umschalt+F3` vorheriger Treffer · `Strg+F` ins Suchfeld

## Windows-Programm (portable .exe)

[**Textsuche.exe herunterladen**](https://github.com/schelter87/Textsuche/raw/main/Textsuche.exe) (ca. 130 KB, Windows 10/11, 64 Bit)

- Keine Installation – einfach starten, z. B. auch vom USB-Stick
- Öffnet die Textsuche in einem **eigenen Fenster** (App-Modus von Microsoft Edge); ohne Edge im Standard-Browser
- Enthält genau dieselbe Textsuche wie `index.html`, läuft komplett offline
- Legt beim Start nur eine Kopie der Seite im Temp-Ordner von Windows ab – keine Einträge in der Registry, keine weiteren Dateien

Die Datei ist nicht digital signiert. Beim ersten Start zeigt Windows deshalb ggf. „Der Computer wurde durch Windows geschützt“ → **„Weitere Informationen“ → „Trotzdem ausführen“**. Der Quellcode des Starters liegt offen im Ordner [`windows/`](windows/) und lässt sich mit `windows/build.sh` (MinGW-w64) selbst bauen.

---

## English

A small, local tool for reading and searching `.txt` files – a single HTML file that runs completely offline in the browser. Nothing is uploaded.

### Features

- Load one or more `.txt` files via drag & drop or file picker (other file types are ignored)
- **Left column:** read the text, each file in its own tab
- **Right column:** enter search terms (one per line or comma-separated) – each term in its own colour
- Options: match case, whole words only, search all files
- Match navigation (next/previous, also across files), match list with line numbers, copy match list
- Light/dark mode, high contrast, zoom, fonts, font size, line spacing, custom colours, border width and corner rounding
- Switchable language: Deutsch / English
- Detects UTF-8, UTF-16 and older Windows files (ANSI / Windows-1252)

### Use online & download

▶ **Online:** <https://schelter87.github.io/Textsuche/> · ℹ️ [About / help](https://schelter87.github.io/Textsuche/#about)

⬇️ **Download** (a single file, then usable offline):

- Click **“⬇️ Download”** at the top of the online page – or
- [**download index.html directly**](https://github.com/schelter87/Textsuche/raw/main/index.html) (right-click → “Save link as …”) – or
- click `index.html` in this repo, then the **“Download raw file”** icon at the top right – or
- green **“Code” → “Download ZIP”** button

Open the file in your browser by double-clicking. No installation, no internet needed.

Shortcuts: `F3` / `Ctrl+G` next match · `Shift+F3` previous match · `Ctrl+F` focus search box

### Windows program (portable .exe)

[**Download Textsuche.exe**](https://github.com/schelter87/Textsuche/raw/main/Textsuche.exe) (approx. 130 KB, Windows 10/11, 64-bit)

- No installation – just run it, e.g. from a USB stick
- Opens Text Search in its **own window** (Microsoft Edge app mode); without Edge, in the default browser
- Contains exactly the same Text Search as `index.html` and runs completely offline
- On start it only places a copy of the page in the Windows temp folder – no registry entries, no other files

The file is not digitally signed, so on first launch Windows may show “Windows protected your PC” → **“More info” → “Run anyway”**. The launcher's source code is open in the [`windows/`](windows/) folder and can be built yourself with `windows/build.sh` (MinGW-w64).

---

## Lizenz · License

[MIT](LICENSE) · © 2026 schelter87
