#ifndef SENSOR_H
#define SENSOR_H

typedef struct {
    float temperatura;
    float umidade;
    int   presenca;
    long  timestamp;
} LeituraSensor;

int  sensor_init(void);
int  sensor_ler(LeituraSensor *leitura);
void sensor_fechar(void);

#endif
