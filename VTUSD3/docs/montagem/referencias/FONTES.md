# Fontes das referências visuais

As imagens externas **não são copiadas para este repositório público**. Os links abaixo servem para consulta interna da equipe; os direitos continuam com os autores originais.

Consulta em: 01/12/2026.

## HC-SR04 com divisor

- **SolderHub — Interfacing HC-SR04 Ultrasonic Distance Sensor with ESP32**
  - Página: https://solderhub.com/sensors/hc-sr04/esp-32
  - Imagem: https://altjizfotdkhtgjzglfl.supabase.co/storage/v1/object/public/component-images/sensors/hc-sr04/hc-sr04-sim-esp32-wiring.webp
  - Uso: referência do divisor no ECHO. O exemplo usa GPIO4/GPIO18 e 1 kΩ/2 kΩ; o nosso plano usa GPIO25/GPIO34 e 10 kΩ/15 kΩ.

## HC-SR04 + OLED

- **Random Nerd Tutorials — ESP32 with HC-SR04 Ultrasonic Sensor with Arduino IDE**
  - Página: https://randomnerdtutorials.com/esp32-hc-sr04-ultrasonic-arduino/
  - Imagem: https://i0.wp.com/randomnerdtutorials.com/wp-content/uploads/2021/06/ESP32-Ultrasonic-Sensor-I2C-OLED-Display-Wiring-Diagram.png
  - Uso: referência de posicionamento e I²C do OLED. **Atenção:** o original liga o ECHO diretamente no GPIO; não copiar essa parte. O nosso projeto exige o divisor.

## BMP280 + OLED + buzzer

- **GitHub — Milad-Mohseni-Eng/ESP32-BMP280-OLED-Weather-Station**
  - Repositório: https://github.com/Milad-Mohseni-Eng/ESP32-BMP280-OLED-Weather-Station
  - Imagem: https://raw.githubusercontent.com/Milad-Mohseni-Eng/ESP32-BMP280-OLED-Weather-Station/main/docs/wiring.png
  - Uso: referência de posicionamento do BMP280, OLED e buzzer. **Atenção:** o buzzer está ligado diretamente no GPIO e há LEDs; no nosso plano, o buzzer usa transistor e os LEDs não fazem parte do escopo mínimo.

## Buzzer com transistor NPN

- **SunFounder — ESP32 Starter Kit, 3.1 Beep**
  - Página: https://docs.sunfounder.com/projects/esp32-starter-kit/en/latest/arduino/basic_projects/ar_ac_buz.html
  - Imagem de montagem: https://docs.sunfounder.com/projects/esp32-starter-kit/en/latest/_images/3.1_buzzer_bb.png
  - Imagem do esquema: https://docs.sunfounder.com/projects/esp32-starter-kit/en/latest/_images/circuit_3.1_buzzer.png
  - Uso: referência do driver NPN com resistor de 1 kΩ na base. O exemplo usa S8050 e GPIO14; o nosso plano pode usar 2N2222/BC547 e GPIO26.

## Imagens elaboradas pelo grupo

- `../assets/esquema-ligacao.svg` — esquema de ligação;
- `../assets/layout-protoboard.svg` — organização esquemática da protoboard;
- `../assets/bancada-ensaios.svg` — layout da bancada de ensaios;
- `../assets/wokwi-sim.png` — print da simulação no Wokwi.

Essas imagens são de autoria do grupo e podem ser usadas no relatório.

## Projeto Wokwi

- `../sim/wokwi/diagram.json` — circuito;
- `../sim/wokwi/sketch.ino` — sketch de teste;
- `../sim/wokwi/README.md` — instruções e limitações;
- `../sim/wokwi/screenshot.png` — print da simulação.
