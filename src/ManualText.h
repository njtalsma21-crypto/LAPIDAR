/* The offline manual of LAPIDAR */
#pragma once
#include "SwtdHelp.h"

static const swtd::ManLine kManual[] = {
    { 'P', "An old lap steel guitar in a beach bar after midnight, and two people behind it who play the rhythm. Real strings, a bar of steel, a tired amp.", "" },
    { 'H', "A song in 10 seconds", "" },
    { 'R', "STEP 1 Load it", "Put LAPIDAR on an instrument track. It's under the maker swtdr34mz." },
    { 'R', "STEP 2 Left hand", "Hold a chord below C3: guitar and bass play it, in time with your song. While the song stands still they play on their own." },
    { 'R', "STEP 3 Right hand", "Play the melody from C3 up. Hold one key and press the next: the bar slides there." },
    { 'R', "STEP 4 Wait", "Let a long note stand. After a moment the bar begins to roll." },
    { 'R', "Names", "C3 is the middle C (MIDI 60). FL Studio calls it C5, some others C4." },
    { 'H', "The left hand", "" },
    { 'R', "One key", "A major chord. With the key three above it: minor. With the one ten above it: a seventh. More keys: exactly your chord." },
    { 'R', "The six cards", "Six rhythms. SWING moves the off beats, LOOSE makes the two of them human." },
    { 'R', "Your song is fast?", "Each rhythm has the tempo it belongs to. In a fast song the two count half as fast, still in time." },
    { 'R', "HOLD", "They play on when you let go. Without HOLD they stop with your hand." },
    { 'R', "SOLO", "No rhythm, the whole keyboard is the steel guitar." },
    { 'R', "Where the melody begins", "At C3. Click the display to move it." },
    { 'H', "The bar", "" },
    { 'R', "SLIDE", "Every note comes from a little below." },
    { 'R', "GLIDE", "How long the way takes from a held note to the next." },
    { 'R', "WHEEL on BAR", "The mod wheel is the bar. Hold a note and push: up to an octave higher, without a new pick. With MAGNET on it settles on a note that fits." },
    { 'R', "STRINGS", "One string, or two or three that follow the chord." },
    { 'R', "Pitch wheel, pressure", "Two semitones up and down. Pressure rolls the bar, like the mod wheel on VIBRATO." },
    { 'R', "MPE", "Every finger bends its own string. SPREAD lays them from left to right." },
    { 'H', "The amp", "" },
    { 'R', "DIRT", "All the way down: clean. The first sound has it at three quarters, that is the old record." },
    { 'R', "TREMOLO, SPRING, ROOM", "The amp's sway, its spring, and the room around all three." },
    { 'H', "Good to know", "" },
    { 'R', "Right click", "On a knob: your DAW's menu and MIDI learn." },
    { 'R', "Double click", "On a knob: its first value. Ctrl or Cmd and a click: type a value." },
    { 'R', "A click on BAR, BAND or AMP", "Brings that part closer." },
    { 'R', "Your sounds", "SAVE keeps them in Documents/swtdr34mz/LAPIDAR/Presets. They stay through every update." },
    { 'P', "LAPIDAR by swtdr34mz.", "" },
    { 0, nullptr, nullptr }
};
