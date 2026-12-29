#pragma once

#include "ForceGenerator.h"
#include "Vector3D.h"

class ForceGeneratorGravity : public ForceGenerator
{
public:
    ForceGeneratorGravity(Vector3D gravity): _gravity(gravity) {}

    void updateForce(Particle* particle) override
    {
        if (particle == nullptr) return;
        // para que experimente ac gravitatoria
        particle->addForce(_gravity * particle->getMass());
    }

private:
    Vector3D _gravity;
};