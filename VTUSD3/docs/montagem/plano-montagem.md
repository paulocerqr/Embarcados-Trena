# Plano de montagem e bancada — Trena ultrassônica

> **Documento de trabalho.** Ainda não commitado. Modelos, pinagem e alguns valores são preliminares e devem ser confirmados antes de energizar a montagem. Revisão independente: [`docs/revisao-tecnica.md`](revisao-tecnica.md).

## 1. Objetivo

Montar a reprodução parcial do Velleman VTUSD3 com ESP32, medir distância por ultrassom, corrigir a velocidade do som pela temperatura ambiente, apresentar o resultado em OLED, sinalizar sucesso/erro no buzzer e publicar a telemetria por Wi-Fi.

A montagem deve permitir:

- operação local mesmo sem rede;
- duas entradas físicas de sensoriamento (ultrassônico + temperatura);
- duas saídas distintas (OLED + buzzer);
- ensaios repetíveis em 20, 50 e 100 cm;
- registro de erros, latência e condições ambientais.

## 2. Decisões que precisam ser fechadas

| Decisão | Opções | Observação |
| --- | --- | --- |
| Placa ESP32 | **ESP32 DevKit V1 (confirmada)** | SoC ESP32 clássico com Wi-Fi/BT. Conferir se a placa tem 30 ou 38 pinos e se o módulo é WROOM-32 ou WROVER; a pinagem escolhida usa GPIOs expostos nas duas versões. |
| Sensor ultrassônico | HC-SR04, HC-SR04P, RCWL-1601, US-100, JSN-SR04T | HC-SR04 é 5 V e exige divisor no ECHO. Variantes 3.3 V dispensam divisor. |
| Segundo sensor | BMP280, DS18B20, DHT11 | Preferência: BMP280 (I²C, rápido). DS18B20 é alternativa; DHT11 é mais lento e menos preciso. |
| Display | OLED SSD1306 0,96" I²C | Confirmar se é SSD1306 ou SH1106 e o endereço 0x3C/0x3D. |
| Buzzer | Ativo, com ou sem driver | Se for componente nu, usar transistor. Se for módulo com driver, conferir tensão e corrente. |
| Wi-Fi | MQTT/ThingsBoard ou ESP-NOW | Não interfere na montagem física; decidir antes da integração. |

## 3. Lista de materiais

| Item | Quantidade | Situação | Observação |
| --- | ---: | --- | --- |
| Placa ESP32 | 1 | Obrigatório | Confirmar modelo e pinagem. |
| Sensor ultrassônico | 1 | Obrigatório | HC-SR04 ou equivalente. |
| Segundo sensor de temperatura | 1 | Obrigatório na Trilha A | BMP280, DS18B20 ou DHT11. |
| OLED I²C | 1 | Obrigatório | 0,96" SSD1306, 3,3 V. |
| Buzzer ativo | 1 | Obrigatório | Preferir módulo com driver ou usar transistor. |
| Botão | 1 | Interface | Não conta como sensor. |
| Transistor NPN | 1 | Se buzzer nu | 2N2222, BC547 ou equivalente. |
| Resistor 1 kΩ | 1 | Se buzzer nu | Resistor de base. |
| Resistor 10 kΩ | 1 | Divisor do ECHO | Liga ECHO ao nó de medição. |
| Resistor 15 kΩ | 1 | Divisor do ECHO | Liga o nó de medição ao GND. |
| Resistor 10–100 kΩ | 1 | Recomendado | Pull-down entre a base do NPN e GND; evita bip no boot. |
| Capacitor 100–470 µF | 1 | Recomendado | Bulk no rail de 5 V, próximo à placa, para picos do Wi-Fi. |
| Diodo 1N4148 | 1 | Se buzzer magnético | Proteção contra tensão induzida. |
| Protoboard | 1 | Obrigatório | Verificar continuidade das trilhas. |
| Jumpers | ~20 | Obrigatório | Preferir cores diferentes para 5 V, 3,3 V, GND e sinais. |
| Cabo USB de dados | 1 | Obrigatório | Não usar cabo somente de carga. Também serve para alimentar a placa pelo notebook. |
| Fonte de alimentação | 1 | Obrigatório | USB do notebook, carregador USB 5 V (≥1 A) ou power bank USB. Bateria não é exigida pelo enunciado. |
| Multímetro | 1 | Recomendado | Continuidade, 5 V e 3,3 V. |
| Régua ou trena | 1 | Obrigatório para ensaios | Referência das distâncias. |
| Alvo plano | 1 | Obrigatório para ensaios | Cartolina/placa rígida; idealmente ≥ 0,5 m². |

Resistores alternativos para o divisor: 1 kΩ em série com 2 kΩ para o GND produz cerca de 3,33 V. A combinação 10 kΩ/15 kΩ produz cerca de 3,0 V e é mais conservadora.

