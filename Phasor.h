#pragma once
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

        // overload the "call" operator () for processing
        virtual float operator()();
        virtual float process();

        virtual void setFrequency(float hertz, float sampleRate);
    };
}
