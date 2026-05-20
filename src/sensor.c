#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sensor.h"

int sensor_init(void) {
    /* em hardware real: abrir /dev/ttyUSB0 ou similar */
    srand((unsigned)time(NULL));
    return 0;
}

int sensor_ler(LeituraSensor *leitura) {
    if (!leitura) return -1;

    /* simulação: gera valores aleatorios dentro de faixa realista */
    leitura->temperatura = 18.0f + ((float)rand() / RAND_MAX) * 25.0f;
    leitura->umidade     = 30.0f + ((float)rand() / RAND_MAX) * 60.0f;
    leitura->presenca    = rand() % 2;
    leitura->timestamp   = (long)time(NULL);

    return 0;
}

void sensor_fechar(void) {
    /* fecha descritor em hardware real */
}