## 4. Arquitetura da montagem

```mermaid
flowchart LR
    USB["USB 5 V"] --> ESP["ESP32 DevKit"]
    ESP -->|"5 V"| US["HC-SR04"]
    US -->|"ECHO 5 V"| DIV["Divisor 10k / 15k"]
    DIV -->|"~3,0 V"| ESP
    ESP -->|"3,3 V"| OLED["OLED I2C"]
    ESP -->|"3,3 V"| BMP["BMP280"]
    ESP <-->|"I2C SDA/SCL"| OLED
    ESP <-->|"I2C SDA/SCL"| BMP
    BTN["Botão"] -->|"GPIO para GND"| ESP
    ESP -->|"GPIO"| Q["Transistor NPN"]
    Q --> BZ["Buzzer ativo"]
```

### 4.1 Esquema visual da ligação

![Esquema de ligação da trena](assets/esquema-ligacao.svg)

*Figura 1 — Esquema elaborado pelo grupo. As etiquetas de rede (`5V`, `3.3V`, `GND`, `SDA`, `SCL`) indicam conexões com o mesmo nome; não é necessário desenhar um fio longo para cada uma. O divisor do ECHO é obrigatório no HC-SR04 clássico.*

## 5. Pinagem preliminar — ESP32 DevKit V1

> **Placa confirmada: ESP32 DevKit V1.** A tabela usa GPIOs expostos tanto na versão de 30 pinos quanto na de 38 pinos. Ainda assim, conferir o silkscreen, porque clones mudam a ordem dos pinos. Se o módulo for WROVER, GPIO16/17 são usados pela PSRAM; o plano não usa esses pinos. Em ESP32-S3, C3 ou outras variantes, a tabela precisa ser refeita.

| Função | GPIO sugerido | Direção | Observação |
| --- | ---: | --- | --- |
| I²C SDA | GPIO21 | Bidirecional | Padrão comum da ESP32; confirmar na placa. |
| I²C SCL | GPIO22 | Saída | Padrão comum da ESP32; confirmar na placa. |
| HC-SR04 TRIG | GPIO25 | Saída | Pulso de 10 µs. |
| HC-SR04 ECHO | GPIO34 | Entrada | Entrada apenas; não tem pull-up interno. Usar divisor. |
| Botão | GPIO27 | Entrada | Botão entre GPIO e GND; pull-up interno. |
| Buzzer | GPIO26 | Saída | Via transistor; não ligar buzzer de corrente desconhecida direto. |
| LED de status (opcional) | GPIO32 | Saída | Reserva para diagnóstico. |
| UART0 TX/RX | GPIO1/GPIO3 | — | Reservados para o monitor serial. |

### Pinos com restrição

| GPIO | Motivo |
| --- | --- |
| GPIO6–GPIO11 | Conectados à flash SPI interna. |
| GPIO16–GPIO17 | Podem estar ligados à PSRAM em módulos WROVER. |
| GPIO0, GPIO2, GPIO5, GPIO12, GPIO15 | Pinos de strapping/boot; podem alterar o modo de inicialização. |
| GPIO1, GPIO3 | UART0, usada pelo monitor serial. |
| GPIO34–GPIO39 | Somente entrada; não têm pull-up/pull-down interno. Podem ser usados como entrada; o ECHO usa GPIO34. |
| GPIO14 | Evitar para o buzzer: pode apresentar glitch durante o boot. |

### 5.1 Conferência da placa recebida

A placa informada é uma **ESP32 DevKit V1** com marcação “ESP-32 WiFi+BT SoC Inside”. O código `ISIA2 4g 502.11/b/g/n` parece ser identificação de certificação/lote e não muda a arquitetura. Antes de montar, conferir:

- **Número de pinos:** 30 pinos (15 por lado) ou 38 pinos (19 por lado). A pinagem escolhida usa GPIOs expostos nas duas versões.
- **Módulo:** ESP32-WROOM-32 ou ESP32-WROVER. Se for WROVER, não usar GPIO16/GPIO17; o plano não usa.
- **USB-serial:** CP2102 ou CH340. Se o computador não reconhecer a porta COM, instalar o driver correspondente.
- **Alimentação:** USB 5 V; pino 5V/VIN para o HC-SR04; pino 3V3 para OLED e BMP280.
- **Antena:** manter a extremidade da antena livre de fios, metal e da mão.
- **Silkscreen:** conferir os nomes dos pinos na placa, porque clones podem mudar a ordem física.

Teste inicial quando a placa chegar:

```powershell
. .\scripts\activate-idf.ps1
idf.py -p COMx flash monitor
```

