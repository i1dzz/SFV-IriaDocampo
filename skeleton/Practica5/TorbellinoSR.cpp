#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
    if (solido == nullptr || !solido->esDinamico()) return;

    PxRigidDynamic* cuerpo = solido->comprobarDinamico();

    Vector3 posicion = cuerpo->getGlobalPose().p;

    // Vector desde el centro del torbellino hasta el sólido
    Vector3 radio = posicion - _centro;

    // Dirección 
    Vector3 tangente(-radio.z, 0.0f, radio.x);

    float longitud = tangente.magnitude();
    if (longitud > 0.001f) tangente /= longitud;

    // Fuerza tangencial + empuje vertical
    Vector3 fuerza = tangente * _intensidad;
    fuerza.y = _intensidad;

    cuerpo->addForce(fuerza);

	// TODO Actividad 2
}
