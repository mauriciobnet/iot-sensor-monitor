#include <stdio.h>
#include <time.h>
#include "telemetria.h"
#include "../include/config.h"

int telemetria_conectar(const char *host, int porta) {
    /* simulação: em produção faria conexão TCP/MQTT */
    printf("[telemetria] conectando em %s:%d\n", host, porta);
    return 0;
}

int telemetria_enviar(const LeituraSensor *l) {
    if (!l) return -1;

    /* formato simples de payload */
    printf("[telemetria] enviando -> temp=%.1f umid=%.1f pir=%d ts=%ld\n",
           l->temperatura, l->umidade, l->presenca, l->timestamp);
    return 0;
}

void telemetria_desconectar(void) {
    printf("[telemetria] desconectado\n");
}
