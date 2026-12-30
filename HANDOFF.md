# LAPIDAR - Stand 29.12.2026

Lap-Steel-Gitarre, Hawaii der 30er, alt und etwas dreckig, mit Begleitung (Gitarre und Bass), die dem gehaltenen Akkord folgt. Klangskizze, GUI, Spielweise, alle sechs Rhythmen und die HIGH-Taste sind abgenommen.

## Naechste Schritte
1. Freigegeben am 29.12.2026 ("kann raus"): 1.0 kommt von allein nach dem gruenen Build (Mac, Linux, Windows). Homepage: Entwurfs-PR mit `after-release`, der Postbote schaltet ihn frei, der Discord-Post folgt aus den Notizen.
2. Spaeter, als Update: echte Aufnahmen mit dem Metallrohr (Ordner LAPSTEEL REC auf dem Desktop), zuerst nur die G-Saite, Hals und Steg: Bund 3 5 7 9 12 15 ausklingen lassen; Slides 5-6 6-5 5-7 7-5 5-9 9-5 5-12 12-5, je langsam und schnell; Rohr-Vibrato Bund 7 und 12; eine Datei Geraeusche. Auf Scheppern pruefen, dann alle Saiten. Sie ersetzen Art 0 in `tools/sound/bank.py`.
3. Geprueft vor dem Release: unabhaengiger Pruefer (D im Neonschild neu, schwarzer Punkt weg, Texte), Zeichenzeit unter Windows 5 bis 18 ms pro Bild (`tools/paint_bench.cpp`), Name: Websuche ohne Fund, amtliche Register nicht direkt abgefragt.

## Code
- `dsp/base.h` Tonbank, Filter. `dsp/steel.h` das Rohr: Taste zu gehaltener Taste = Rutscher, die Saite wird dabei neu gezupft (`again()`: frisch = weich, verklungen = deutlich; schnelle Tasten, unter 0,19 s Abstand, auch kurz losgelassen: EIN durchgehender Slide mit einem Zupfen, `flowTo()`, das Rohr behaelt sein Tempo), unter 50 ms = Akkord, WHEEL auf BAR = Mod-Rad ist das Rohr (+12), MAGNET zieht auf Akkord oder Tonart, STRINGS = Saiten darunter. `dsp/band.h` Akkorde, sechs Rhythmen, Zusammenspiel mit dem Song. `dsp/lapidar.h` Amp, Tremolo, Feder, Raum, Pegel.
- SCALE und KEY (Menue des Displays): `Harmony::fit` in steel.h. Regel aus CHORD RUN / INSERT COIN (FOLLOW SMART): jede Taste behaelt ihren Ton der Song-Tonart, ein Akkordwechsel verschiebt nur beissende Toene um hoechstens einen Halbton. Weisse Tasten nie doppelt, schwarze immer der Halbton dazwischen (nie eine Wiederholung). Alle Skalen haben 7 Toene, jede Oktave gleich. KEY AUTO beginnt immer mit C/Am und wechselt nur, wenn die letzten 8 Akkorde klar woanders hingehoeren (vorher machte Dm oder F am Anfang aus dem H ein B: abgelehnt). Ein oder zwei Finger links: aus der Tonart ergaenzt (`finger()`, `pair()`), B = G7. Gebunden gespielt zaehlen nur die neuen Tasten (`take()`), sonst entstehen Mischklaenge. OCTAVE (Menue: Melody sounds) versetzt nur die Melodie, HIGH (Taste mit Lampe, fuer 37 Tasten) noch eine Oktave hoeher; ein gehaltener Ton behaelt seine Oktave (`Voice::oct`), der naechste gebundene rutscht hinauf. Eine gerechnete Ukulele gab es kurz, abgelehnt (klang nach Computer).
- Zwei weiche Schlaege der Begleitung (Ton 56, 57) waren nur ein Klopfen (Fehler in der Bank von MOLLOCH); neu gebaut am 30.12.2026, `lp_test` prueft es.
- Steel-Toene: `even()` in bank.py gleicht die Obertoene benachbarter Aufnahmen an (vorher bis 30 dB verschieden).
- Klang der Begleitung (`tools/sound/bank.py`): je 42 harte und weiche Toene vom Halstonabnehmer, Holzkorpus und Klangkurve schon eingerechnet; `some()` nimmt nie zweimal denselben. `Record` in lapidar.h: eine alte Platte ueber allem (Verdichtung, Saettigung, Grenze bei 4,7 kHz, Gleichlauf, etwas Staub). Alles soll EIN Klang sein, nichts nach Alleinunterhalter.
- Besser geht es nur mit echten Akkordschlaegen vom Gitarristen (kurz abgestoppt, mit Plektrum).
- `src/PluginProcessor.*` Huelle wie bei MOLLOCH (48 kHz innen, Ringpuffer). `src/PluginEditor.*` GUI: `panel.jpg`, darauf Lichter, Schalter, 3 x 48 Reglerbilder, Rohr. Masse wie in `tools/design/scene.py`.
- `tools/sound/bank.py ../molloch/res/tones` macht `res/tones`. `tools/sound/play.cpp` spielt eine Textdatei ab (Zeilen `t on n v`, `t off n`, `t set NAME WERT`, `t end`).

