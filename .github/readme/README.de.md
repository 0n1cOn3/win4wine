<p align="center">
  <img src="../../docs/images/screenshot-en.png" alt="win4wine: die Windows-XP-Shell auf Debian 13 mit Linux- und Windows-Anwendungen" width="800" />
</p>
<p align="center">
  <strong>Der Linux-Desktop, mit einer Windows-Shell.</strong><br />
  Windows XP · Windows 2000 · Windows 7 · ReactOS
</p>
<p align="center">
  <a href="../../LICENSE"><img src="https://img.shields.io/badge/license-LGPL--2.1--or-later-blue?style=flat" alt="Lizenz: LGPL-2.1-or-later"></a>
  <img src="https://img.shields.io/badge/Debian-13-A81D33?style=flat&logo=debian" alt="Debian 13">
  <img src="https://img.shields.io/badge/Wine-11.0-8B0000?style=flat" alt="Wine 11.0">
</p>
<p align="center">
  <a href="../../README.md">日本語</a> ·
  <a href="README.en.md">English</a> ·
  <strong>Deutsch</strong>
</p>

> [!IMPORTANT]
> Ein privates Projekt. Getestet wird auf **frisch installiertem Debian 13 und 12, Ubuntu 24.04 und 26.04, Fedora 45 und Arch Linux**, eingerichtet mit dem Installationsskript.
> Eine virtuelle Maschine oder ein zweiter Rechner wird empfohlen.

## Was es ist

**Es gibt dem Linux-Desktop eine Windows-Shell** (Taskleiste, Startmenü, Desktop und Explorer).
Windows' echtes `explorer.exe` läuft auf einem gepatchten Wine. Linux-Anwendungen funktionieren aus Taskleiste und Startmenü
genauso wie Windows-Anwendungen.

Vier Shells werden unterstützt. Sie können nebeneinander installiert und am Login-Bildschirm gewählt werden.

| Shell | Was du brauchst | Aussehen |
|---|---|---|
| Windows XP | Eine Windows XP Professional SP3 (x86) ISO | Luna, klassisch |
| Windows 2000 | Eine Windows 2000 Professional SP4 ISO | Klassisch |
| Windows 7 | Eine Windows 7 SP1 (x64) ISO | Basic, klassisch |
| ReactOS | Nichts (das offizielle Release wird heruntergeladen) | Klassisch |

Microsoft-Dateien sind nicht enthalten: Nur die benötigten Dateien werden lokal aus deiner eigenen ISO extrahiert.
Jede Shell funktioniert mit japanischen und englischen Medien; Windows 7 auch mit deutschen (siehe unten).

## Screenshots

<table>
  <tr>
    <td align="center" colspan="2">
      <img src="../../docs/images/screenshot-win2k.png" alt="Das Startmenü der Windows-2000-Shell mit Linux- und Windows-Anwendungen" width="800" /><br />
      Windows 2000 (japanisches Medium)
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-settings-win2k.png" alt="Windows 2000s Systemsteuerung und Anzeigeeigenschaften neben einem Linux-Terminal mit derselben Auflösung" width="400" /><br />
      Windows 2000s Anzeigeeinstellungen
    </td>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-win2k-logon.png" alt="Der Windows-2000-Logon-Bildschirm" width="400" /><br />
      Der Logon-Bildschirm von Windows 2000
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-classic-en.png" alt="Die XP-Shell mit dem klassischen Thema und Linux-Anwendungen" width="400" /><br />
      Windows XP (klassisch)
    </td>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-settings-xp-en.png" alt="XPs Datum und Uhrzeit und Anzeigeeigenschaften neben einem Linux-Terminal mit denselben Werten" width="400" /><br />
      Windows XPs Uhr und Anzeigeeinstellungen
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-win7-en.png" alt="Das Startmenü der Windows-7-Shell mit Linux- und Windows-Anwendungen" width="400" /><br />
      Windows 7
    </td>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-win7-classic.png" alt="Das Computer-Fenster der Windows-7-Shell und das Startmenü mit dem Windows-Classic-Thema" width="400" /><br />
      Windows 7 (klassisch)
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-win7-personalize.png" alt="Windows 7s Personalisierung und Bildschirmschoner-Einstellungen" width="400" /><br />
      Windows 7s Personalisierung
    </td>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-win7-small-en.png" alt="Die Windows-7-Shell mit kleinen Taskleistensymbolen und Beschriftungen" width="400" /><br />
      Windows 7s Taskleiste (kleine Symbole, nie zusammenfassen)
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-settings-win7-en.png" alt="Windows 7s Systemsteuerung, Netzwerk- und Freigabecenter und Benutzerkonten" width="400" /><br />
      Windows 7s Netzwerk und Benutzerkonten
    </td>
    <td align="center" width="50%">
      <img src="../../docs/images/screenshot-win7-logon.png" alt="Wahl eines Benutzers auf dem Windows-7-Logon-Bildschirm" width="400" /><br />
      Windows 7s Logon-Bildschirm
    </td>
  </tr>
  <tr>
    <td align="center" colspan="2">
      <img src="../../docs/images/screenshot-reactos-en.png" alt="Die ReactOS-Shell und Linux-Anwendungen" width="400" /><br />
      ReactOS
    </td>
  </tr>
