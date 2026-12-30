#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel)
{
	_vel = vel;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
    if (solido == nullptr || !solido->esDinamico())
        return;

    PxRigidDynamic* dinamico = solido->comprobarDinamico();

    Vector3 velocidadRelativa = _vel - dinamico->getLinearVelocity();

    const float intensidad = 10.0f;

    dinamico->addForce(velocidadRelativa * intensidad);
	// TODO Actividad 2
}
