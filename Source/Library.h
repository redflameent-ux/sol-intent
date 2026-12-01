#pragma once
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_data_structures/juce_data_structures.h>
#include <memory>
#include <vector>

// =====================================================================================
//  The instrument library.
//
//  A library is a folder. Inside it, every folder that holds audio files is one
//  instrument. A folder with no audio of its own is a pack, and the folders inside it
//  are its instruments:
//
//      Library/
//          Crystal Bowls (Chromatic)/   C3.wav  C#3.wav ...         <- instrument
//              Swells/                  C3.wav ...                  <- extra articulation
//          Koshi Chimes/                                            <- pack
//              Koshi Terra/             strike1.wav ...             <- instrument
//
//  Mapping (root notes, key ranges, velocities, articulations) is read from note names
//  in the file names, or from instrument.json in the folder, which the plugin's MAP
//  screen writes. Nothing needs rebuilding to add instruments.
// =====================================================================================

namespace sol
{

// ---- mapping only (no audio): what instrument.json holds and the MAP screen edits
struct ZoneSpec
{
    juce::String file;          // relative to the instrument folder, e.g. "Swells/C3.wav"
    int root = 60;
    int lo = -1, hi = -1;       // -1 = work it out from the neighbouring roots
    int velLo = 0, velHi = 127;
    float gainDb = 0.0f;
    float cents = 0.0f;         // fine tuning of this one recording, if it's a little sharp or flat
    float startSec = 0.0f;      // where playing starts, to skip silence at the top of a recording
};

struct ArticulationSpec
{
    juce::String name;
    std::vector<ZoneSpec> zones;
};

struct InstrumentSpec
{
    juce::String name;
    bool letRing = true;
    float tuning = 440.0f;      // the A the instrument was tuned to: 440, or 432 for many crystal bowls
    std::vector<ArticulationSpec> articulations;
};

// the real pitch of a recording at its root key, in Hz
inline float rootFrequency (int rootNote, float tuningA4, float cents)
{
    return tuningA4 * std::pow (2.0f, ((float) (rootNote - 69) + cents / 100.0f) / 12.0f);
}

// ---- loaded, playable
struct Zone
{
    juce::String fileName;
    juce::AudioBuffer<float> audio;     // always 2 channels
    // the same recording filtered and halved again and again (1/2, 1/4, 1/8 rate), so playing it
    // faster - a higher note, or a 96 kHz file in a 48 kHz session - never folds back as harsh noise
    std::vector<juce::AudioBuffer<float>> octaves;
    double sampleRate = 44100.0;
    void buildOctaves();
    float rootHz = 261.63f;             // what the recording really sounds at its root key (tuning included)
    int startSample = 0;                // where playing starts (silence at the top skipped)
    int rootNote = 60, loKey = 60, hiKey = 60, loVel = 0, hiVel = 127;
    float gain = 1.0f;
};

struct Articulation
{
    juce::String name;
    std::vector<Zone> zones;
    int lowestKey = 60, highestKey = 60;

    const Zone* findZone (int note, int velocity, unsigned int rrCounter) const;
    bool hasRootAt (int note) const;
};

struct Instrument
{
    juce::String name, category;
    juce::File folder;                  // empty for the built-in demo
    std::vector<Articulation> articulations;
    bool letRingDefault = true;
    float tuning = 440.0f;

    const Articulation* get (int index) const;   // clamped; nullptr if none
    int numArticulations() const { return (int) articulations.size(); }
};

using InstrumentPtr = std::shared_ptr<const Instrument>;

struct InstrumentInfo
{
    juce::String name, category;
    juce::File folder;                  // empty = built-in demo
    bool isDemo() const { return folder == juce::File(); }
    bool isFactory() const;             // one of the sounds that come with the plugin or an expansion (read-only)
};

namespace Library
{
    juce::File defaultLibraryFolder();
    juce::File factoryFolder();                     // the sounds the installer puts in (shared by every user)
    juce::File expansionsFolder();                  // add-on sound packs, each installed separately
    juce::File getLibraryFolder();                  // shared by every copy of the plugin
    void setLibraryFolder (const juce::File&);
    void ensureLibraryExists (const juce::File&);
    juce::File presetFolder();
    juce::String getSetting (const juce::String& key);               // small per-computer settings
    void setSetting (const juce::String& key, const juce::String& value);

    std::vector<InstrumentInfo> scan (const juce::File& root);

    InstrumentSpec describe (const InstrumentInfo&);                 // mapping without loading audio
    void fillAutoRanges (ArticulationSpec&);                         // turns -1 ranges into real ones
    bool writeSpec (const juce::File& folder, const InstrumentSpec&);
    InstrumentPtr load (const InstrumentInfo&, juce::AudioFormatManager&, juce::String& errorOut);
    InstrumentPtr makeDemoBowl();

    // How recordings are laid on the keyboard when imported:
    //  Auto      - files with a note in the name spread across nearby keys (re-pitched);
    //              files without one get one key each, played exactly as recorded
    //  OnePerKey - every file gets exactly one key, never re-pitched (drums, chimes, one-shots)
    //  Spread    - every file spreads across nearby keys (tuned recordings)
    enum class ImportMode { Auto, OnePerKey, Spread };

    // maps files by their names; files with no note go on free keys from C3 up
    ArticulationSpec autoMapFiles (const juce::String& name, const juce::File& instFolder,
                                   const juce::Array<juce::File>& files, const std::vector<int>& takenKeys = {},
                                   ImportMode mode = ImportMode::Auto);
    bool anyNamedNotes (const juce::Array<juce::File>& files);   // does any file name contain a note?
    juce::Array<juce::File> audioFilesIn (const juce::File& folder);

    // makes "Library/<name>" with an empty mapping; returns the folder
    juce::File createInstrument (const juce::String& name);

    int parseNoteFromName (const juce::String& fileNameWithoutExt, int middleCOctave = 3);
    bool isAudioFile (const juce::File&);
}

juce::String noteName (int midiNote);   // 60 -> "C3"

} // namespace sol
