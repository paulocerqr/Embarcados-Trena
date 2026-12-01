# Revisão técnica independente — plano de montagem

Data: 01/12/2026.

Modelos consultados:

- **GLM-5.3**
- **Qwen4 Max**
- **Kimi K3.1 Pro**

Escopo da revisão: `docs/plano-montagem.md`, `docs/assets/esquema-ligacao.svg`, `docs/assets/layout-protoboard.svg`, `docs/referencias/FONTES.md`, `README.md`, `main/main.c` e `main/medicao.c`.

## Veredito

**OK com correções.** Os três modelos concordaram que a topologia elétrica está correta no essencial:

- pinagem segura na ESP32 DevKit V1;
- divisor no ECHO correto;
- I²C todo em 3,3 V, sem conflito de endereços;
- buzzer com transistor NPN em low-side;
- alimentação por USB viável, com ressalvas de pico de corrente.

Nenhum modelo encontrou erro fatal. As correções aplicadas foram de robustez, segurança e clareza.

## Consenso entre os modelos

### Pinagem

- GPIO21/22 (SDA/SCL), GPIO25 (TRIG), GPIO34 (ECHO), GPIO27 (botão) e GPIO26 (buzzer) existem nas versões de 30 e 38 pinos da DevKit V1.
- Nenhum é strapping, flash ou PSRAM.
- GPIO34 é input-only, o que é ideal para ECHO: não tem pull interno e não pode ser configurado como saída por engano.
- GPIO26 é limpo no boot; GPIO14, usado em referências externas, pode glitchar e fazer o buzzer apitar no reset.

### Divisor do ECHO

- 10 kΩ entre ECHO e o nó; 15 kΩ entre o nó e GND; GPIO34 no nó.
- Tensão nominal: `5 × 15 / (10 + 15) = 3,0 V`.
- Corrente: `5 / 25k = 0,20 mA`.
- Se inverter os resistores, o nó fica em 2,0 V, abaixo do limiar de entrada alta (~2,475 V): leitura intermitente.
- A alternativa 1 kΩ/2 kΩ dá 3,33 V, muito próxima do máximo absoluto; 10 kΩ/15 kΩ é mais conservadora.
- Multímetro comum não mede bem o pulso do eco. O teste correto é estático: aplicar 5 V na entrada do 10 kΩ e medir o nó antes de ligar ao GPIO34. Para o pulso real, usar osciloscópio/analisador lógico.

### I²C

- BMP280 em 0x76/0x77 e OLED em 0x3C/0x3D não colidem.
- Pull-ups de ambos os módulos devem ir para 3,3 V, nunca 5 V.
- Com dois módulos de 10 kΩ, o equivalente é 5 kΩ; funciona bem a 100 kHz.
- Se faltar pull-up em algum módulo, adicionar 4,7 kΩ para 3,3 V.
- BMP280 e BME280 podem ser confundidos em clones; ler o chip ID 0xD0 (`0x58` = BMP280, `0x60` = BME280).

### Driver do buzzer

- GPIO26 → 1 kΩ → base do NPN; emissor ao GND; coletor ao negativo do buzzer; positivo do buzzer na tensão nominal.
- Corrente de base com 1 kΩ: cerca de 2,6 mA.
- 2N2222 e BC547 têm pinagens diferentes; conferir o datasheet do componente real.
- Adicionar 10–100 kΩ entre base e GND para garantir buzzer desligado no boot/reset.
- Para buzzer magnético, diodo 1N4148 em paralelo, com catodo no positivo.
- Medir a corrente do buzzer: se for alta, ajustar o resistor de base ou usar transistor/MOSFET adequado.

### Alimentação