Substituir `COMx` pela porta detectada. O firmware atual usa dados sintéticos; serve para validar placa, cabo, driver e monitor serial antes dos sensores.

## 6. Conexões detalhadas

### 6.1 Alimentação

- A protoboard **não tem fonte própria**: ela só distribui a alimentação que chega pelos trilhos.
- Alimentar a placa pelo USB de 5 V do notebook, por um carregador USB 5 V (≥1 A) ou por um power bank. **Não é obrigatório usar bateria**; o enunciado não exige autonomia e a reprodução é de bancada.
- Nunca ligar a tomada diretamente na protoboard. Usar uma fonte/carregador USB regulado de 5 V.
- Usar o pino **5V/VIN** da placa para o HC-SR04.
- Usar o pino **3V3** para OLED e BMP280.
- Ligar todos os GND em comum.
- Não ligar 5 V em GPIO nem no pino 3V3.
- Não usar a bateria de 9 V do produto comercial.
- Usar cabo USB de dados e, de preferência, uma porta USB direta do notebook; evitar hub sem alimentação.
- Medir o que o pino **5V/VIN** entrega quando a placa está alimentada por USB. Em alguns clones há um diodo e saem ~4,5–4,8 V; em outros o pino é só entrada. Ajustar o teste para a placa real.
- Acrescentar **100–470 µF** entre 5 V e GND, perto da placa, para os picos de Wi-Fi. O 10 µF no 3,3 V não substitui esse bulk.
- Uma porta USB de 500 mA **provavelmente** atende, mas não é garantia: cabo, conector e picos de RF podem derrubar a tensão. Se a placa reiniciar com Wi-Fi + buzzer, usar outra porta, cabo melhor ou fonte 5 V/1 A.
- **Não ligar USB e fonte externa de 5 V ao mesmo tempo** sem confirmar que a placa tem isolação/ORing. Na dúvida, desconectar o USB antes de usar fonte externa.
- Manter o **brownout detector habilitado**. Se ele disparar, corrigir cabo/porta/desacoplamento; não desabilitar o brownout para “resolver” o sintoma.
- Medir 5 V e 3,3 V com o multímetro antes de conectar os módulos e, depois, durante uma transmissão Wi-Fi com o buzzer ligado.

Consumo aproximado para dimensionar a USB:

| Carga | Corrente típica |
| --- | ---: |
| ESP32 com Wi-Fi | ~100–160 mA média; picos de TX podem chegar a ~500 mA |
| OLED | ~20 mA |
| HC-SR04 | ~15 mA |
| BMP280 | < 1 mA |
| Buzzer | ~10–30 mA |

Uma porta USB de 500 mA é suficiente, mas evitar hubs sem alimentação e cabos ruins.

### 6.2 HC-SR04

| HC-SR04 | Ligação |
| --- | --- |
| VCC | 5 V da placa |
| GND | GND comum |
| TRIG | GPIO25 |
| ECHO | Divisor 10 kΩ/15 kΩ → GPIO34 |

O ECHO do HC-SR04 é de 5 V. O GPIO da ESP32 não é tolerante a 5 V. O divisor recomendado é:

```text
ECHO ---- 10 kΩ ----+---- GPIO34
                    |
                  15 kΩ
                    |
                   GND
```

Tensão no GPIO: `5 × 15 / (10 + 15) = 3,0 V`.

O GPIO fica no **nó entre os dois resistores**. Por isso os dois aparecem ligados ao mesmo ponto: um resistor vai ao ECHO e o outro ao GND. Isso é o divisor de tensão, não dois dispositivos disputando o pino. O GPIO recebe apenas a tensão dividida. Na imagem de referência, o **fio verde** é justamente a ligação desse nó até o GPIO18; ele não é um segundo dispositivo.

Cuidados:

- Confirmar o modelo e a tensão de alimentação do sensor. HC-SR04P e RCWL-1601 podem aceitar 3,3 V, mas o divisor **só pode ser dispensado se o módulo inteiro for alimentado em 3,3 V e a saída ECHO for garantidamente 3,3 V**. Se alimentar o módulo em 5 V, manter o divisor.
- O TRIG normalmente funciona com 3,3 V, mas isso não é garantido em todos os clones. Testar o módulo real; se não disparar de forma repetível, usar conversor de nível para 5 V.
- **Teste estático do divisor:** antes de ligar o fio ao GPIO34, desconectar o ECHO do sensor, aplicar 5 V na entrada do resistor de 10 kΩ e medir o nó. O multímetro deve ler cerca de 3,0 V. Não medir “durante o eco” com multímetro comum: o pulso é curto e a leitura será uma média baixa.
- Esperar pelo menos 60 ms entre disparos.
- O alvo deve ficar perpendicular e ter área suficiente; o datasheet recomenda superfície de pelo menos 0,5 m² para melhores resultados.
- Não colocar o buzzer colado no sensor: vibração e som podem atrapalhar a leitura.
- Não alimentar o HC-SR04 com a ESP32 desligada; isso pode injetar corrente nos GPIOs pelos caminhos de proteção.

