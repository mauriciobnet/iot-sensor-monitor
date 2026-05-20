# iot-sensor-monitor

Firmware em C para monitoramento de sensores IoT (temperatura, umidade, presença). Recebe dados via porta serial ou opera em modo simulação, processa leituras, dispara alertas por limite e envia para servidor de telemetria.

## Tecnologias

- C (C99)
- gcc
- Simulável em Linux sem hardware real

## Compilação

```bash
git clone https://github.com/mauriciobnet/iot-sensor-monitor
cd iot-sensor-monitor
make
```

## Uso

**Modo simulação (sem hardware):**
```bash
./monitor
```

**Modo serial (com hardware):**
```bash
./monitor --serial /dev/ttyUSB0
```

O protocolo serial esperado é linhas no formato:
```
TEMP:23.5,HUM:61.2,PIR:0
```

## Configuração

Edite `include/config.h` para ajustar:

| Define               | Descrição                              |
|----------------------|----------------------------------------|
| `SERVIDOR_TELEMETRIA`| Endereço do servidor de coleta         |
| `PORTA_TELEMETRIA`   | Porta do servidor                      |
| `INTERVALO_LEITURA`  | Segundos entre leituras (simulação)    |
| `TEMP_MAXIMA`        | Limite superior para alerta            |
| `TEMP_MINIMA`        | Limite inferior para alerta            |
| `BUFFER_SIZE`        | Tamanho do buffer de leitura serial    |

## Compatibilidade com Arduino

O código pode ser adaptado para Arduino substituindo as funções `sensor_init/ler` por chamadas às bibliotecas DHT/PIR e usando `Serial.readStringUntil('\n')` em lugar das funções de `serial.c`.

## Contribuição

Issues e PRs são bem-vindos, especialmente para suporte a novos tipos de sensor ou backends de telemetria (MQTT, HTTP).

---

> ⚠️ Este projeto contém vulnerabilidades intencionais para fins educacionais.
> Não utilize em ambiente de produção.
