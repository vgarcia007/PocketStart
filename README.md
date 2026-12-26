# PocketStart

Ein deutscher Launcher für den **PocketGo V1 (2019)**. Große Schrift, fünf Spiele pro Seite und deine Favoriten direkt beim Einschalten.

| Favoriten | Alle Spiele | Spiele eines Systems |
|---|---|---|
| ![Favoriten](docs/favoriten.png) | ![Systemauswahl](docs/systeme.png) | ![GBA](docs/spiele.png) |

*Am PC mit dem Menücode und Beispieldaten gerendert. Die Schrift kann auf dem Gerät leicht abweichen.*

## Installation

[**PocketStart.zip herunterladen**](https://github.com/vgarcia007/PocketStart/releases/latest/download/PocketStart.zip)

Für die ältere Miyoo-Firmware mit GMenu2X, SDL 1.2 und uClibc. Die vorhandenen Emulatoren und ROMs bleiben auf der Karte. Das Paket enthält nur den Launcher, das Startskript und die Schrift.

1. PocketGo ausschalten und die SD-Karte im Kartenleser öffnen. Auf **main** findest du die Ordner `apps`, `emus`, `roms` und `gmenu2x`. Falls diese fehlen, hier stoppen.
2. Den Ordner `gmenu2x` auf dem Computer sichern. Auf der Karte die **Datei** `gmenu2x/gmenu2x` in `gmenu2x.original` umbenennen. Existiert `gmenu2x.original` bereits, diese Sicherung behalten.
3. ZIP entpacken. Den Unterordner `apps/pocketstart` nach `main/apps/` kopieren. Die Datei `gmenu2x/gmenu2x` aus der ZIP nach `main/gmenu2x/` kopieren. Die vorhandenen Ordner behalten.
4. Karte sicher auswerfen, einsetzen und einschalten.

## Dein erster Favorit

Drücke **B** für „Alle Spiele“. Wähle mit **A** ein System, markiere ein Spiel und drücke **X**. Mit zweimal **B** kommst du zurück zu den Favoriten. **A** startet das Spiel im passenden Emulator.

| Taste | Funktion |
|---|---|
| ↑ ↓ | Einen Eintrag weiter |
| ← → | Fünf Einträge springen |
| A | Öffnen oder spielen |
| B | Zurück oder zwischen Favoriten und Systemen wechseln |
| X | Favorit setzen oder entfernen |
| Start | Ausschalten mit Bestätigung |
| Select | Im Launcher zum ursprünglichen GMenu2X wechseln |

PocketStart sucht Spiele direkt in den Systemordnern, etwa `roms/GB`, `roms/GBC` und `roms/GBA`. Die Emulatorpfade sind in `pocket.c` festgelegt. Die Batterieanzeige schätzt den Ladestand aus der Spannung.

## Zurück zum Original

Eine leere Datei namens `disable-pocket` ohne Endung direkt auf **main** anlegen. Zum dauerhaften Entfernen die Startdatei `gmenu2x/gmenu2x` durch die gesicherte Originaldatei ersetzen. Deine Favoriten stehen in `apps/pocketstart/stars.txt`.

## Selbst kompilieren

Mit Zig 0.13.0 und eingehängter Systempartition im Projektordner `bash build /pfad/zu/rootfs` ausführen. Die erzeugte Datei `pocket` gehört nach `apps/pocketstart/`.