### 6.3 BMP280

| BMP280 | Ligação |
| --- | --- |
| VCC | 3,3 V |
| GND | GND comum |
| SDA | GPIO21 |
| SCL | GPIO22 |
| CSB | 3,3 V (se exposto) |
| SDO | GND para 0x76 ou 3,3 V para 0x77 |

Cuidados:

- Existem versões **GY-BMP280-3.3 sem regulador** e versões **5 V com regulador/level shifter**. O chip BMP280 isolado não aceita 5 V. Conferir a serigrafia e o módulo real antes de ligar.
- O endereço I²C é 0x76 (SDO em GND) ou 0x77 (SDO em 3,3 V).
- O CSB precisa estar em nível alto para selecionar I²C.
- Não deixar SDO flutuando.
- Confirmar que os pull-ups do módulo vão para **3,3 V**. Se o módulo não tiver pull-ups, adicionar um par de 4,7 kΩ de SDA/SCL para 3,3 V.
- Ler o chip ID no registrador 0xD0: `0x58` indica BMP280; `0x60` indica BME280. Clones vendidos como BMP280 podem ser BME280; a ligação é a mesma, mas o driver muda.
- Rodar o barramento a **100 kHz** na protoboard; 400 kHz funciona, mas não é necessário.
- Instalar longe do regulador da ESP32 e do buzzer; o calor próprio e externo altera a temperatura.
- Deixar estabilizar por alguns minutos antes dos ensaios.

### 6.4 OLED SSD1306

| OLED | Ligação |
| --- | --- |
| VCC | 3,3 V |
| GND | GND comum |
| SDA | GPIO21 |
| SCL | GPIO22 |

Cuidados:

- Conferir a ordem dos pinos no módulo: alguns são `GND-VCC-SCL-SDA`, outros `VCC-GND-SCL-SDA`.
- Preferir 3,3 V; não puxar SDA/SCL para 5 V.
- A maioria dos módulos já tem pull-ups de 10 kΩ. Se OLED e BMP280 tiverem pull-ups, a associação fica em paralelo; isso normalmente funciona, mas não adicionar mais resistores sem necessidade.
- Confirmar que os pull-ups do OLED vão para **3,3 V**, nunca para 5 V. Se o módulo não tiver pull-ups, adicionar 4,7 kΩ para 3,3 V.
- Endereço comum: 0x3C; alguns módulos usam 0x3D.
- Alguns displays de 1,3" são SH1106, não SSD1306; confirmar o controlador.
- Rodar o I²C a **100 kHz** na protoboard; 400 kHz é possível, mas não é necessário.

### 6.5 Botão

| Botão | Ligação |
| --- | --- |
| Terminal 1 | GPIO27 |
| Terminal 2 | GND |

Usar pull-up interno da ESP32. O firmware deve tratar debounce de aproximadamente 30 ms e exigir liberação estável antes de nova medição.

### 6.6 Buzzer ativo

Se for um **módulo** com driver (VCC, GND e I/O), conferir a tensão, a corrente e se a entrada é ativa em nível alto ou baixo antes de ligar ao GPIO26.

Se for um **buzzer nu** de 2 terminais:

```text
GPIO26 ---- 1 kΩ ---- base do NPN
                      coletor ---- terminal negativo do buzzer
                      emissor ---- GND
V+ nominal do buzzer ------- terminal positivo do buzzer
```

- Alimentar o buzzer na **tensão nominal dele**. Não escolher 5 V ou 3,3 V livremente: um buzzer de 3,3 V em 5 V pode ser danificado ou consumir corrente demais.
- Usar 2N2222, BC547 ou equivalente. **Conferir a pinagem no datasheet**: BC547 (TO-92) costuma ser C-B-E; PN2222/2N2222A (TO-92) costuma ser E-B-C. A ordem física muda entre encapsulamentos e fabricantes.
- Colocar **10–100 kΩ entre a base do NPN e GND** para garantir buzzer desligado durante boot/reset. No firmware, configurar GPIO26 em nível baixo antes de habilitá-lo como saída.
- Para buzzer magnético, colocar um diodo 1N4148 em paralelo com o buzzer, com catodo no positivo.
- Medir a corrente do buzzer. Com 1 kΩ na base, o NPN suporta tipicamente 20–50 mA de coletor. Se o buzzer pedir mais, usar 680 Ω na base ou um transistor/MOSFET adequado; não usar o GPIO como fonte.
- O GPIO da ESP32 tem **máximo absoluto de ~40 mA (source) e ~28 mA (sink)**; o valor recomendado de projeto é bem menor, cerca de 20 mA. Aqui a base consome apenas alguns mA.
- Não ligar buzzer de corrente desconhecida diretamente no GPIO.
- Evitar GPIO14 para o buzzer: ele pode apresentar glitch durante o boot.
- A Figura 1 mostra o driver como bloco. Para os terminais do NPN, usar o esquema da Figura 7 e o datasheet do transistor.

