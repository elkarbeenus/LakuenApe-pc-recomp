# LaküenApeRecomp

[![Latest release](https://img.shields.io/github/v/release/elkarbeenus/LakuenApe-pc-recomp?label=release)](https://github.com/elkarbeenus/LakuenApe-pc-recomp/releases/latest)
[![License: GPL-3.0-or-later](https://img.shields.io/badge/license-GPL--3.0--or--later-blue)](LICENSE)

**[English](#english) · [Deutsch](#deutsch)**

> [!IMPORTANT]
> **No game files are included, and none ever will be.** You need your own copy of the game, dumped from your own
> console. Instructions for obtaining those files will not be provided. Everything the build creates from your copy
> stays on your PC; never share those files.
>
> **Es sind keine Spieldateien enthalten, und das wird auch nie so sein.** Du brauchst deine eigene Kopie des Spiels,
> von deiner eigenen Konsole gedumpt. Eine Anleitung, wie man an diese Dateien kommt, gibt es nicht. Alles, was der
> Build aus deiner Kopie erstellt, bleibt auf deinem PC; teile diese Dateien nie.

---

## English

A native Linux build of a Switch 2 static recompilation, made for SteamOS. One AppImage builds the game for your PC from
your own dump and then works as its launcher: Play, play time, updates and a safe mode after a crash, in one window. It
runs on a desktop PC first (Ryzen 7 5800X3D, RX 6600 XT, 16 GB) and also on the Steam Deck and the Legion Go S, each with
settings made for it.

LaküenApeRecomp is a fork. The recompilation itself is the upstream project's work and its contributors' (see
[Credits](#credits)); this fork adds the Linux packaging, the launcher, the device profiles, Linux tuning for AMD GPUs and
the German texts, and follows upstream's releases. Problems you only see here belong in this repository's
[issues](https://github.com/elkarbeenus/LakuenApe-pc-recomp/issues).

### Features

- **One AppImage, nothing to install.** It brings its own Python, compiler and runtime libraries, so SteamOS's read-only
  system is no obstacle.
- **Recognises your device at every start** and picks fitting settings; the start screen shows what it found and what
  the game starts with. Your own settings always win.
- **One window for everything after the build:** Play, your play time, and one question when a newer release is out.
  **Update** downloads it, checks it and brings your game up to date as well.
- **Safe mode after a crash:** when the game ends with an error, the start screen comes back and offers one run with the
  settings that avoid most crashes (replay threads, frame generation and FSR off), plus a button to the logs. Your
  settings file is not touched.
- **Linux tuning for AMD GPUs:** Mesa's submit thread on PCs with 12 or more logical processors, and the Steam Deck's GPU
  held at its peak power state while the game runs (about 1300 instead of 1040 MHz).
- **Steam Gaming Mode:** add the AppImage as a non-Steam game with `--play`, and it starts straight into the game.
- **When done:** standby or shut down after the build, for a build overnight (with a minute to cancel).
- **The build runs at low priority**, so the PC stays usable meanwhile.
- **German, English, Russian and Chinese** in the setup and in the in-game settings menu.
- Everything upstream brings: AMD FSR 3.1 and FSR 4, frame generation, shader precompilation before the first start,
  performance presets, amiibo from your own tag files, local co-op with a second controller, button prompt styles,
  Anti-Lag 2, 16:10 and ultrawide, and more.

### Install and play

1. Download `LakuenApeRecomp-<version>-x86_64.AppImage` from the
   [latest release](https://github.com/elkarbeenus/LakuenApe-pc-recomp/releases/latest).
2. Make it executable (right-click > Properties > Executable, or `chmod +x`) and start it. On a Steam Deck or a SteamOS
   PC, do this in Desktop Mode.
3. Pick your `.nup` file (or ExeFS and RomFS folders) and an install folder with about 15 GB free on an SSD, then start
   the build. It takes a while once; **When done** can put the PC to sleep afterwards.
4. Press **Play**. From then on the AppImage opens on the game.

**Requirements:** an x86-64 CPU with AVX2, Linux 6.7 or later (SteamOS 3.8 qualifies), a Vulkan 1.3 driver and 16 GB
of RAM.

**Steam (Gaming Mode):** in Desktop Mode, add the AppImage to Steam as a non-Steam game and set its launch option to
`--play`. It then starts the game without the setup window and opens the window only to ask about a newer release or
after a crash. Steam counts the game as running until it ends.

**Updates:** when a newer release is out, the start screen asks once. **Update** downloads the new AppImage next to the
old one, checks it against the release's `SHA256SUMS.txt`, starts it and lets it update your game. **Play** keeps the
current version for now. Saves and settings stay where they are.

### Devices

The device is recognised at every start from its firmware, CPU, RAM and graphics card.

| Device | Recognised by | Settings |
|---|---|---|
| PC with an AMD card of 8 GB or less, or 16 GB of RAM or less (such as Ryzen 7 5800X3D + RX 6600 XT) | RAM and graphics memory | Full HD 1920×1080, AMD FSR 4 (FSR 3.1 where FSR 4 cannot run), 60 fps shown as 120 by frame generation 2x |
| Lenovo Legion Go S | firmware or Ryzen Z2 Go | 1280×800 scaled to 1920×1200 by FSR, 40 fps shown as 80 by frame generation 2x, lighter shadows and reflections |
| Steam Deck (LCD and OLED) | firmware or APU | 1280×800, 40 fps, lighter shadows and reflections, GPU at its peak power state |
| Any other PC | | the game's own defaults, or the performance preset you pick |

A profile only fills in settings you have not set yourself: anything you change in the in-game menu wins, and resetting
it returns to the profile's value. Where a profile sets nothing, the performance preset you pick fills in. In the
settings file in the install folder, `device_profile` picks a profile by hand or turns it off with `desktop`; the
example settings file in this repository lists every value.

### Tips

- **The picture looks grainy:** in the menu under Display, try the upscaler *AMD FSR 3.1* or *AMD FSR 4*, scene
  resolution *full*, and adjust the sharpness. FSR 4 needs AMD's library and an RX 9000 card; anywhere else the game
  runs FSR 3.1 in its place.
- **High refresh monitors:** frame generation needs a display of at least twice the game's frame rate. On 180 Hz or
  more, frame generation 3x shows 60 fps as 180.
- **Crashes:** use **Play in safe mode** on the start screen. If that runs, switch the settings back one at a time in
  the menu to find the one that crashes. The logs (**Open logs**) hold the last five runs.
- **AMD under Linux:** upstream turned the replay threads on for discrete AMD cards on RADV in 0.5.4 (up to 30 % more
  fps); GPU hangs on RADV are still open upstream, which is what safe mode is for.

### For developers

| | |
|---|---|
| Branch | `linux-appimage`: one branch and one build for every device |
| Build | `.github/workflows/fork-appimage-release.yml`, on every push to that branch or by hand: the fork's tests, the AppImage in upstream's pinned container, the release |
| Versions | upstream's `VERSION` plus the build number, such as `v0.5.4.12` |
| Upstream | merged in regularly; each change of this fork stays a separate commit on top, so it can be read, reverted or sent upstream on its own |

Internal names (folders, files, the game's program and its settings variables) stay upstream's, so settings, saves and
upstream updates carry over. Where the fork's changes live:

- Linux AppImage: `tools/make_release_linux.py`, [docs/installer.md](docs/installer.md)
- Device profiles: `runtime/cfg.c`; the launcher's copy of the rules in `installer/device.py`; both checked by
  `tests/device_profile_test.py`
- Linux tuning for AMD GPUs: `runtime/vk_linux_tune.c`, `tests/linux_tune_test.py`
- Launcher, play time, updates and safe mode: `installer/launch.py`, `installer/update.py`, `installer/gui.py`
- When done: `installer/power.py`
- German texts: `installer/text/de.json`, `runtime/ui_text.c`
- Name: `runtime/port_name.h`

Building from source, the toolchain and the tests: [docs/building.md](docs/building.md). The upstream documentation:
[docs/upstream-readme.md](docs/upstream-readme.md).

---

## Deutsch

Ein nativer Linux-Build einer statischen Switch-2-Recompilation, gemacht für SteamOS. Ein AppImage baut das Spiel aus
deinem eigenen Dump für deinen PC und ist danach sein Launcher: Spielen, Spielzeit, Updates und ein sicherer Modus nach
einem Absturz, alles in einem Fenster. Es läuft in erster Linie auf einem Desktop-PC (Ryzen 7 5800X3D, RX 6600 XT,
16 GB) und auch auf dem Steam Deck und dem Legion Go S, jeweils mit eigenen Einstellungen.

LaküenApeRecomp ist ein Fork. Die Recompilation selbst ist die Arbeit des Upstream-Projekts und seiner Mitwirkenden
(siehe [Credits](#credits)); dieser Fork bringt das Linux-Paket, den Launcher, die Geräteprofile, Linux-Optimierungen
für AMD-Grafikkarten und die deutschen Texte dazu und übernimmt Upstreams Releases. Probleme, die nur hier auftreten,
gehören in die [Issues](https://github.com/elkarbeenus/LakuenApe-pc-recomp/issues) dieses Repositorys.

### Funktionen

- **Ein AppImage, nichts zu installieren.** Es bringt eigenes Python, einen Compiler und die Laufzeitbibliotheken mit,
  daher ist das schreibgeschützte System von SteamOS kein Hindernis.
- **Erkennt dein Gerät bei jedem Start** und wählt passende Einstellungen; der Startbildschirm zeigt, was erkannt wurde
  und womit das Spiel startet. Deine eigenen Einstellungen haben immer Vorrang.
- **Ein Fenster für alles nach dem Bauen:** Spielen, deine Spielzeit und eine einzige Frage, wenn es ein neues Release
  gibt. **Aktualisieren** lädt es, prüft es und bringt auch dein Spiel auf den neuen Stand.
- **Sicherer Modus nach einem Absturz:** Endet das Spiel mit einem Fehler, kommt der Startbildschirm zurück und bietet
  einen Start mit den Einstellungen an, die die meisten Abstürze vermeiden (Replay-Threads, Frame Generation und FSR
  aus), dazu einen Knopf zu den Logs. Deine Einstellungsdatei bleibt unverändert.
- **Linux-Optimierungen für AMD-Grafikkarten:** Mesas Submit-Thread auf PCs mit 12 oder mehr logischen Prozessoren, und
  die GPU des Steam Decks läuft beim Spielen im Höchsttakt-Modus (etwa 1300 statt 1040 MHz).
- **Steam Gaming Mode:** Füge das AppImage als Nicht-Steam-Spiel mit `--play` hinzu, dann startet es direkt ins Spiel.
- **Nach dem Bauen:** Standby oder Herunterfahren, für einen Build über Nacht (mit einer Minute zum Abbrechen).
- **Der Build läuft mit niedriger Priorität**, damit der PC währenddessen nutzbar bleibt.
- **Deutsch, Englisch, Russisch und Chinesisch** im Setup und im Einstellungsmenü des Spiels.
- Alles, was Upstream mitbringt: AMD FSR 3.1 und FSR 4, Frame Generation, Shader-Vorkompilierung vor dem ersten Start,
  Leistungs-Presets, Amiibo aus deinen eigenen Tag-Dateien, lokaler Koop mit einem zweiten Controller, Stile für
  Tastensymbole, Anti-Lag 2, 16:10 und Ultrawide und mehr.

### Installieren und spielen

1. Lade `LakuenApeRecomp-<version>-x86_64.AppImage` aus dem
   [neuesten Release](https://github.com/elkarbeenus/LakuenApe-pc-recomp/releases/latest) herunter.
2. Mach es ausführbar (Rechtsklick > Eigenschaften > Ausführbar, oder `chmod +x`) und starte es. Auf einem Steam Deck
   oder einem SteamOS-PC geht das im Desktop-Modus.
3. Wähle deine `.nup`-Datei (oder die ExeFS- und RomFS-Ordner) und einen Installationsordner mit etwa 15 GB freiem Platz
   auf einer SSD und starte den Build. Das dauert einmalig eine Weile; **Nach dem Bauen** kann den PC danach schlafen
   legen.
4. Drück **Spielen**. Ab dann öffnet das AppImage direkt das Spiel.

**Voraussetzungen:** eine x86-64-CPU mit AVX2, Linux 6.7 oder neuer (SteamOS 3.8 reicht), ein Vulkan-1.3-Treiber und
16 GB Arbeitsspeicher.

**Steam (Gaming Mode):** Füge das AppImage im Desktop-Modus als Nicht-Steam-Spiel hinzu und setze die Startoption auf
`--play`. Dann startet es das Spiel ohne Setup-Fenster und zeigt das Fenster nur, um nach einem neuen Release zu fragen
oder nach einem Absturz. Steam zählt das Spiel als laufend, bis es endet.

**Updates:** Gibt es ein neues Release, fragt der Startbildschirm einmal nach. **Aktualisieren** lädt das neue AppImage
neben das alte, prüft es gegen die `SHA256SUMS.txt` des Releases, startet es und lässt es dein Spiel aktualisieren.
**Spielen** behält erst mal die aktuelle Version. Spielstände und Einstellungen bleiben, wo sie sind.

### Geräte

Das Gerät wird bei jedem Start an Firmware, CPU, Arbeitsspeicher und Grafikkarte erkannt.

| Gerät | Erkannt an | Einstellungen |
|---|---|---|
| PC mit AMD-Karte bis 8 GB oder bis 16 GB Arbeitsspeicher (etwa Ryzen 7 5800X3D + RX 6600 XT) | Arbeits- und Grafikspeicher | Full HD 1920×1080, AMD FSR 4 (FSR 3.1, wo FSR 4 nicht läuft), 60 FPS, durch Frame Generation 2x als 120 angezeigt |
| Lenovo Legion Go S | Firmware oder Ryzen Z2 Go | 1280×800, per FSR auf 1920×1200 hochskaliert, 40 FPS, durch Frame Generation 2x als 80 angezeigt, leichtere Schatten und Spiegelungen |
| Steam Deck (LCD und OLED) | Firmware oder APU | 1280×800, 40 FPS, leichtere Schatten und Spiegelungen, GPU im Höchsttakt-Modus |
| Jeder andere PC | | die Standardwerte des Spiels oder das Leistungs-Preset, das du wählst |

Ein Profil füllt nur Einstellungen aus, die du nicht selbst gesetzt hast: Was du im Spielmenü änderst, hat Vorrang, und
Zurücksetzen bringt den Wert des Profils zurück. Wo ein Profil nichts festlegt, greift das Leistungs-Preset, das du
wählst. In der Einstellungsdatei im Installationsordner wählt `device_profile` ein Profil von Hand oder schaltet es mit
`desktop` ab; die Beispiel-Einstellungsdatei in diesem Repository listet alle Werte auf.

### Tipps

- **Das Bild wirkt körnig:** Probier im Menü unter Anzeige den Upscaler *AMD FSR 3.1* oder *AMD FSR 4*, die
  Szenenauflösung *voll* und eine andere Schärfe. FSR 4 braucht AMDs Bibliothek und eine RX-9000-Karte; überall sonst
  nimmt das Spiel stattdessen FSR 3.1.
- **Monitore mit hoher Bildwiederholrate:** Frame Generation braucht einen Bildschirm mit mindestens der doppelten
  Bildrate des Spiels. Ab 180 Hz zeigt Frame Generation 3x die 60 FPS als 180 an.
- **Abstürze:** Nutze auf dem Startbildschirm **Im sicheren Modus spielen**. Läuft das, stell die Einstellungen im Menü
  eine nach der anderen zurück, um die zu finden, die abstürzt. Die Logs (**Logs öffnen**) enthalten die letzten fünf
  Starts.
- **AMD unter Linux:** Upstream hat in 0.5.4 die Replay-Threads für dedizierte AMD-Karten mit RADV eingeschaltet (bis zu
  30 % mehr FPS); GPU-Hänger unter RADV sind bei Upstream noch offen, dafür gibt es den sicheren Modus.

### Für Entwickler

Die Tabelle und die Liste der geänderten Dateien stehen oben im [englischen Teil](#for-developers). Kurz: Alles liegt
auf dem Branch `linux-appimage`, jeder Push baut und veröffentlicht ein Release, und jede Änderung des Forks bleibt ein
eigener Commit über Upstream.

---

## Credits

LaküenApeRecomp would not exist without the people whose work it is built on. / LaküenApeRecomp gäbe es ohne die
Menschen nicht, auf deren Arbeit es aufbaut:

- **The upstream recompilation project by [Lucas-blip-png](https://github.com/Lucas-blip-png) and its contributors**:
  the lifter, the runtime, the Switch 2 graphics front end, the shader lowering and the movie decoder are all theirs.
- **[TotK Recomp](https://github.com/valentderah/totk-pc-recomp) by valentderah**, the base the upstream project grew
  from, and the projects it builds on: [LAS Recomp](https://github.com/peiikai/LASRecomp),
  [MacNativeGames](https://github.com/ly05010419/MacNativeGames), [nxnative](https://github.com/seedds/nxnative),
  [SavageWindRecomp](https://github.com/Revivedx/SavageWindRecomp), [Ryujinx](https://github.com/Ryujinx/Ryujinx),
  [deko3d](https://github.com/devkitPro/deko3d) and [hactool](https://github.com/SciresM/hactool).
- **[Eglantine](https://git.eden-emu.dev/Franseven/PokeDinner-a-Eglantine-Fork)** (Eden Emulator Project) for the
  Ampere-to-Maxwell shader lowering and its Switch 2 notes, and [Mesa NAK](https://gitlab.freedesktop.org/mesa/mesa) for
  the encodings both build on.
- **[GRAnimated](https://github.com/GRAnimated)** for the game's symbols and research.
- **evolis-game** for the low-spec options, and **roverdrubber**, **AngeloAscheri**, **wrothgaril** and everyone else
  whose pull requests and reports went into upstream's releases.
- **The Longshot and HeyListen forks**, whose Steam Deck GPU clock and RADV submit thread measurements (via
  [LaküenRecomp](https://github.com/elkarbeenus/LakuenRecompBuilder)) led to this fork's Linux tuning.
- **[libvpx](https://chromium.googlesource.com/webm/libvpx)** for the movies, **[Switchbrew](https://switchbrew.org)** and
  the Switch homebrew community.
- **AMD FidelityFX**, Hookshot and Longshot for the FSR 3.1, FSR 4 and Anti-Lag paths.

Every project whose code is used here, with its license and the exact commit, is listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md); the upstream credits are in
[docs/upstream-readme.md](docs/upstream-readme.md#credits-and-origin). / Jedes Projekt, dessen Code hier verwendet wird,
steht mit Lizenz und genauem Commit in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License / Lizenz

LaküenApeRecomp as a whole is under the [GNU GPL v3 or later](LICENSE), as upstream, because it includes Eglantine's
GPL shader lowering. The files that came from TotK Recomp keep their [MIT License](LICENSE-MIT), and third-party code
keeps its own license ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)).

LaküenApeRecomp steht als Ganzes, wie Upstream, unter der [GNU GPL v3 oder später](LICENSE), weil es Eglantines
GPL-Shader-Lowering enthält. Die Dateien aus TotK Recomp behalten ihre [MIT-Lizenz](LICENSE-MIT), Code Dritter behält
seine eigene Lizenz.

This project is not affiliated with or endorsed by Nintendo. It contains no game code or assets. / Dieses Projekt steht
in keiner Verbindung zu Nintendo und wird nicht von Nintendo unterstützt. Es enthält keinen Spielcode und keine
Spielinhalte.
