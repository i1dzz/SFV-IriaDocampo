#include "P3S_Scene.h"

#include <algorithm>
#include <iostream>
#include <limits>

void P3S_Scene::init()
{
    acumulador = 0.0;
    impulsoRestante = 0.0f;

   // Muelle unido a un punto 
    Vector3D posAnclaje(-50.0f, 15.0f, 0.0f);
    pFijo = new Particle( Vector3D(-30.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 1.0f, 10.0f, 1.0f, Vector4(0.1f, 0.3f, 1.0f, 1.0f));
    gravedadFijo = new ForceGeneratorGravity( Vector3D(0.0f, -9.81f, 0.0f));
    muelleFijo = new ForceGeneratorSpring(posAnclaje, 20.0f, kFijo);

    // Cubo que representa el punto de anclaje
    poseAnclaje = physx::PxTransform( posAnclaje._x,  posAnclaje._y, posAnclaje._z);
    physx::PxShape* shapeAnclaje = CreateShape(physx::PxBoxGeometry(1.0f, 1.0f, 1.0f));
    anclaje = new RenderItem(shapeAnclaje, &poseAnclaje, Vector4(1.0f, 0.0f, 0.0f, 1.0f) );
    shapeAnclaje->release();

    crearMuelleVisual(visualFijo, Vector4(1.0f, 0.0f, 0.0f, 1.0f));


    //Dos partículas unidas por un muelle
    pMuelleA = new Particle(  Vector3D(-10.0f, 5.0f, 0.0f),  Vector3D(0.0f, 0.0f, 0.0f),  Vector3D(0.0f, 0.0f, 0.0f),  1.0f, 10.0f, 1.0f, Vector4(0.0f, 0.8f, 0.2f, 1.0f));

    pMuelleB = new Particle( Vector3D(10.0f, 5.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f),  Vector3D(0.0f, 0.0f, 0.0f), 1.0f, 10.0f, 1.0f, Vector4(0.0f, 0.8f, 0.2f, 1.0f) );

    gravedadMuelleA = new ForceGeneratorGravity(Vector3D(0.0f, -9.81f, 0.0f) );
    gravedadMuelleB = new ForceGeneratorGravity(Vector3D(0.0f, -9.81f, 0.0f)  );

    muelleA = new ForceGeneratorSpring(pMuelleB, 15.0f, kDoble);
    muelleB = new ForceGeneratorSpring(pMuelleA, 15.0f, kDoble);

    crearMuelleVisual(visualDoble, Vector4(0.0f, 1.0f, 0.0f, 1.0f));


   //Goma elástica
    pGomaA = new Particle( Vector3D(30.0f, 5.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f),  1.0f, 10.0f, 1.0f,  Vector4(1.0f, 0.5f, 0.0f, 1.0f) );
    pGomaB = new Particle( Vector3D(50.0f, 5.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 1.0f, 10.0f, 1.0f, Vector4(1.0f, 0.5f, 0.0f, 1.0f));

    gravedadGomaA = new ForceGeneratorGravity(Vector3D(0.0f, -9.81f, 0.0f));
    gravedadGomaB = new ForceGeneratorGravity( Vector3D(0.0f, -9.81f, 0.0f));

    gomaA = new ForceGeneratorElastic(pGomaB, 15.0f, kGoma);
    gomaB = new ForceGeneratorElastic(pGomaA, 15.0f, kGoma);

    crearMuelleVisual( visualGoma, Vector4(1.0f, 0.5f, 0.0f, 1.0f));


   //Flotabilidad
    volumenFlotante = 8.0f;
    masaFlotante = 4000.0f; 

    pFlotante = new Particle( Vector3D(0.0f, -20.0f, -50.0f),Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f),1.0f, masaFlotante, 1.0f, Vector4(0.0f, 0.4f, 1.0f, 1.0f), true);  gravedadFlotante = new ForceGeneratorGravity( Vector3D(0.0f, -9.81f, 0.0f));
    // densidad  = 1000 kg/m3, altura del cubo = 2 (dos veces el semieje) y superficie del agua está en y = -30.
    empuje = new ForceGeneratorBuoyancy(1000.0f, volumenFlotante,2.0f, -30.0f);

    poseAgua = physx::PxTransform(  0.0f, -30.0f, -50.0f);
    physx::PxShape* shapeAgua = CreateShape(physx::PxBoxGeometry(20.0f, 0.1f, 5.0f));
    agua = new RenderItem( shapeAgua, &poseAgua, Vector4(0.0f, 0.3f, 1.0f, 0.5f));

    shapeAgua->release();

    std::cout << "P3S inicializada correctamente." << std::endl;
}

void P3S_Scene::crearMuelleVisual( MuelleVisual& visual, Vector4 color )
{
    for (int i = 0; i < 10; ++i)
    {
        visual.poses[i] = physx::PxTransform( 0.0f, 0.0f, 0.0f );

        physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(0.2f));

        visual.items[i] = new RenderItem(  shape, &visual.poses[i], color );

        shape->release();
    }
}