## 7. Organização física da protoboard

1. Colocar a ESP32 em uma extremidade, com o USB acessível.
2. Colocar o HC-SR04 na extremidade oposta, com os transdutores voltados para fora e sem obstáculos à frente.
3. Deixar a antena da ESP32 livre; não cobrir com fios, metal ou a mão.
4. Separar trilhos: 5 V (vermelho), 3,3 V (laranja) e GND (preto).
5. Usar cores diferentes para sinais: TRIG, ECHO, SDA, SCL, botão e buzzer.
6. Conferir se as trilhas de alimentação da protoboard são contínuas; muitas são interrompidas no meio. Acrescentar jumpers se necessário.
7. Manter os fios do HC-SR04 curtos e afastados dos fios de I²C e do buzzer.
8. Colocar o BMP280 longe do regulador e do buzzer; deixar ventilado.
9. Fixar a placa e o sensor em uma base rígida (acrílico, madeira ou papelão grosso) para não mover durante os ensaios.
10. Aliviar a tensão do cabo USB com fita ou abraçadeira.

Capacitores recomendados:

- 100 nF entre VCC e GND do OLED;
- 100 nF entre VCC e GND do BMP280;
- 10 µF entre 3,3 V e GND, próximo à placa;
- **100–470 µF entre 5 V e GND**, próximo à placa, para os picos de Wi-Fi;
- 100 nF + 10 µF junto ao HC-SR04 se os fios forem longos;
- 100 nF em paralelo com o botão, opcional, se houver ruído.

### 7.1 Layout esquemático da protoboard

![Organização esquemática da protoboard](assets/layout-protoboard.svg)

*Figura 2 — Organização sugerida. O sensor fica na borda, voltado para fora; o BMP280 fica longe do regulador e do buzzer; a antena da ESP32 fica livre. A figura é fora de escala e não substitui o esquema elétrico.*

### 7.2 Referências visuais externas

As imagens externas **não são copiadas para este repositório público**, para respeitar os direitos dos autores. Os links das fontes estão em [`referencias/FONTES.md`](referencias/FONTES.md). Use-as apenas como referência interna.

**HC-SR04 com divisor no ECHO.** O desenho mostra o princípio correto do divisor: ECHO passa por um resistor e o nó vai para o GPIO, com outro resistor para GND. Os GPIOs e os valores dos resistores são diferentes dos nossos; no nosso plano, usar GPIO25/GPIO34 e 10 kΩ/15 kΩ.

*Figura 3 — Referência externa (link): HC-SR04 com divisor. Fonte: SolderHub (ver `FONTES.md`).*

**HC-SR04 + OLED em protoboard.** Serve para visualizar o posicionamento e o barramento I²C do OLED. **Não copiar a ligação do ECHO**: no original ele vai direto ao GPIO; no nosso caso, precisa passar pelo divisor.

*Figura 4 — Referência externa (link): HC-SR04 e OLED. Fonte: Random Nerd Tutorials (ver `FONTES.md`).*

**BMP280 + OLED + buzzer.** Serve para visualizar o BMP280 e o OLED compartilhando I²C e a posição do buzzer. **Não copiar o buzzer direto no GPIO** nem os LEDs; no nosso plano, o buzzer usa transistor e o BMP280 fica longe de fontes de calor.

*Figura 5 — Referência externa (link): BMP280, OLED e buzzer. Fonte: repositório de Milad Mohseni (ver `FONTES.md`).*

**Driver de buzzer com transistor NPN.** Exemplo de montagem física com S8050 e resistor de 1 kΩ na base. O nosso circuito pode usar 2N2222 ou BC547; o princípio é o mesmo.

*Figura 6 — Referência externa (link): buzzer com transistor NPN. Fonte: SunFounder (ver `FONTES.md`).*

*Figura 7 — Referência externa (link): esquema do driver NPN. Fonte: SunFounder (ver `FONTES.md`).*

### 7.3 Qual figura usar em cada etapa