</table>

## Was es tut

**Aussehen**
- Der eigene Logon-Bildschirm (optional), Sperrbildschirm und Bildschirmschoner jedes Windows
- Themen und Farben aus der Systemsteuerung (Personalisierung) bzw. den Anzeigeeigenschaften

**Arbeiten mit Linux**
- Linux-Anwendungen bekommen Windows' Fensterdesign und funktionieren aus Taskleiste, Alt+Tab und dem Startmenü
- Linux-Befehle starten aus dem Ausführen-Dialog (Win+R): zum Beispiel `firefox` eingeben
- Tray-Symbole (StatusNotifierItem von libappindicator und XEmbed) erscheinen im Benachrichtigungsbereich, mit Netzwerk-, Lautstärke- und Akkusymbolen
- Benachrichtigungen von Linux-Anwendungen (libnotify) erscheinen am Tray-Symbol der Anwendung, oder mit ihrem Symbol, wenn sie keines hat
- Die Systemsteuerung konfiguriert Linux: Datum und Uhrzeit, Anzeige, Ton, Maus, Tastatur, Energie, Netzwerk, Benutzerkonten und mehr
- USB-Laufwerke mit Laufwerksbuchstaben eingebunden, .iso-Abbilder, Netzlaufwerke und freigegebene Ordner, Drucker (CUPS)
- Japanische Eingabe (fcitx5 + Mozc), Fenster-Snap, größere Schrift (DPI)

**Windows-Anwendungen**
- Wine 11.0 (WoW64) läuft 32-Bit- und 64-Bit-Anwendungen; ihre Verknüpfungen kommen ins Startmenü

**Außerdem**
- Eine Wayland-Session (ein gepatchtes labwc) mit Skalierung pro Monitor ([docs/wayland.md](../../docs/wayland.md), Japanisch)

Die Details stehen in [docs/](../../docs/README.md) (Japanisch).

## Installation

### Was du brauchst

