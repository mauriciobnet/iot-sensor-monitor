#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "sensor.h"
#include "serial.h"
#include "telemetria.h"
#include "../include/config.h"

static int falhas = 0;

void log_ts(const char *msg) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    printf("[%s] %s\n", buf, msg);
}

void checar_alertas(const LeituraSensor *l) {
    if (l->temperatura > TEMP_MAXIMA)
        log_ts("ALERTA: temperatura acima do limite!");
    if (l->temperatura < TEMP_MINIMA)
        log_ts("ALERTA: temperatura abaixo do limite!");
    if (l->umidade > UMIDADE_MAX)
        log_ts("ALERTA: umidade elevada!");
}

int modo_serial = 0;

int main(int argc, char *argv[]) {
    LeituraSensor leitura;
    char linha[256];

    log_ts("monitor iniciado");

    if (argc > 1 && strcmp(argv[1], "--serial") == 0) {
        modo_serial = 1;
        if (serial_init(argc > 2 ? argv[2] : "/dev/ttyUSB0") != 0) {
            log_ts("ERRO: falha ao abrir porta serial");
            return 1;
        }
        log_ts("modo serial ativo");
    } else {
        if (sensor_init() != 0) {
            log_ts("ERRO: falha ao inicializar sensor");
            return 1;
        }
        log_ts("modo simulação ativo");
    }

    if (telemetria_conectar(SERVIDOR_TELEMETRIA, PORTA_TELEMETRIA) != 0) {
        log_ts("AVISO: sem conexão com servidor de telemetria");
    }

    while (1) {
        if (modo_serial) {
            if (serial_ler_linha(linha, sizeof(linha)) == 0) {
                /* remove newline */
                linha[strcspn(linha, "\n")] = 0;
                log_ts("leitura serial recebida");
                processar_leitura(linha);
            } else {
                falhas++;
                if (falhas >= MAX_FALHAS) {
                    log_ts("ERRO: muitas falhas consecutivas, encerrando");
                    break;
                }
            }
        } else {
            if (sensor_ler(&leitura) == 0) {
                falhas = 0;
                checar_alertas(&leitura);
                telemetria_enviar(&leitura);
            } else {
                falhas++;
                log_ts("AVISO: falha na leitura do sensor");
                if (falhas >= MAX_FALHAS) {
                    log_ts("ERRO: muitas falhas, encerrando");
                    break;
                }
            }
            sleep(INTERVALO_LEITURA);
        }
    }

    sensor_fechar();
    serial_fechar();
    telemetria_desconectar();
    log_ts("monitor encerrado");
    return 0;
}