void P3S_Scene::actualizarMuelleVisual(  MuelleVisual& visual, const Vector3D& inicio, const Vector3D& fin)
{
    for (int i = 0; i < 10; ++i)
    {
        const float t = static_cast<float>(i + 1) / 11.0f;

        Vector3D posicion = inicio + (fin - inicio) * t;

        visual.poses[i].p = physx::PxVec3(posicion._x, posicion._y, posicion._z);
    }
}
void P3S_Scene::actualizarFisica(float dt)
{
    // Muelle fijo
    gravedadFijo->updateForce(pFijo);
    muelleFijo->updateForce(pFijo);

    // Impulso temporal sobre la partícula del muelle fijo
    if (impulsoRestante > 0.0f)
    {
        pFijo->addForce(Vector3D(0.0f, 0.0f, 3000.0f));
        impulsoRestante -= dt;
    }

    // Muelle entre dos partículas
    gravedadMuelleA->updateForce(pMuelleA);
    gravedadMuelleB->updateForce(pMuelleB);

    muelleA->updateForce(pMuelleA);
    muelleB->updateForce(pMuelleB);

    // Goma elástica
    gravedadGomaA->updateForce(pGomaA);
    gravedadGomaB->updateForce(pGomaB);

    gomaA->updateForce(pGomaA);
    gomaB->updateForce(pGomaB);

    // Flotabilidad
    gravedadFlotante->updateForce(pFlotante);
    empuje->updateForce(pFlotante);

    // Integrar todas las partículas.
    pFijo->integrate(dt);

    pMuelleA->integrate(dt);
    pMuelleB->integrate(dt);

    pGomaA->integrate(dt);
    pGomaB->integrate(dt);

    pFlotante->integrate(dt);
}

void P3S_Scene::update(double dt)
{
    acumulador += dt;

    while (acumulador >= m_gFixedTimestep)
    {
        actualizarFisica(static_cast<float>(m_gFixedTimestep));
        acumulador -= m_gFixedTimestep;
    }

    // Actualizar representación de los muelles
    actualizarMuelleVisual( visualFijo, Vector3D(-50.0f, 15.0f, 0.0f), pFijo->getPosition());
    actualizarMuelleVisual( visualDoble, pMuelleA->getPosition(), pMuelleB->getPosition());
    actualizarMuelleVisual( visualGoma, pGomaA->getPosition(), pGomaB->getPosition());
}

