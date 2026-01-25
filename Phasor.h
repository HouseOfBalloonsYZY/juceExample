#pragma once

#include <cmath>

namespace fx
{
    // 7th order Taylor series approximation of sin(x) around 0
    // the phase is also normalized between 0 and 1 here
    inline float sin7(float x) 
    {
        // 7 multiplies + 7 addition/subtraction
        // 14 operations
        return x * (x * (x * (x * (x * (x * (66.5723768716453 * x - 233.003319050759) + 275.754490892928) - 106.877929605423) + 0.156842000875713) - 9.85899292126983) + 7.25653181200263) - 8.88178419700125e-16;
    }

    inline float lerp(float a, float b, float t) { return (1.0f - t) * a + t * b; }
    inline float mtof(float m) { return 8.175799f * powf(2.0f, m / 12.0f); }
    inline float ftom(float f) { return 12.0f * log2f(f / 8.175799f); }
    inline float dbtoa(float db) { return 1.0f * powf(10.0f, db / 20.0f); }
    inline float atodb(float a) { return 20.0f * log10f(a / 1.0f); }
    inline float sigmoid(float x) { return 2.0f / (1.0f + expf(-x)) - 1.0f; }

    // Phasor class
    class Phasor 
    {
        float frequency_; // normalized frequency
        float offset_;
        float phase_;

        public:
        Phasor(float hertz, float sampleRate, float offset = 0);

        // overload the "call" operator ()
        float operator()();

        void frequency(float hertz, float sampleRate);

        float process();
    };



    // Phasor phasor(440.0f, 44100.0f);


}
