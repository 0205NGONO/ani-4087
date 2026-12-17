#include "NKAudio/NkAudio.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::audio;

namespace {

struct Rms {
    double left;
    double right;
};

bool RendreRms(AudioEngine& engine, const AudioSample& sample,
               float x, float y, float z, bool positional, Rms& result) {
    VoiceParams params;
    params.looping = true;
    params.source3d.position[0] = x;
    params.source3d.position[1] = y;
    params.source3d.position[2] = z;
    params.source3d.positional = positional;
    params.source3d.minDistance = 0.5f;
    params.source3d.maxDistance = 20.f;
    const AudioHandle voice = engine.Play(sample, params);
    if (!voice.IsValid())
        return false;

    double leftSquares = 0.0, rightSquares = 0.0;
    int32 rendered = 0;
    std::array<float32, 512> buffer{};
    while (rendered < 48000) {
        const int32 frames = std::min(256, 48000 - rendered);
        engine.RenderToBuffer(buffer.data(), frames, 2);
        for (int32 frame = 0; frame < frames; ++frame) {
            leftSquares += buffer[frame * 2] * buffer[frame * 2];
            rightSquares += buffer[frame * 2 + 1] * buffer[frame * 2 + 1];
        }
        rendered += frames;
    }
    engine.Stop(voice);
    result = {std::sqrt(leftSquares / rendered),
              std::sqrt(rightSquares / rendered)};
    return true;
}

}

bool MesurerPluieSpatialisee() {
    AudioEngineConfig config;
    config.backend = AudioBackendType::NULL_OUTPUT;
    config.sampleRate = 48000;
    config.bufferSize = 256;
    AudioEngine& engine = AudioEngine::Instance();
    if (!engine.Initialize(config))
        return false;
    engine.SetListenerPosition(0.f, 0.f, 0.f);
    engine.SetListenerOrientation(0.f, 0.f, -1.f, 0.f, 1.f, 0.f);

    AudioSample rain = AudioGenerator::GenerateNoise(
        4.f, WaveformType::NOISE_PINK, 48000, 0.2f);
    if (!rain.IsValid()) {
        engine.Shutdown();
        return false;
    }

    const struct Position { const char* name; float x, y, z; } positions[] = {
        {"gauche", -2.f, 0.f, 0.f},
        {"devant", 0.f, 0.f, -2.f},
        {"droite", 2.f, 0.f, 0.f}
    };
    std::ofstream report("mesures.txt");
    if (!report) {
        engine.Shutdown();
        AudioLoader::Free(rain);
        return false;
    }
    report << std::fixed << std::setprecision(6);
    for (const Position& position : positions) {
        for (int positional = 1; positional >= 0; --positional) {
            Rms rms{};
            if (!RendreRms(engine, rain, position.x, position.y, position.z,
                           positional == 1, rms)) {
                engine.Shutdown();
                AudioLoader::Free(rain);
                return false;
            }
            report << position.name << ' ' << positional << " : "
                   << rms.left << " x " << rms.right << '\n';
        }
    }
    engine.Shutdown();
    AudioLoader::Free(rain);
    return true;
}