| Etapa | Figura principal | Figura de apoio | O que adaptar |
| --- | --- | --- | --- |
| Alimentação e I²C | Figura 1 (esquema do grupo) | Figura 5 (BMP280/OLED) | 3,3 V, GND, SDA no GPIO21 e SCL no GPIO22; não copiar o buzzer direto nem os LEDs da referência |
| HC-SR04 | Figura 1 | Figura 3 (divisor) | 5 V e GND; TRIG no GPIO25; ECHO no GPIO34 via 10 kΩ/15 kΩ; não usar GPIO18 nem 1 kΩ/2 kΩ da referência |
| Botão | Figura 1 | Figura 2 (layout) | GPIO27 para GND; pull-up interno; não usar pinos de strapping |
| Buzzer | Figura 1 | Figuras 6 e 7 (NPN) | GPIO26; 1 kΩ na base; 2N2222/BC547; buzzer no 5 V; não copiar GPIO14/S8050 da referência |
| Organização física | Figura 2 (layout do grupo) | Figuras 4 e 5 | Sensor na borda; BMP280 longe do regulador/buzzer; antena livre; fios curtos |
| Ensaios | Figura 8 (bancada) | — | 20, 50 e 100 cm; alvo perpendicular; 10 repetições por distância |

**Regra prática:** use a **Figura 1** para conferir cada fio e a **Figura 2** para posicionar os módulos. As figuras externas servem apenas para visualizar o divisor, o driver do buzzer e o formato físico da montagem; os pinos e valores do nosso plano são os que valem.

### 7.4 Simulação no Wokwi (opcional)

O Wokwi é a plataforma mais próxima para visualizar o circuito, porque tem ESP32 DevKit V1, HC-SR04, OLED SSD1306, buzzer, botão e resistores. Ele **não tem BMP280**, então usamos o **BMP180** como substituto I²C.

Arquivos prontos: `sim/wokwi/diagram.json`, `sim/wokwi/sketch.ino` e `sim/wokwi/README.md`.

| Item | Wokwi | Montagem real |
| --- | --- | --- |
| Placa | ESP32 DevKit V1 | ESP32 DevKit V1 |
| Ultrassônico | HC-SR04 | HC-SR04 |
| OLED | SSD1306 | SSD1306 |
| Sensor ambiental | BMP180 (0x77) | BMP280 (0x76 ou 0x77) |
| Buzzer | Direto no GPIO26 | NPN + 1 kΩ na base + 100 kΩ pull-down |
| Firmware | Arduino (teste) | ESP-IDF/FreeRTOS |

**Use o Wokwi para:** conferir I²C, endereços, divisor, botão e lógica de medição.

**Não use o Wokwi para:** validar o BMP280 real, o driver NPN, o ESP-IDF, o Wi-Fi ou a precisão física. Para a montagem, a referência principal continua sendo a **Figura 1** e a **Figura 2**.

Teste rápido feito em 01/12/2026: o scanner encontrou `0x3C` e `0x77`; o botão acionou a medição; o HC-SR04 em 50 cm retornou 50,6 cm.

![Simulação no Wokwi com ESP32, HC-SR04, OLED, BMP180, buzzer e botão](assets/wokwi-sim.png)

*Figura 9 — Simulação no Wokwi. O BMP180 está no lugar do BMP280 e o buzzer está direto no GPIO26; o divisor, o I²C e a pinagem seguem o plano. Print em `sim/wokwi/screenshot.png`.*

## 8. Sequência de montagem

### Etapa 0 — Inventário

- Separar placa, módulos, jumpers, resistores, transistor e multímetro.
- Ler o silkscreen de cada módulo.
- Confirmar tensão de alimentação e ordem dos pinos.
- Não energizar nada ainda.

### Etapa 1 — Fixação mecânica

- Fixar a ESP32 e os módulos na base.
- Posicionar o HC-SR04 voltado para o lado do alvo.
- Deixar o OLED visível e o BMP280 ventilado.
- Identificar o botão e o buzzer.

### Etapa 2 — GND e alimentação

- Ligar primeiro todos os GND.
- Ligar 3,3 V ao OLED e ao BMP280.
- Ligar 5 V ao HC-SR04.
- Com o multímetro, conferir continuidade e ausência de curto entre 5 V, 3,3 V e GND.
- Só então conectar o USB.

### Etapa 3 — Teste da placa

- Medir o pino 5V/VIN e o 3V3 com a placa alimentada por USB.
- Preferir porta USB 3.0 (900 mA) se disponível; USB 2.0 fornece 500 mA após enumeração.
- Aceitar aproximadamente **4,5–5,5 V** no 5V/VIN (alguns clones têm diodo e entregam ~4,6 V) e **3,2–3,4 V** no 3V3.
- Verificar se a ESP32 inicializa e aparece no monitor serial.
- Se houver cheiro, calor excessivo ou queda de tensão, desligar imediatamente.

### Etapa 4 — I²C

- Conectar somente o OLED.
- Rodar um scanner I²C e confirmar 0x3C ou 0x3D.
- Conectar o BMP280 e rodar novamente; confirmar 0x76 ou 0x77.
- Se não aparecer, conferir SDA/SCL, alimentação, GND e pull-ups.

