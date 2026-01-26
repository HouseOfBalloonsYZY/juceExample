#include "Phasor.h"
#include "helper.h"

namespace fx
{
    Phasor::Phasor()
    {
        frequency_ = 440.0f / 48000.0f; // default to 440 Hz at 48000 sample rate
        offset_ = 0.0f;
        phase_ = 0.0f;
    }

    Phasor::Phasor(float hertz, float sampleRate, float offset)
    :frequency_(hertz / sampleRate), offset_(offset), phase_(0) {}

    float Phasor::operator()() 
    {            
        return process();
    }

    void Phasor::setFrequency(float hertz, float sampleRate) 
    {
        frequency_ = hertz / sampleRate;
    }

    float Phasor::process() 
    {
        // normalization
        phase_ = fx::wrap(phase_, 1.0f, 0.0f);

        // where the output sound wave is actually processed: phase -(function)-> output
        // since this is a phasor, it's just a ramp from 0 to 1
        // so it's phase_ + offset_
        float output = phase_ + offset_;
            
        // normalization
        output = fx::wrap(output, 1.0f, 0.0f);

        // phase increment according to normalized frequency
        // 
        //// "side effect" // changes internal state
        phase_ += frequency_; 

        return output;
    }   
}
