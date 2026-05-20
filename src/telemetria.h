#ifndef TELEMETRIA_H
#define TELEMETRIA_H

#include "sensor.h"

int  telemetria_conectar(const char *host, int porta);
int  telemetria_enviar(const LeituraSensor *l);
void telemetria_desconectar(void);

#endif