### Etapa 5 — Botão e buzzer

- Ligar o botão entre GPIO27 e GND.
- Testar leitura em nível alto (liberado) e baixo (pressionado).
- Conferir a tensão nominal e a corrente do buzzer antes de ligar.
- Ligar o buzzer com transistor, resistor de base e pull-down de 10–100 kΩ.
- Testar um pulso curto e confirmar que o buzzer não fica acionado durante o boot/reset.

### Etapa 6 — Ultrassônico

- Ligar VCC e GND do HC-SR04.
- Montar o divisor no ECHO, com o 10 kΩ do lado do ECHO e o 15 kΩ para GND.
- **Teste estático:** desconectar o ECHO do sensor, aplicar 5 V na entrada do 10 kΩ e medir o nó. O multímetro deve ler cerca de 3,0 V.
- Só depois ligar o nó ao GPIO34 e o TRIG ao GPIO25.
- Testar uma leitura com alvo a 20 cm. Para observar o pulso real, usar osciloscópio ou analisador lógico; o multímetro comum mostra apenas a média.

### Etapa 7 — Integração

- Executar o firmware com todos os módulos.
- Testar o ciclo local: botão → medição → OLED → buzzer.
- Só depois integrar o Wi-Fi.
- Registrar fotos da montagem e da pinagem final.

## 9. Testes por módulo

| Teste | Procedimento | Critério |
| --- | --- | --- |
| Alimentação | Medir 5V/VIN e 3V3 com multímetro, inclusive com Wi-Fi ativo e buzzer ligado | 4,5–5,5 V no 5V/VIN e 3,2–3,4 V no 3V3 |
| GND comum | Continuidade entre GND da placa e de cada módulo | Continuidade |
| I²C | Scanner com OLED e BMP280 conectados, barramento a 100 kHz | 0x3C/0x3D e 0x76/0x77 |
| OLED | Exibir texto de teste | Texto legível, sem flicker |
| BMP280 | Ler temperatura e comparar com termômetro | Valor plausível e estável |
| Botão | Ler GPIO liberado e pressionado | 3,3 V / 0 V |
| Buzzer | Conferir tensão/corrente nominais, pulso de 100 ms e boot | Som curto, sem bip no boot |
| HC-SR04 | Alvo a 20 cm | Eco detectado e distância coerente |
| Divisor ECHO | Teste estático: 5 V na entrada do 10 kΩ, medir o nó antes de ligar ao GPIO34 | ~3,0 V; nunca 5 V |
| Pulso ECHO | Apenas com osciloscópio/analisador lógico | Pulso alto de ~3,0 V, largura coerente |
| Integração | Botão → OLED/buzzer | Ciclo completo sem travar |

## 10. Setup dos ensaios

### Bancada

- Ambiente interno, sem vento, com temperatura estável.
- Sensor fixo e alvo plano, rígido e perpendicular.
- Alvo com área de pelo menos 0,5 m², se possível.
- Distâncias medidas da face dos transdutores até o alvo.
- Marcar 20, 50 e 100 cm com fita no chão ou na mesa.
- Evitar superfícies absorventes, inclinadas ou pequenas.
- Deixar o BMP280 estabilizar antes de começar.

![Bancada de ensaios vista de cima](assets/bancada-ensaios.svg)

*Figura 8 — Bancada de ensaios. Medir sempre da face dos transdutores até o alvo; marcar 20, 50 e 100 cm e manter o alvo perpendicular.*

### Série de medições

- 10 tentativas em cada distância (20, 50 e 100 cm).
- 5 ecos por tentativa.
- Registrar todas as tentativas, inclusive falhas.
- Medir a latência do botão até o resultado no OLED.
- Repetir com Wi-Fi ligado e desligado.

### Ficha de registro

| Campo | Exemplo |
| --- | --- |
| Data/hora | 2026-12-01 14:30 |
| Referência | 50,0 cm |
| Temperatura | 24,5 °C |
| Cinco tempos de eco | 2890, 2905, 2880, 3100, 2895 µs |
| Resultado | 49,8 cm |
| Estado | OK / instável / sem eco |
| Latência | 0,82 s |
| Rede | Wi-Fi ligado / desligado |
| Observações | alvo de papelão, sala silenciosa |

## 11. Critérios de aceite da montagem

