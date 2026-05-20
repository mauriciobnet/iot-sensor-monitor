#ifndef SERIAL_H
#define SERIAL_H

int  serial_init(const char *porta);
void serial_fechar(void);
int  serial_ler_linha(char *buf, int max);
void processar_leitura(char *input);

#endif
