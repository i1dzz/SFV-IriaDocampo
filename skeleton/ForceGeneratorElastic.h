#pragma once

#include "ForceGenerator.h"
#include "Vector3D.h"

class ForceGeneratorElastic : public ForceGenerator
{
public:

    ForceGeneratorElastic(Particle* otra, float longitudOrig, float k): _otra(otra), _longitudOrig(longitudOrig), _k(k)
    {
    
    
    }

    void updateForce(Particle* particle) override
    {
        if (particle == nullptr || _otra == nullptr)  return;

        Vector3D direccion = _otra->getPosition() - particle->getPosition();

        const float distancia = direccion.magnitude();

        // La goma no ejerce fuerza si no está estirada
        if (distancia <= _longitudOrig || distancia < 0.0001f) return;

        Vector3D unitario = direccion / distancia;

       const float extension = distancia - _longitudOrig;

       const Vector3D fuerza = unitario * (_k * extension);

        particle->addForce(fuerza);
    }


    void setK(float k)
    {
        _k = k;
    }

    float getK() const
    {
        return _k;
    }
private:

    Particle* _otra;

    float _longitudOrig;
    float _k;
};