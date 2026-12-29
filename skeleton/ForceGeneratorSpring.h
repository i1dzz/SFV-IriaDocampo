#pragma once

#include "ForceGenerator.h"
#include "Vector3D.h"

class ForceGeneratorSpring : public ForceGenerator
{
public:

    // Muelle unido a un punto fijo
    ForceGeneratorSpring(Vector3D anclaje, float longitudOrig, float k, float b = 0.0f): _anclaje(anclaje),
        _longitudOrig(longitudOrig), _k(k), _b(b), _otra(nullptr)
    {

    }

    // Muelle unido a otra partícula
    ForceGeneratorSpring(Particle* otra, float longitudOrig, float k, float b = 0.0f) : _anclaje(0, 0, 0),
        _longitudOrig(longitudOrig), _k(k), _b(b), _otra(otra)
    {
    
    }

    void updateForce(Particle* particle) override
    {
        if (particle == nullptr) return;

        Vector3D direccion;
        Vector3D velocidadRelativa;

        // Muelle entre dos partículas
        if (_otra != nullptr)
        {
            direccion = _otra->getPosition() - particle->getPosition();

            velocidadRelativa = particle->getVelocity() - _otra->getVelocity();
        }

        // Muelle unido a un punto fijo
        else
        {
            direccion = _anclaje - particle->getPosition();

            velocidadRelativa = particle->getVelocity();
        }

        const float distancia = direccion.magnitude();

        if (distancia < 0.0001f) return;

        Vector3D unitario = direccion / distancia;

        // Fuerza elástica
        const float extension = distancia - _longitudOrig;

        Vector3D fuerza = unitario * (_k * extension);

        // Amortiguamiento en la dirección del muelle
        const float velocidadRadial = velocidadRelativa._x * unitario._x + velocidadRelativa._y * unitario._y + velocidadRelativa._z * unitario._z;

        fuerza = fuerza - unitario * (_b * velocidadRadial);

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

    Vector3D _anclaje; // punto estatico de anclaje

    float _longitudOrig; // longitud original del muelle
    float _k; // constante k
    float _b;

    Particle* _otra;
};