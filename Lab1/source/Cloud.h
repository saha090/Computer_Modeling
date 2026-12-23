#pragma once
#include <math.h>
#include <limits.h>
#if UINT_MAX != 0xffffffffU
#error CloudRandom requires 32-bit unsigned int
#endif

struct Sample { float x,y,z; };
class CloudRandom {
    // xorshift32 visits each nonzero unsigned 32-bit value once per cycle.
    unsigned state;
    unsigned nextValue() {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return state;
    }
public:
    explicit CloudRandom(unsigned seed) : state(seed ? seed : 1U) {}
    double unit() { return (nextValue()-1U)/4294967295.0; }
    int pick(int n) {
        if(n <= 1) return 0;
        const unsigned width = (unsigned)n;
        const unsigned limit = UINT_MAX - UINT_MAX % width;
        unsigned v;
        do { v = nextValue()-1U; } while(v >= limit);
        return (int)(v % width);
    }
    float colour() { return (1+pick(255))/255.f; }
    Sample point(int shape) {
        double x,y,z;
        if(shape==0) {
            x=2*unit()-1; y=2*unit()-1; z=2*unit()-1;
        } else {
            const double a=6.283185307179586*unit();
            double r;
            if(shape==1 || shape==2) {
                double h=2*unit()-1;
                double length=shape==1 ? pow(unit(),1.0/3.0) : 1;
                y=h*length;
                r=length*sqrt(1-h*h);
            } else {
                // Fraction of height measured from the cone apex.
                double t=shape==5 ? pow(unit(),1.0/3.0) : unit();
                y=1-2*t;
                r=shape==4 ? 1 : sqrt(unit());
                if(shape==5) r*=t;
            }
            x=r*cos(a); z=r*sin(a);
        }
        Sample p={float(512+511*x),float(512+511*y),float(512+511*z)};
        return p;
    }
};
