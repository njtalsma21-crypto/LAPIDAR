# LAPIDAR - Stand 29.12.2026

Lap-Steel-Gitarre, Hawaii der 30er, alt und etwas dreckig, mit Begleitung, die dem gehaltenen Akkord folgt. Bisher: Klangskizze (abgenommen: "geil") und GUI-Entwurf. Noch kein Plugin-Code.

## Naechste Schritte
1. Sein Urteil zum GUI-Entwurf (`docs/gui.jpg`).
2. Seine Aufnahmen mit dem Metallrohr, zuerst nur die G-Saite, Hals und Steg (Ordner LAPSTEEL REC auf dem Desktop). Pro Saite: Toene Bund 3 5 7 9 12 15 ausklingen lassen; Slides 5-6 6-5 5-7 7-5 5-9 9-5 5-12 12-5, je langsam und schnell; Rohr-Vibrato Bund 7 und 12; dazu eine Datei Geraeusche. Auf Scheppern pruefen, erst dann alle Saiten.
3. Offen: hat er eine Akustikgitarre fuer kurze Akkordschlaege?
4. Plugin auf Basis von MOLLOCH (`dsp/band.h`: Muster, HOLD). Zuerst die Ablaeufe auf `main` legen, dann der erste PR mit [major].

## Klang (gemessen an seiner Vorlage)
- 81 BPM. Gitarre: kurzer Akkord auf JEDEM Schlag, rund 190 ms, dann gestoppt, Lage MIDI 47 bis 60, kaum etwas ueber 300 Hz ausser dem Anschlag. Bass: eigener runder Ton ueber zwei Schlaege, faellt rund 9 dB/s.
- Steel: ueber 4 kHz fast nichts, Amp leicht ueberfahren, oft zwei Toene, die 75 ms nacheinander kommen. Rutscher meist 1 bis 2 Halbtoene in rund 100 ms, lange selten. Vibrato 5,4 Hz, rund 30 Cent, erst nach etwa 0,8 s.
- `sound/sketch.py` rechnet die Skizze aus den MOLLOCH-Toenen (Repo daneben), `sound/measure.py DATEI` misst Schlag fuer Schlag. Seine Vorlage und die Rohaufnahmen gehoeren nie ins Repo.

## Bedienung (Entwurf)
- WHEEL: VIBRATO oder BAR. In BAR ist das Mod-Rad das Metallrohr: Taste schlaegt an, Rad schiebt den Ton stufenlos, Wackeln ergibt Vibrato. MAGNET zieht auf die Toene der Tonart. STRINGS: 1, 2 oder 3 Saiten.
- Sechs Titel der Jukebox = Begleitmuster, HOLD wie MOLLOCH. GUITAR und BASS = Lautstaerke der Begleiter. DIRT von edel bis alt, ab Werk alt.
- Links (unter C3) der Akkord, rechts die Melodie.

## GUI
- Hawaii: Koa-Tresen, Bambusrahmen, dunkles meerblaues Perlmutt-Zelluloid, Neonschild mit Palme, Blueten, Palmenszene in den Korpus geaetzt. Einzige Leuchtfarbe: Neon-Tuerkis. Das Rohr liegt, wo der Ton ist.
- `design/scene.py OUT.exr PROZENT SAMPLES [x y w h]` rechnet das Bild (pip: bpy opencv-python-headless scipy pillow OpenEXR), `design/post.py IN.exr OUT.png` Rauch, Schein, Farben.
- Fuers Plugin noch noetig: jedes bewegte Teil einzeln (Regler je Stellung, Rohr, Tasten, Schalter, Neon an/aus).

## Entscheidungen
- Name LAPIDAR (sein Vorschlag). Websuche: kein Plugin oder Geraet mit dem Namen gefunden; Markenregister nicht geprueft.
