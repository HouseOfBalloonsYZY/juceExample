#include "helper.h"
#include "SineWave.h"

namespace fx
{
    // this is not working
    // SineWave::SineWave(float hertz, float sampleRate) : phasor_(hertz, sampleRate)
    // {
    // }

    // and this is, how weird...?
    SineWave::SineWave(float hertz, float sampleRate) 
    {
        phasor_.setFrequency(hertz, sampleRate);
    }


    float SineWave::process()
    {
        // get the current phase from the phasor
        float phase = phasor_();

        // use the phase to get the sine wave value
        float output = sin7(phase);

        return output;
    }
}