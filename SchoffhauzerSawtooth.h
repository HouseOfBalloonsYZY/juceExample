#pragma once
#include "SoundWave.h"

namespace fx
{
    class SchoffhauzerSawtooth : public SoundWave
    {
    public:
        SchoffhauzerSawtooth(float hertz, float sampleRate);

        float process() override;
        void setFrequency(float hertz, float sampleRate) override;

        // 0.0 (Sine) to 1.0 (Full Saw)
        void setCutoff(float normalizedCutoff) override;

    private:
        // Internal state for the feedback loop and filter
        float lastOutput_ = 0.0f;  // x[n-1]
        float filterHist_ = 0.0f;  // Filter memory for HF compensation

        // Pre-calculated coefficients to save CPU cycles in the process loop
        float baseScaling_ = 0.0f; // Pre-calculated Beta based on frequency
        float activeScaling_ = 0.0f; // Beta * cutoff
        float cutoff_ = 1.0f;      // User control parameter


        float dcComp_ = 0.0f;      // DC offset correction [cite: 70]
        float norm_ = 0.0f;        // Final gain normalization [cite: 61]
        float w_ = 0.0f;           // Normalized frequency [cite: 179]

        // Constants defined in the paper [cite: 48, 176]
        const float kA0 = 2.5f;
        const float kA1 = -1.5f;
    };
}