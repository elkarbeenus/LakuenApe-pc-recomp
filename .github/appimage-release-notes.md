**LaküenApeRecomp** is a personal fork of a static recompilation project for Linux and SteamOS: one AppImage that builds the game from your own dump on a desktop PC, the Steam Deck and the Legion Go S. It is not the official project; all of the recompilation work is the upstream project's and its contributors'. **The package holds no game data.**

*Deutsch weiter unten.*

### New in this release

- **Upstream 0.5.0 to 0.5.4:** shader pipelines precompiled before the first start, performance presets, amiibo from your own tag files, a Player 2 controller for local co-op, button prompt styles (Nintendo, Xbox, PlayStation), Chinese, many fewer stalls, and the replay threads on for discrete AMD cards on RADV (up to 30 % more fps).
- **Safe mode after a crash (new in this fork):** when the game ends with an error, the start screen comes back and offers **Play in safe mode**: one run with replay threads, frame generation and FSR off, without touching your settings file. **Open logs** opens the log folder for a report.
- **Linux tuning for AMD GPUs (new in this fork):** Mesa's submit thread on RADV from 12 logical processors (the 5800X3D has 16), and on the Steam Deck the GPU held at amdgpu's peak power state while the game runs (about 1300 instead of 1040 MHz). `radv_submit_thread = 0` and `gpu_clock = 0` in the settings file turn them off.
- **Handheld profiles:** the Steam Deck and Legion Go S profiles no longer set the console's handheld mode, which upstream found can crop the picture; lighter shadows and reflections and compressed textures take its place.
- **German** covers every new menu row and setup text.
- The settings file has a new name upstream; your existing settings are copied over once at the first start.

### Use it

1. Download `LakuenApeRecomp-<version>-x86_64.AppImage`, make it executable (`chmod +x`, or Properties > Executable) and start it; on a Steam Deck or a SteamOS PC from Desktop Mode. No system packages are needed.
2. Pick your `.nup` file or the ExeFS and RomFS folders, and an install folder with about 15 GB free. **When done** can put the computer in standby or shut it down after the build.
3. Press **Play**. From then on the AppImage opens on the game, with play time, updates and safe mode. For Steam, add it as a non-Steam game with the launch option `--play`.

Already installed? Start your current AppImage and press **Update**; it downloads this release and updates the game by itself.

Requirements: x86-64 with AVX2, Linux 6.7 or later (SteamOS 3.8 qualifies), a Vulkan 1.3 driver, 16 GB of RAM.

---

### Neu in diesem Release

- **Upstream 0.5.0 bis 0.5.4:** Shader-Pipelines werden vor dem ersten Start vorkompiliert, Leistungs-Presets, Amiibo aus deinen eigenen Tag-Dateien, ein Controller für Spieler 2 im lokalen Koop, Stile für Tastensymbole (Nintendo, Xbox, PlayStation), Chinesisch, deutlich weniger Ruckler, und die Replay-Threads sind für dedizierte AMD-Karten mit RADV an (bis zu 30 % mehr FPS).
- **Sicherer Modus nach einem Absturz (neu in diesem Fork):** Endet das Spiel mit einem Fehler, kommt der Startbildschirm zurück und bietet **Im sicheren Modus spielen** an: ein Start ohne Replay-Threads, Frame Generation und FSR, ohne deine Einstellungsdatei anzufassen. **Logs öffnen** öffnet den Log-Ordner für eine Meldung.
- **Linux-Optimierungen für AMD-Grafikkarten (neu in diesem Fork):** Mesas Submit-Thread unter RADV ab 12 logischen Prozessoren (der 5800X3D hat 16), und auf dem Steam Deck läuft die GPU beim Spielen im Höchsttakt-Modus von amdgpu (etwa 1300 statt 1040 MHz). `radv_submit_thread = 0` und `gpu_clock = 0` in der Einstellungsdatei schalten sie ab.
- **Handheld-Profile:** Die Profile für Steam Deck und Legion Go S setzen nicht mehr den Handheld-Modus der Konsole, der laut Upstream das Bild abschneiden kann; stattdessen gibt es leichtere Schatten und Spiegelungen und komprimierte Texturen.
- **Deutsch** deckt alle neuen Menüeinträge und Setup-Texte ab.
- Die Einstellungsdatei hat bei Upstream einen neuen Namen; deine bisherigen Einstellungen werden beim ersten Start einmal übernommen.

### So geht's

1. Lade `LakuenApeRecomp-<version>-x86_64.AppImage` herunter, mach es ausführbar (`chmod +x` oder Eigenschaften > Ausführbar) und starte es; auf einem Steam Deck oder SteamOS-PC im Desktop-Modus. Es braucht keine Systempakete.
2. Wähle deine `.nup`-Datei oder die ExeFS- und RomFS-Ordner und einen Installationsordner mit etwa 15 GB freiem Platz. **Nach dem Bauen** kann den Computer danach in Standby schicken oder herunterfahren.
3. Drück **Spielen**. Ab dann öffnet das AppImage direkt das Spiel, mit Spielzeit, Updates und sicherem Modus. Für Steam füge es als Nicht-Steam-Spiel mit der Startoption `--play` hinzu.

Schon installiert? Starte dein aktuelles AppImage und drück **Aktualisieren**; es lädt dieses Release und aktualisiert das Spiel von selbst.

Voraussetzungen: x86-64 mit AVX2, Linux 6.7 oder neuer (SteamOS 3.8 reicht), ein Vulkan-1.3-Treiber, 16 GB Arbeitsspeicher.