- USB do notebook é aceitável; não há exigência de bateria.
- Consumo médio ~150–250 mA, mas picos de Wi-Fi podem chegar a ~500 mA.
- Uma porta USB 2.0 de 500 mA pode atender, mas não é garantia; preferir porta direta, cabo curto e, se possível, USB 3.0 (900 mA).
- Adicionar 100–470 µF no rail de 5 V, próximo à placa, além dos 100 nF por módulo.
- Medir 5V/VIN na placa real: alguns clones têm diodo e entregam ~4,5–4,8 V; em outros o pino é só entrada.
- Não ligar USB e fonte externa de 5 V ao mesmo tempo sem confirmar isolação.
- Manter o brownout detector habilitado.

### Figuras

- **Figura 1** (`docs/assets/esquema-ligacao.svg`) é a referência principal de ligação.
- **Figura 2** (`docs/assets/layout-protoboard.svg`) serve apenas para posicionamento físico.
- Figura 3 (SolderHub): usar só o princípio do divisor; não copiar GPIO4/18 nem 1 k/2 k.
- Figura 4 (Random Nerd): não copiar o ECHO direto no GPIO.
- Figura 5 (Milad): não copiar o buzzer direto no GPIO nem os LEDs.
- Figuras 6/7 (SunFounder): não copiar GPIO14 nem a pinagem do S8050; usar só o princípio do driver NPN.

## Divergências e como foram resolvidas

| Tema | Divergência | Decisão |
| --- | --- | --- |
| Regulador do BMP280 | “A maioria tem LDO” vs “muitos não têm” | Existem versões 3,3 V sem regulador e versões 5 V com regulador; conferir o módulo real. |
| Pull-down da base | 10 kΩ vs 100 kΩ vs opcional | Adotado 10–100 kΩ, com recomendação de 100 kΩ. |
| Capacitor de bulk | 47 µF vs 100–470 µF | Adotado 100–470 µF no rail de 5 V. |
| HC-SR04P/RCWL | “Dispensa divisor” vs “só se alimentado em 3,3 V” | Só dispensar o divisor se o módulo inteiro for alimentado em 3,3 V e a saída for 3,3 V. |
| Teste do divisor | Multímetro durante o eco vs teste estático | Adotado teste estático antes de ligar o GPIO34; pulso real só com osciloscópio. |
| Corrente do GPIO | “40 mA típico” vs “40 mA é máximo absoluto” | Corrigido para máximo absoluto ~40 mA; recomendado ≤20 mA. |

## Correções aplicadas no plano

- Teste estático do divisor antes de conectar o GPIO34.
- Aviso sobre variantes do HC-SR04 e do divisor.
- Teste do TRIG com 3,3 V e plano B com conversor de nível.
- Pull-down de 10–100 kΩ na base do NPN.
- Aviso sobre pinagem BC547 vs 2N2222.
- Correção da tensão/corrente do buzzer.
- Capacitor de bulk de 100–470 µF no 5 V.
- Medição do 5V/VIN na placa real.
- Aviso para não usar USB e fonte externa ao mesmo tempo.
- Correção do critério de alimentação (4,5–5,5 V no 5V/VIN).
- I²C a 100 kHz e pull-ups em 3,3 V.
- Leitura do chip ID do BMP280/BME280.
- Renomeação de “Pinos a evitar” para “Pinos com restrição”, incluindo GPIO34 como entrada.
- Aviso sobre GPIO14 para buzzer.
- Checklist e critérios de aceite atualizados.

## Confirmações físicas pendentes

- Contagem de pinos (30/38) e módulo (WROOM/WROVER) da DevKit.
- Tensão efetiva do pino 5V/VIN.
- Variante do HC-SR04 (5 V clássico, P, RCWL-1601 etc.).
- Controlador do OLED (SSD1306 vs SH1106), endereço e ordem dos pinos.
- BMP280 vs BME280, presença de regulador e pull-ups.
- Tensão e corrente nominais do buzzer.
- Pinagem real do transistor do kit.
- Porta USB do notebook a ser usada.

## Conclusão

O plano está consistente e pode ser usado como base de montagem. As correções aplicadas eliminam os riscos apontados pelos três modelos. A montagem só deve ser energizada depois de confirmar os modelos físicos, testar o divisor estaticamente e medir as tensões de alimentação.
