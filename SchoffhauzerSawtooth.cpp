#include "SchoffhauzerSawtooth.h"
#include "helper.h"

namespace fx
{
    SchoffhauzerSawtooth::SchoffhauzerSawtooth(float hertz, float sampleRate)
    {
        // Initialize the phasor and coefficients
        setFrequency(hertz, sampleRate);
        phasor_.setFrequency(hertz, sampleRate);
    }

    void SchoffhauzerSawtooth::setFrequency(float hertz, float sampleRate)
    {
        // 1. Calculate normalized frequency [cite: 171, 179]
        w_ = hertz / sampleRate;

        // 2. Calculate scaling amount (Beta) [cite: 37, 181]
        // Beta = 13 * (0.5 - w)^4
        float n = 0.5f - w_;
        scaling_ = 13.0f * n * n * n * n;

        // 3. Calculate DC compensation [cite: 70, 181]
        // DC = 0.376 - 0.752 * w
        dcComp_ = 0.376f - (0.752f * w_);

        // 4. Calculate normalization (Gamma) [cite: 61, 182]
        // Gamma = 1 - 2w
        norm_ = 1.0f - (2.0f * w_);

        // Update the underlying phasor frequency
        phasor_.setFrequency(hertz, sampleRate);
    }

    float SchoffhauzerSawtooth::process()
    {
        // 1. Get current phase from the phasor (0.0 to 1.0)
        float phase = phasor_();

        // 2. Frequency Modulation with Feedback [cite: 32, 188]
        // The paper uses sin(2 * pi * (phase + lastOutput * scaling))
        // Your sin7 likely handles 0-1 normalization, so we wrap the input.
        float modulation = phase + (lastOutput_ * scaling_);
        float currentSin = sin7(fx::wrap(modulation)); 
        
        // 3. Averaging for stability and anti-aliasing [cite: 32, 188]
        // x[n] = (x[n-1] + sin(...)) / 2
        float osc = (lastOutput_ + currentSin) * 0.5f;
        lastOutput_ = osc;

        // 4. High-Frequency Compensation Filter [cite: 49, 190]
        // out = a0 * x[n] + a1 * x[n-1]
        float filtered = (kA0 * osc) + (kA1 * filterHist_);
        filterHist_ = osc;

        // 5. Apply DC offset correction [cite: 70, 190]
        float outWithDC = filtered + dcComp_;

        // 6. Final normalization and output [cite: 62, 191]
        return outWithDC * norm_;
    }
}