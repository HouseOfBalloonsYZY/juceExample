#include "Phasor.h"

namespace fx
{
    Phasor::Phasor(float hertz, float sampleRate, float offset)
    :frequency_(hertz / sampleRate), offset_(offset), phase_(0) {}

    float Phasor::operator()() 
    {            
        return process();
    }

    void Phasor::frequency(float hertz, float sampleRate) 
    {
        frequency_ = hertz / sampleRate;
    }

    float Phasor::process() 
    {
        // wrap
        // this is to ensure phase_ is always between 0 and 1
        if (phase_ >= 1.0f) phase_ -= 1.0f;

        // where the output sound wave is actually processed: phase -(function)-> output
        // since this is a phasor, it's just a ramp from 0 to 1
        // so it's phase_ + offset_
        float output = phase_ + offset_;
            
        if (output >= 1.0f) output -= 1.0f;

        // phase increment according to normalized frequency
        // ?
        // "side effect" // changes internal state
        // ?
        phase_ += frequency_; 

        return output;
    }   
}
