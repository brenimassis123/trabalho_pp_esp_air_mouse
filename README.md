# Air Mouse com ESP32-S3

Mouse Bluetooth controlado pelo movimento da mão. Um ESP32-S3 lê o giroscópio de um MPU6050 e envia o movimento para o PC ou celular como se fosse um mouse BLE comum. Um botão faz o clique esquerdo e permite arrastar e soltar.

## Componentes

- ESP32-S3 SuperMini
- Sensor MPU6050 (acelerômetro e giroscópio)
- 1 botão (push button)

## Ligações

| MPU6050 / Botão | ESP32-S3 |
|-----------------|----------|
| SDA             | GPIO 8   |
| SCL             | GPIO 9   |
| VCC             | 3V3      |
| GND             | GND      |
| Botão           | GPIO 10 e GND |

O botão usa o pull-up interno, então não precisa de resistor.

## Como usar

1. Abra o projeto no VS Code com a extensão PlatformIO.
2. Compile e grave na placa (as bibliotecas são baixadas automaticamente pelo `platformio.ini`).
3. **Deixe a placa parada sobre a mesa ao ligar**: nesse momento o sensor é calibrado.
4. No PC ou celular, pareie com o dispositivo Bluetooth **"Mouse ESP32"**.
5. Mova a mão para mover o cursor. Segure o botão para clicar e arrastar.

## Ajustes

No início do `src/main.cpp`:

- `sensibilidade`: velocidade do cursor (padrão `0.08`).
- `deadzone`: ignora movimentos pequenos, como a tremedeira da mão (padrão `2.5`).

Se o cursor andar invertido, troque o sinal de `gy` ou `gx` no cálculo de `mov_x` / `mov_y`.

## Bibliotecas

- [MPU6050_light](https://github.com/rfetick/MPU6050_light)
- [ESP32-BLE-Mouse](https://github.com/T-vK/ESP32-BLE-Mouse)
