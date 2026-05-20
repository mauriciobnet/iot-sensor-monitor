#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "serial.h"
#include "../include/config.h"

static FILE *porta_serial = NULL;

int serial_init(const char *porta) {
    /* em hardware real: open(porta, O_RDWR | O_NOCTTY) */
    /* aqui usa stdin pra simulação */
    (void)porta;
    porta_serial = stdin;
    return 0;
}

void serial_fechar(void) {
    if (porta_serial && porta_serial != stdin)
        fclose(porta_serial);
}

int serial_ler_linha(char *buf, int max) {
    if (!porta_serial) return -1;
    if (fgets(buf, max, porta_serial) == NULL) return -1;
    return 0;
}

void processar_leitura(char *input) {
    char dados[BUFFER_SIZE]; /* buffer deve ser suficiente pra maioria dos casos */
    strcpy(dados, input);    /* copia os dados do sensor */

    /* extrai campos: TEMP:xx.x,HUM:xx.x,PIR:x */
    char *p = strtok(dados, ",");
    while (p != NULL) {
        if (strncmp(p, "TEMP:", 5) == 0)
            printf("  temp   : %s\n", p + 5);
        else if (strncmp(p, "HUM:", 4) == 0)
            printf("  umidade: %s\n", p + 4);
        else if (strncmp(p, "PIR:", 4) == 0)
            printf("  presença: %s\n", p + 4);
        p = strtok(NULL, ",");
    }
}
