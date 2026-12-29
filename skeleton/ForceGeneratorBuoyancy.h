#pragma once

#include "ForceGenerator.h"
#include "Vector3D.h"

class ForceGeneratorBuoyancy : public ForceGenerator
{
public:

    ForceGeneratorBuoyancy( float densidad, float volumen, float altura, float nivelAgua)
        : _densidad(densidad), _volumen(volumen), _altura(altura), _nivelAgua(nivelAgua)
    {}

    void updateForce(Particle* particle) override
    {
        if (particle == nullptr || _altura <= 0.0f || _volumen <= 0.0f)
            return;

        float h = particle->getPosition()._y;
        float sumergido = 0.0f;

        if (h - _nivelAgua > _altura * 0.5f)
            sumergido = 0.0f;
        else if (_nivelAgua - h > _altura * 0.5f)
            sumergido = 1.0f;
        else
            sumergido = (_nivelAgua - h) / _altura + 0.5f;

        // Limitar la fracción sumergida entre 0 y 1.
        if (sumergido < 0.0f) sumergido = 0.0f;
        if (sumergido > 1.0f) sumergido = 1.0f;

        float empuje = _densidad * _volumen * sumergido * 9.81f;

        particle->addForce(Vector3D(0.0f, empuje, 0.0f));
    }

    void setVolumen(float volumen)
    {
        _volumen = volumen;
    }

    void setDensidad(float densidad)
    {
        _densidad = densidad;
    }

    float getVolumen() const
    {
        return _volumen;
    }

private:

    float _densidad;
    float _volumen;
    float _altura;
    float _nivelAgua;
};