#pragma once

#include "SoundWave.h"

namespace fx
{
    // SineWave class
    class SineWave : public SoundWave
    {
    public:
        SineWave(float hertz, float sampleRate);

        float process() override;
    };
}