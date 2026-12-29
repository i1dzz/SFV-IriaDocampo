#pragma once

#include <vector>
#include <array>

#include "Scene.h"
#include "Particle.h"
#include "RenderUtils.hpp"

//generadores
#include "ForceGenerator.h"
#include "ForceGeneratorGravity.h"
#include "ForceGeneratorSpring.h"
#include "ForceGeneratorElastic.h"
#include "ForceGeneratorBuoyancy.h"

class P3S_Scene : public Scene
{
public:

    explicit P3S_Scene(std::string name)
        : Scene(std::move(name))
    {}

    void init() override;
    void update(double dt) override;
    void keyPress(unsigned char key, const physx::PxTransform& camera) override;
    void cleanup() override;

private:

    struct MuelleVisual
    {
        std::array<physx::PxTransform, 10> poses;
        std::array<RenderItem*, 10> items{};
    };

    Particle* pFijo = nullptr;

    Particle* pMuelleA = nullptr;
    Particle* pMuelleB = nullptr;

    Particle* pGomaA = nullptr;
    Particle* pGomaB = nullptr;

    Particle* pFlotante = nullptr;

    ForceGeneratorGravity* gravedadFijo = nullptr;
    ForceGeneratorSpring* muelleFijo = nullptr;

    ForceGeneratorGravity* gravedadMuelleA = nullptr;
    ForceGeneratorGravity* gravedadMuelleB = nullptr;

    ForceGeneratorSpring* muelleA = nullptr;
    ForceGeneratorSpring* muelleB = nullptr;

    ForceGeneratorGravity* gravedadGomaA = nullptr;
    ForceGeneratorGravity* gravedadGomaB = nullptr;

    ForceGeneratorElastic* gomaA = nullptr;
    ForceGeneratorElastic* gomaB = nullptr;

    ForceGeneratorGravity* gravedadFlotante = nullptr;
    ForceGeneratorBuoyancy* empuje = nullptr;

    // Anclaje del primer muelle
    physx::PxTransform poseAnclaje;
    RenderItem* anclaje = nullptr;

    // Superficie del agua
    physx::PxTransform poseAgua;
    RenderItem* agua = nullptr;

    MuelleVisual visualFijo;
    MuelleVisual visualDoble;
    MuelleVisual visualGoma;

    float kFijo = 100.0f;
    float kDoble = 100.0f;
    float kGoma = 100.0f;

    float impulsoRestante = 0.0f;

    float masaFlotante = 8000.0f;
    float volumenFlotante = 8.0f;

    double acumulador = 0.0;

    void crearMuelleVisual(MuelleVisual& visual, Vector4 color);

    void actualizarMuelleVisual( MuelleVisual& visual, const Vector3D& inicio, const Vector3D& fin);

    void actualizarFisica(float dt);
};