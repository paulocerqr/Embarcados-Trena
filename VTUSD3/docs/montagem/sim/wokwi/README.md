# Simulação Wokwi — aproximação do circuito

Este projeto é uma **referência visual e elétrica aproximada**. Ele não substitui a montagem física nem o firmware em ESP-IDF.

## O que está igual

- ESP32 DevKit V1;
- HC-SR04 com divisor de 10 kΩ/15 kΩ no ECHO;
- OLED SSD1306 no I²C (SDA 21, SCL 22);
- botão no GPIO27;
- buzzer no GPIO26;
- alimentação 5 V no HC-SR04 e 3,3 V no OLED/BMP.

## O que é aproximado

- **BMP280 → BMP180:** o Wokwi não tem BMP280. O BMP180 usa o mesmo barramento I²C e o mesmo endereço 0x77; a biblioteca e o registrador de chip ID mudam.
- **Driver NPN:** o Wokwi não tem transistor NPN discreto. No simulador, o buzzer é ligado direto ao GPIO26. Na montagem real, usar 1 kΩ na base, 100 kΩ de pull-down e transistor 2N2222/BC547.
- **Placa:** o Wokwi usa a DevKit V1, mas a posição física dos pinos pode variar em clones.
- **Wi-Fi/FreeRTOS/ESP-IDF:** o sketch é Arduino, apenas para teste de bancada. O firmware real é ESP-IDF.

## Como usar

1. Abra https://wokwi.com/projects/new/esp32.
2. Selecione a placa **ESP32 DevKit V1**.
3. Substitua o `diagram.json` pelo conteúdo do `diagram.json` desta pasta.
4. Substitua o `sketch.ino` pelo conteúdo do `sketch.ino` desta pasta.
5. Inicie a simulação.
6. Abra o monitor serial em 115200 baud.
7. Confira o scanner I2C: devem aparecer `0x3C` (OLED) e `0x77` (BMP180).
8. Clique no HC-SR04 e mude a distância; pressione o botão (tecla Q) e veja a leitura no serial.

## Saída esperada

```text
Scanner I2C (SDA=21, SCL=22):
  encontrado 0x3C
  encontrado 0x77
Pronto. Pressione o botao (Q) para medir.
Distancia: 50.0 cm
```

## Teste realizado

Em 01/12/2026, no Wokwi:

- build concluído;
- scanner I²C encontrou `0x3C` (OLED) e `0x77` (BMP180);
- o botão (Q) acionou a medição;
- HC-SR04 ajustado em 50 cm retornou **50,6 cm**;
- o código acionou o buzzer.

![Simulação no Wokwi](screenshot.png)

*Print da simulação. O BMP180 aparece no lugar do BMP280 e o buzzer está ligado direto no GPIO26; o divisor e a pinagem são os do plano.*

## O que este teste valida

- alimentação e GND comum;
- barramento I²C e endereços;
- divisor no ECHO;
- leitura do HC-SR04;
- botão e buzzer;
- lógica básica de medição.

## O que ele não valida

- BMP280 real;
- driver NPN real;
- ESP-IDF/FreeRTOS;
- Wi-Fi/MQTT;
- precisão física, ruído, temperatura e montagem.
