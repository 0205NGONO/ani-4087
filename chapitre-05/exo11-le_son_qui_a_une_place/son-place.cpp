#include "NKAudio/NkAudio.h"

using namespace nkentseu::audio;

AudioSample CreerPluie() {
    return AudioGenerator::GenerateNoise(
        4.f, WaveformType::NOISE_PINK, 48000, 0.2f);
}

AudioHandle JouerPluieALaFenetre(AudioEngine& engine,
                                 const AudioSample& pluie) {
    VoiceParams params;
    params.looping = true;
    params.source3d.position[0] = -1.98f;
    params.source3d.position[1] = 1.40f;
    params.source3d.position[2] = -0.90f;
    params.source3d.minDistance = 0.5f;
    params.source3d.maxDistance = 12.f;
    params.source3d.rolloffFactor = 1.f;
    params.source3d.positional = true;
    return engine.Play(pluie, params);
}

void PlacerAuditeur(AudioEngine& engine, float x, float y, float z,
                    float forwardX, float forwardY, float forwardZ) {
    engine.SetListenerPosition(x, y, z);
    engine.SetListenerOrientation(
        forwardX, forwardY, forwardZ, 0.f, 1.f, 0.f);
}