- Debian 13 oder 12, Ubuntu 24.04 oder 26.04, Fedora 45 oder Arch Linux (hauptsächlich auf Debian 13 getestet; bei den anderen sind Installation, Logon, Startmenü und Anwendungsstart jeder Shell getestet)
- Die ISO für die Shell (siehe [die Tabelle oben](#was-es-ist); für ReactOS nicht nötig)

### Schritte

Als der Benutzer, der sich einloggen wird:

**1. Hol es dir** (`v0.21.0` ist das neueste Release)

```sh
git clone --branch v0.21.0 https://github.com/win4wine/win4wine.git ~/win4wine
cd ~/win4wine
```

**2. Starte das Setup-Skript** (eines davon, mit dem Pfad deiner ISO)

| Shell | Befehl |
|---|---|
| Windows XP | `scripts/setup.sh --shell xp --media /pfad/zu/xp.iso --greeter` |
| Windows 2000 | `scripts/setup.sh --shell win2k --media /pfad/zu/win2k.iso --greeter` |
| Windows 7 | `scripts/setup.sh --shell win7 --media /pfad/zu/win7.iso --greeter` |
| ReactOS | `scripts/setup.sh --shell reactos --greeter` |

`--greeter` macht auch den Login-Bildschirm zum eigenen der Shell (ohne ihn bleibt der aktuelle Login-Bildschirm).
Ab einem Release-Tag ist alles bereits gebaut heruntergeladen (die Installation aus master baut Wine und mehr, was Plattenumfang und Zeit braucht).

**3. Neu starten**

Wähle die Session („Windows 2000 Shell (Wine, X11)" und so weiter) am Login-Bildschirm.

### Mehr

- Optionen, Thema oder Schriftgröße ändern: [INSTALL.en.md](INSTALL.en.md)
- Aktualisieren, Shells wechseln: „win4wine Settings" im Startmenü ([Updating](INSTALL.en.md#updating))
- Deinstallieren, zurück zu GDM und Ähnlichem: [Uninstall](INSTALL.en.md#uninstall)
- Releases sind die Tags (`vX.Y.Z`) auf der [Releases](https://github.com/win4wine/win4wine/releases)-Seite; master ist Arbeit in Arbeit und funktioniert vielleicht nicht.

## Vorsicht

> [!WARNING]
> - **Besorge die Windows-ISOs selbst.** Weder dieses Repository noch das Setup-Skript lädt Microsoft-Dateien herunter.
>   Benutze die ISOs und die extrahierten Dateien, wie Microsofts Lizenz es erlaubt.
> - **Benutzung auf eigene Gefahr.** Der Autor haftet nicht für Datenverlust oder andere Probleme.
> - Ein inoffizielles Projekt, nicht mit Microsoft oder dem Wine-Projekt verbunden.
> - Nur japanische und englische Medien sind versucht worden. Medien in anderen Sprachen werden als englische eingerichtet (`setup.sh` warnt und macht weiter).

## Wie es funktioniert

```text
LightDM ─ Logon-Bildschirm (greeter/)
   └─ die Session der Shell (session/supervisor.c)
        ├─ Wine 11.0 + Patches (wine/patches/)
        │    └─ explorer.exe, shell32.dll, … (aus der ISO extrahiert; ReactOS' in der ReactOS-Shell)
        ├─ bridge-wm: ein X11-WM + Win32-Proxy-Fenster (bridge-wm/)
        │    (Wayland-Session: ein gepatchtes labwc statt des WM, wayland/)
        └─ fcitx5 + Mozc, Tray- und Benachrichtigungsbrücke (bridge-wm/tray.c, session/notify.c)
```

Die Design-Dokumente sind Japanisch; [docs/README.md](../../docs/README.md) listet sie.

## Ähnliche Projekte

- [loss32](https://loss32.org/): eine geplante Linux-Distribution, deren Desktop nur aus Win32-Software auf Wine besteht,
  mit Teilen von ReactOS. Während win4wine Windows' eigene Shells auf Debian läuft, ist loss32 nur aus freier Software gebaut.

## Grundregeln

- Windows-Binärdateien werden nie verändert; Unterschiede werden in Wine und drumherum behandelt.
- Microsoft-Binärdateien werden nie disassembliert. Verhalten wird über öffentliche APIs und eigene Prüfprogramme auf echtem Windows untersucht.
- Leaked Windows-Quellcode wird nie benutzt.
- Microsoft-Dateien, extrahierte Dateien und Prefixe leben nur in `localres/` und `.local/`, die Git ignoriert.

## Mitwirkende

[CONTRIBUTING.md](../../CONTRIBUTING.md) sagt, wie man einen Fehler meldet oder einen Pull Request schickt.

- [AshesTom](https://github.com/AshesTom) ([fork](https://github.com/AshesTom/win4wine)): XPs Anzeigeeigenschaften,
  Klänge, Tastaturlayouts, XPs eigene Benachrichtigungsbereich-Symbole, die linke Spalte des Startmenüs, Internet Explorer 6 und
  Windows Media Player 9, der Willkommensbildschirm beim Shell-Start, Caption-Animation und kleine Symbole, Arch-Linux-Unterstützung,
  `xp.sh` und mehr.
- [tslmy](https://github.com/tslmy): Wine unter Box64 auf ARM64-Rechnern (`scripts/box64-wine.sh`) und der Fix, der Windows 7s
  Papierkorb öffnet (NdrStubCall3 im Wine-Patch `dlls-win7-shell-imports`).
- [youp211](https://github.com/youp211) (Mason Bramer): vierzehn Fixes an der Windows-7-Shell, ihrem Logon-Bildschirm und mehr, gefunden mit englischen Windows-7-Medien.
- [yuyukkuri](https://github.com/yuyukkuri): die Windows-2000-Shell (PR #14, die Basis ihrer Extraktion, ihres Prefixes, ihrer Wine-Patches, ihres Logon-Bildschirms und mehr).
- [JAAYapps](https://github.com/JAAYapps): Windows 7s Lupe (PR #44, Wine-Patches `dlls-win7-magnifier` und `win32u-external-alpha-zero-layered`).
- [leap0x7b](https://github.com/leap0x7b): Benachrichtigungen von Linux-Anwendungen (libnotify) als Sprechblasen der Shell (`session/notify.c`) und Tray-Symbol-Fixes (PR #45), und Fixes für X11-Fokus und Dekorationen (PR #37).
- [chrisnew](https://github.com/chrisnew) (Christian R.; [LunaticOS](https://github.com/chrisnew/LunaticOS)): der WM in C (`bridge-wm/wm.c`), Ghost-Fenster und „Programm beenden" für Programme, die nicht antworten, Rahmen für Linux-Dialoge, Vollbild, Alt+Tabs Reihenfolge, Wine-Fixes (in docs/patches.md als „LunaticOS" markiert), USB-Sticks und Disc-Abbilder, Netzlaufwerke und Freigaben, Benutzerkonten und Zugriffsrechte, Drucker, Bildschirmschoner und Sperrbildschirm, und mehr.

## Lizenz

[LGPL-2.1-or-later](../../LICENSE), dasselbe wie Wine. Sie deckt nur den Code und die Patches dieses Repositories ab,
außer `wayland/patches/labwc/` (GPL-2.0-only, wie labwc) und `wayland/patches/wlroots/` (MIT, wie wlroots).
Die Windows-XP-, Windows-7- und Windows-2000-Dateien und ihre Bildschirme in den Screenshots sind urheberrechtlich von Microsoft geschützt.
Die ReactOS-Dateien, die die ReactOS-Shell benutzt, stehen unter ReactOS' Lizenzen (GPL-2.0-or-later; die meisten ihrer DLLs LGPL-2.1-or-later).
