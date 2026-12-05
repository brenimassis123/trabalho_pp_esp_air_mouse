#include <Arduino.h>
#include <Wire.h>
#include <MPU6050_light.h>
#include <BleMouse.h>

// pinagem que funcionou na matriz do S3
#define SDA_PIN 8
#define SCL_PIN 9
#define BOTAO 10

MPU6050 mpu(Wire);
BleMouse bleMouse("Mouse ESP32", "Breno", 100); // (nome, fabricante, bateria)

// vars de controle do botao (debounce)
bool state_ant = HIGH;
unsigned long t_clique = 0;

// calibragem pro uso no ar
float sensibilidade = 0.08; // ajusta aqui se achar mto rapido/lento
float deadzone = 2.5;       // corta ruidos pequenos (tremedeira da mao)

void setup() {
  // usa pullup interno pra nao precisar de resistor fisico no botao
  pinMode(BOTAO, INPUT_PULLUP);

  // sobe o i2c nos pinos novos
  Wire.begin(SDA_PIN, SCL_PIN);
  
  // acorda o mpu e tira o erro inicial (offset)
  mpu.begin();
  delay(1000); // tempinho pra estabilizar
  mpu.calcOffsets(true, true); // IMPORTANTE: a placa tem q iniciar parada na mesa
  
  // sobe o periferico bluetooth
  bleMouse.begin();
}

void loop() {
  // atualiza os dados do sensor o mais rapido possivel
  mpu.update();

  // so processa a logica se o cel/pc tiver pareado
  if(bleMouse.isConnected()) {
    
    // pega a velocidade angular (AGORA USANDO Y PRA LATERAL)
    float gy = mpu.getGyroY(); 
    float gx = mpu.getGyroX();  

    // aplica a deadzone zerando variacoes mt pequenas
    if (abs(gy) < deadzone) gy = 0;
    if (abs(gx) < deadzone) gx = 0;

    // calcula deslocamento e converte pra int (a lib nao aceita float)
    // gy ta com sinal de menos pra nao espelhar a esquerda/direita. 
    // se ficar ao contrario ai na pratica, tira o menos.
    int mov_x = (int)(gy * sensibilidade);
    int mov_y = (int)(gx * sensibilidade);

    // manda pro pc
    if (mov_x != 0 || mov_y != 0) {
      bleMouse.move(mov_x, mov_y);
    }

  
        // (drag and drop)
    bool state_atual = digitalRead(BOTAO);
    
    // botao acabou de ser apertado 
    if (state_atual == LOW && state_ant == HIGH && (millis() - t_clique > 50)) {
      bleMouse.press(MOUSE_LEFT); // segura o clique
      t_clique = millis();
    }
    // botao acabou de ser solto 
    else if (state_atual == HIGH && state_ant == LOW && (millis() - t_clique > 50)) {
      bleMouse.release(MOUSE_LEFT); // solta o clique
      t_clique = millis();
    }
    
    // atualiza o estado pro loop de baixo
    state_ant = state_atual;
    
    // seguradinha de 10ms
    delay(10); 
  }
}