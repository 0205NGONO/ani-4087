#include "NKAudio/NkAudio.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <thread>

using namespace nkentseu::audio;

bool PremierSon() {
    AudioEngineConfig config;
    config.sampleRate = 48000;
    config.bufferSize = 256;
    AudioEngine& engine = AudioEngine::Instance();
    if (!engine.Initialize(config))
        return false;

    AudioSample sample = AudioGenerator::GenerateTone(
        440.f, 1.f, WaveformType::SINE, 48000, 0.8f);
    if (!sample.IsValid()) {
        engine.Shutdown();
        return false;
    }

    std::ofstream report("demarrage.txt");
    if (!report) {
        engine.Shutdown();
        AudioLoader::Free(sample);
        return false;
    }
    report << "dorsal : " << engine.GetBackendName() << '\n'
           << "frequence : " << engine.GetSampleRate() << '\n'
           << "tampon : " << engine.GetBufferSize() << '\n'
           << "latence : " << engine.GetLatencyMs() << " ms\n";
    const AudioHandle voice = engine.Play(sample);
    if (!voice.IsValid()) {
        engine.Shutdown();
        AudioLoader::Free(sample);
        return false;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    engine.Shutdown();
    AudioLoader::Free(sample);
    return true;
}
