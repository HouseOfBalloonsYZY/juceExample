#pragma once

#include <cmath>
//// causing strange problems with jasseract
//// the helper.h cannot be included in other files that include juce headers
// #include <juce_core/juce_core.h>

namespace fx
{
    // 7th order Taylor series approximation of sin(x) around 0
    // the phase input is also normalized between 0 and 1 here
    inline float sin7(float x) 
    {
        // 7 multiplies + 7 addition/subtraction
        // 14 operations
        return x * (x * (x * (x * (x * (x * (66.5723768716453 * x - 233.003319050759) + 275.754490892928) - 106.877929605423) + 0.156842000875713) - 9.85899292126983) + 7.25653181200263) - 8.88178419700125e-16;
    }

    // other math utility functions
    inline float lerp(float a, float b, float t) { return (1.0f - t) * a + t * b; }
    inline float mtof(float m) { return 8.175799f * powf(2.0f, m / 12.0f); }
    inline float ftom(float f) { return 12.0f * log2f(f / 8.175799f); }
    inline float dbtoa(float db) { return 1.0f * powf(10.0f, db / 20.0f); }
    inline float atodb(float a) { return 20.0f * log10f(a / 1.0f); }
    inline float sigmoid(float x) { return 2.0f / (1.0f + expf(-x)) - 1.0f; }
    inline float map(float value, float low, float high, float Low, float High) 
    { return Low + (High - Low) * ((value - low) / (high - low));}

    // wrap function to keep a value within a specified range [low, high)
    template <typename F> inline F wrap(F value, F high = 1, F low = 0) 
    {
        //// idk what this does...
        ////// ok this makes sure whatever is in () happens, otherwise stop debugging
        //
        //// why can't say juce::jassert?
        //// jassert(high > low);

        if (value >= high) 
        {
            F range = high - low;
            value -= range;
            if (value >= high) 
            {
                //// such a strange way of using intiger division
                //// why not just use fmod?
                ////// ok casue this is faster and cheaper computationally
                //
                // less common case; must use division
                value -= (F)(unsigned)((value - low) / range);
            }
        } 
        else if (value < low) 
        {
            F range = high - low;
            value += range;
            if (value < low) 
            {
                // less common case; must use division
                value += (F)(unsigned)((high - value) / range);
            }
        }
        return value;
    }
}