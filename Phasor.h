#pragma once

#include <cmath>
namespace fx
{
    // Phasor class
    class Phasor 
    {
        float frequency_; // normalized frequency
        float offset_;
        float phase_;

        public:
        Phasor();
        Phasor(float hertz, float sampleRate, float offset = 0);

        // overload the "call" operator ()
        float operator()();

        void frequency(float hertz, float sampleRate);

        float process();
    };
}
