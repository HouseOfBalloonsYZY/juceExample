#pragma once

#include "Phasor.h"


// hesitating if I should make this pure virtual class
// but it would also be good if it can be used as a pointer type
namespace fx
{
    class SoundWave : public Phasor
    {
    protected:
        Phasor phasor_;

    public:
        virtual void setCutoff(float) =0;
    };
}