## Pruefen
- `cmake -B build -G Ninja -DLP_TOOLS=ON -DLP_FORMATS=VST3 && ninja -C build lp_test`, dann `xvfb-run lp_test shots` (Klang, Stimmung, Rhythmen, Schalter, Zustand, Bilder) und `lp_test fuzz 1`.

## Klang und Rhythmen (gemessen an drei Vorlagen: 80, 84 und 96 BPM)
- Gemeinsam: Zwischenschlag auf der Triole (0,65 bis 0,7 Schlaege nach dem Schlag), 8 bis 11 dB leiser, nicht jedes Mal. Bass zwischen C2 und B2, auf 1 Grundton, auf 3 die Quinte darunter; neuer Akkord mitten im Takt: zuerst sein Grundton. Griffe D3 bis E4, vier Saiten. Kurze Akkorde: nach rund 140 ms -10 dB.
- COCONUT WALK ist abgenommen ("perfekt"), steht auf Karte 1 und ist der Massstab: gleiches Tempo (Heimat 96), gleicher Klang, jede andere Karte eine andere Spielart: 2 Gitarre antwortet nur, 6 Ballade (Heimat 58, dicht: Triolen laufen durch). 3, 4 und 5 wurden abgelehnt (3 ohne erkennbare Art, 4 und 5 mit Akkorden auf dem Bass) und nach Recherche neu gebaut, am 29.12. abgenommen ("sehr gut"): 3 Island Strum (ab, ab-auf, auf-ab-auf, stark geswingt, offene Saiten, Schlag 3 gehoert dem Bass), 4 Walzer (Bass allein auf 1, zwei leichtere Akkorde, 4 Takte), 5 Tanzsaal-Rumba (ganz gerade; Bass 1, 3, 4; Gitarre auf 2-und und 4, dazwischen Schlaege auf gedaempfte Saiten = `k`).
- Jeder Rhythmus hat ein Heimattempo (`home`); ab dem 1,41-Fachen laeuft er halb so schnell, bleibt aber im Raster des Songs. LOOSE = wie menschlich: Anschlag mal tief zuerst, mal hoch, mal zusammen (`strum`, `harmonise`), kleines gemeinsames Schwanken (`sway`), nie zweimal dieselbe Steel-Aufnahme.
- Takt: passt die Karte nicht zum Takt des Songs (Walzer in 4/4), liegt ihre Eins unter dem ersten Akkord (`alien()`, `lay()`), sonst in den Takten des Songs. MIDI Learn kennt nur CC, keine Noten-Pads.
- Spielweise der Steel nach der vierten Vorlage (gemessen): zwei Saiten = Sexten, drei = Dreiklang, das Rohr schiebt den ganzen Griff parallel (`under()`); Rutscher 0,2 s (1 Bund) bis 0,5 s; Phrasenanfang einen ganzen Bund tiefer, kurz liegen, dann hoch, nie in Laeufen; Vibrato 5,3 Hz ab 0,3 s, 12 bis 34 Cent; Anschlag weich (10 bis 20 ms).
- Steel: ueber 4 kHz fast nichts, leicht ueberfahren, Vibrato 5,4 Hz erst nach 0,8 s. Vorlagen und Rohaufnahmen gehoeren nie ins Repo.

## GUI
- Einzige Leuchtfarbe: Neon-Tuerkis #28dcc8. Nach Aenderungen an der Szene: Zeilen aus `tools/design/jobs.txt` in `now.txt`, Branch `art/...` pushen, GitHub rechnet, Ergebnisse laden, `python3 tools/design/assets.py ORDNER [knobs]`.