void P3S_Scene::keyPress( unsigned char key, const physx::PxTransform& camera)
{
    switch (key)
    {
    case 'a':
    case 'A':
        impulsoRestante = 0.25f;
        break;

    case '+':
        kFijo += 25.0f;
        muelleFijo->setK(kFijo);
        std::cout << "K fijo: " << kFijo << std::endl;
        break;

    case '-':
        kFijo = (std::max)(0.0f, kFijo - 25.0f);
        muelleFijo->setK(kFijo);
        std::cout << "K fijo: " << kFijo << std::endl;
        break;

    case ']':
        kDoble += 25.0f;
        muelleA->setK(kDoble);
        muelleB->setK(kDoble);
        std::cout << "K muelle doble: " << kDoble << std::endl;
        break;

    case '[':
        kDoble = (std::max)(0.0f, kDoble - 25.0f);
        muelleA->setK(kDoble);
        muelleB->setK(kDoble);
        std::cout << "K muelle doble: " << kDoble << std::endl;
        break;

    case '.':
        kGoma += 25.0f;
        gomaA->setK(kGoma);
        gomaB->setK(kGoma);
        std::cout << "K goma: " << kGoma << std::endl;
        break;

    case ',':
        kGoma = (std::max)(0.0f, kGoma - 25.0f);
        gomaA->setK(kGoma);
        gomaB->setK(kGoma);
        std::cout << "K goma: " << kGoma << std::endl;
        break;

    case 'm':
    case 'M':
        masaFlotante += 500.0f;
        pFlotante->setMass(masaFlotante);
        std::cout << "Masa: " << masaFlotante << std::endl;
        break;

    case 'n':
    case 'N':
        masaFlotante = (std::max)(1.0f, masaFlotante - 500.0f);
        pFlotante->setMass(masaFlotante);
        std::cout << "Masa: " << masaFlotante << std::endl;
        break;

    case 'v':
    case 'V':
        volumenFlotante += 1.0f;
        empuje->setVolumen(volumenFlotante);
        std::cout << "Volumen: " << volumenFlotante << std::endl;
        break;

    case 'b':
    case 'B':
        volumenFlotante = (std::max)(0.1f, volumenFlotante - 1.0f);
        empuje->setVolumen(volumenFlotante);
        std::cout << "Volumen: " << volumenFlotante << std::endl;
        break;
    }
}

void P3S_Scene::cleanup()
{
    // Generadores de fuerzas.
    delete gravedadFijo;
    delete muelleFijo;

    delete gravedadMuelleA;
    delete gravedadMuelleB;
    delete muelleA;
    delete muelleB;

    delete gravedadGomaA;
    delete gravedadGomaB;
    delete gomaA;
    delete gomaB;

    delete gravedadFlotante;
    delete empuje;

    // Partículas.
    delete pFijo;

    delete pMuelleA;
    delete pMuelleB;

    delete pGomaA;
    delete pGomaB;

    delete pFlotante;

    // Representaciones visuales.
    auto liberarMuelle = [](MuelleVisual& visual)
        {
            for (RenderItem*& item : visual.items)
            {
                if (item != nullptr)
                {
                    item->release();
                    item = nullptr;
                }
            }
        };

    liberarMuelle(visualFijo);
    liberarMuelle(visualDoble);
    liberarMuelle(visualGoma);

    if (anclaje != nullptr)
    {
        anclaje->release();
        anclaje = nullptr;
    }

    if (agua != nullptr)
    {
        agua->release();
        agua = nullptr;
    }

    // Reiniciar punteros.
    pFijo = nullptr;

    pMuelleA = nullptr;
    pMuelleB = nullptr;

    pGomaA = nullptr;
    pGomaB = nullptr;

    pFlotante = nullptr;

    gravedadFijo = nullptr;
    muelleFijo = nullptr;

    gravedadMuelleA = nullptr;
    gravedadMuelleB = nullptr;
    muelleA = nullptr;
    muelleB = nullptr;

    gravedadGomaA = nullptr;
    gravedadGomaB = nullptr;
    gomaA = nullptr;
    gomaB = nullptr;

    gravedadFlotante = nullptr;
    empuje = nullptr;

    acumulador = 0.0;
    impulsoRestante = 0.0f;
}