- A placa liga e o monitor serial funciona.
- 5V/VIN fica em 4,5–5,5 V e 3V3 em 3,2–3,4 V, inclusive com Wi-Fi e buzzer ativos.
- OLED e BMP280 respondem no I²C a 100 kHz.
- O botão gera exatamente um comando por toque.
- O buzzer não bipa no boot, usa a tensão nominal e diferencia sucesso e erro.
- O HC-SR04 mede 20, 50 e 100 cm sem danificar o GPIO.
- A medição local funciona com Wi-Fi desligado.
- Pelo menos 9 de 10 leituras são válidas em cada posição.
- Erro absoluto médio ≤ 2 cm nas posições ensaiadas.
- Latência ≤ 1,5 s em pelo menos 9 de 10 tentativas.
- Após queda e retorno do Wi-Fi, a telemetria volta.
- Após reboot, o sistema não mostra uma leitura antiga como atual.

## 12. Riscos e planos B

| Risco | Prevenção | Plano B |
| --- | --- | --- |
| ECHO 5 V danificar GPIO | Divisor 10k/15k ou level shifter | Usar variante 3,3 V do sensor, alimentada em 3,3 V |
| BMP280 danificado por 5 V | Conferir módulo e usar 3,3 V | Usar DS18B20 ou módulo com regulador |
| Conflito de endereço I²C | Scanner e alteração de SDO/SA0 | Usar outro barramento ou endereço |
| Buzzer consumir corrente demais | Transistor, resistor de base e pull-down | Usar módulo com driver |
| Buzzer de 3,3 V alimentado em 5 V | Conferir tensão nominal e corrente | Alimentar na tensão correta |
| Transistor com pinagem invertida | Conferir datasheet do encapsulamento | Trocar por equivalente identificado |
| Leitura ultrassônica instável | Alvo plano, espera >60 ms, um sensor por vez | Ajustar filtro e distância |
| Brownout com Wi-Fi | USB adequada, bulk 100–470 µF, fios curtos | Fonte 5 V/1 A, sem USB simultâneo |
| Trilha da protoboard interrompida | Continuidade com multímetro | Jumpers entre trilhas |
| Temperatura do BMP280 alta | Longe do regulador/buzzer | Usar DS18B20 externo |
| Pinagem errada da placa | Confirmar modelo e pinout | Refazer tabela antes de ligar |
| Antena obstruída | Deixar a extremidade da antena livre | Reposicionar a placa |

## 13. Checklist antes de energizar

- [ ] Modelo da placa confirmado (30/38 pinos, WROOM/WROVER).
- [ ] Modelo e tensão do sensor ultrassônico confirmados.
- [ ] Tensão do OLED e do BMP280 confirmada.
- [ ] Pull-ups do I²C referenciados em 3,3 V.
- [ ] Chip ID do BMP280/BME280 lido (0x58/0x60).
- [ ] Divisor do ECHO montado e testado estaticamente em ~3,0 V.
- [ ] Buzzer na tensão nominal, com transistor e pull-down de base.
- [ ] Pinagem do transistor conferida no datasheet.
- [ ] GND comum em todos os módulos.
- [ ] Sem curto entre 5 V, 3,3 V e GND.
- [ ] Trilhas da protoboard contínuas.
- [ ] Nenhum fio solto encostando em outro.
- [ ] Cabo USB de dados.
- [ ] Porta USB direta; sem hub passivo.
- [ ] Medição do 5V/VIN feita na placa real.
- [ ] Multímetro disponível.
- [ ] Alvo e régua separados para os ensaios.
- [ ] Sem USB e fonte externa ligados ao mesmo tempo.

## 14. Referências

- ESPRESSIF. **ESP32 Series Datasheet v5.3** — pinos, strapping, limites elétricos e GPIOs 34–39. https://documentation.espressif.com/esp32_datasheet_en.html
- ESPRESSIF. **ESP-IDF GPIO & RTC GPIO** — restrições de GPIO, flash/PSRAM e pinos somente entrada. https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html
- SPARKFUN / ELECFREAKS. **HC-SR04 Datasheet** — 5 V, 15 mA, 40 kHz, 2–400 cm, 15°, alvo ≥ 0,5 m². https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf
- BOSCH. **BMP280 Datasheet** — 1,71–3,6 V, I²C 0x76/0x77, CSB/SDO. https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmp280-ds001.pdf
- SSD1306 / OLED I²C — 3,3 V, endereço 0x3C/0x3D, pull-ups e decoupling. https://doc.makerspace-amiens.fr/en/docs/tutorials/electronics/esp32-ssd1306-oled/
- STARTING ELECTRONICS. **Arduino Buzzer Circuit — active buzzer** — transistor, resistor de base e ligação do buzzer. https://startingelectronics.org/arduino-buzzer/
- SPARKFUN. **How to Use a Breadboard** — trilhas, alimentação e boas práticas. https://learn.sparkfun.com/tutorials/how-to-use-a-breadboard/all
- TEXAS INSTRUMENTS. **Ultrasonic Distance Measurement** — relação entre temperatura e velocidade do som. https://www.ti.com/lit/ug/tiduai8a/tiduai8a.pdf
