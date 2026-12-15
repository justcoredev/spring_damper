#pragma once

#include <cmath>

float fast_negexp(float x)
{
    return 1.0f / (1.0f + x + 0.48f*x*x + 0.235f*x*x*x);
}

float fast_atan(float x)
{
    float z = fabs(x);
    float w = z > 1.0f ? 1.0f / z : z;
    float y = (PI / 4.0f)*w - w*(w - 1)*(0.2447f + 0.0663f*w);
    return copysign(z > 1.0f ? PI / 2.0 - y : y, x);
}

float squaref(float x)
{
    return x*x;
}

class UnstableDamper{
public:
    float damping;
    UnstableDamper(float damping) : damping(damping) {}

    float Step(float start, float end, float dt)
    {
        return start + (end - start) * damping * dt;
    }
};

class ExactDamper{
public:
    float halflife;
    ExactDamper(float halflife) : halflife(halflife) {}

    float Step(float start, float end, float dt, float ft = 1.0f / 60.0f)
    {
        float t = 1.0f - powf(1.0f / (1.0f - halflife * ft), -dt / ft);
        return start + (end - start) * t;
    }
};

class UnstableSpring{
public:
    float damping;
    float stiffness;
    UnstableSpring(float damping, float stiffness) : damping(damping), stiffness(stiffness) {}

    float Step(float value, float target, float dt)
    {  
        float displacement = target - value;
        float acceleration = stiffness * displacement - damping * velocity;
        velocity += acceleration * dt;
        return value + velocity * dt;
    }

    void Kick(float velocity)
    {
        this->velocity += velocity;
    }

private:
    float velocity = 0.0f;
};

class Spring{
public:
    float damping;
    float stiffness;

    Spring(float damping, float stiffness) : damping(damping), stiffness(stiffness) {}

    float Step(float x, float target, float dt, float eps = 1e-5f)
    {
        float g = target;
        float s = stiffness;
        float d = damping;
        float c = g + d / (s + eps);
        float y = d / 2.0f; 
        
        if (fabs(s - (d*d) / 4.0f) < eps) // critically damped
        {
            float j0 = x - c;
            float j1 = v + j0*y;
            
            float eydt = fast_negexp(y*dt);
            
            x = j0*eydt + dt*j1*eydt + c;
            v = -y*j0*eydt - y*dt*j1*eydt + j1*eydt;
        }
        else if (s - (d*d) / 4.0f > 0.0) // under damped
        {
            float w = sqrtf(s - (d*d)/4.0f);
            float j = sqrtf(squaref(v + y*(x - c)) / (w*w + eps) + squaref(x - c));
            float p = fast_atan((v + (x - c) * y) / (-(x - c)*w + eps));
            
            j = (x - c) > 0.0f ? j : -j;
            
            float eydt = fast_negexp(y*dt);
            
            x = j*eydt*cosf(w*dt + p) + c;
            v = -y*j*eydt*cosf(w*dt + p) - w*j*eydt*sinf(w*dt + p);
        }
        else if (s - (d*d) / 4.0f < 0.0) // over damped
        {
            float y0 = (d + sqrtf(d*d - 4*s)) / 2.0f;
            float y1 = (d - sqrtf(d*d - 4*s)) / 2.0f;
            float j1 = (c*y0 - x*y0 - v) / (y1 - y0);
            float j0 = x - j1 - c;
            
            float ey0dt = fast_negexp(y0*dt);
            float ey1dt = fast_negexp(y1*dt);

            x = j0*ey0dt + j1*ey1dt + c;
            v = -y0*j0*ey0dt - y1*j1*ey1dt;
        }
        return x;
    }

    void AddVelocity(float v)
    {
        this->v += v;
    }

    float GetAcceleration(float displacement) const
    {
        return stiffness * displacement - damping * v;
    }

    float GetVelocity()
    {
        return v;
    }



private:
    float v = 0.0f;
};