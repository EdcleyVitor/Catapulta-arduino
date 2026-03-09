#include <Stepper.h>
#include <Servo.h>

// --- CONFIGURAÇÕES DO MOTOR DE PASSO (28BYJ-48 com ULN2003) ---
const int passosPorGiro = 2048; 
// Sequência de pinos ajustada para a biblioteca Stepper (8, 10, 9, 11)
Stepper meuPasso(passosPorGiro, 8, 10, 9, 11);

// --- CONFIGURAÇÕES DO SERVO MOTOR ---
Servo meuServo;
float anguloServo = 90.0;     // Posição inicial (meio)
const int pinoServo = 6;

// --- PINOS DO JOYSTICK ---
const int pinoVRY = A0; // Controle do Motor de Passo (Eixo Y)
const int pinoVRX = A1; // Controle do Servo Motor (Eixo X)
const int pinoSW  = 2;  // Botão do Joystick (Clique)

void setup() {
  // Define a velocidade inicial do motor de passo (RPM)
  meuPasso.setSpeed(15); 
  
  // Inicializa o Servo
  meuServo.attach(pinoServo);    
  meuServo.write((int)anguloServo); 

  // Configura o botão do Joystick com resistor interno (puxa para 5V)
  pinMode(pinoSW, INPUT_PULLUP); 
  
  // Opcional: Inicia Serial para debug se precisar testar os valores
  // Serial.begin(9600);
}

void loop() {
  
  // --- LÓGICA DO BOTÃO (SW) - FUNÇÃO "CATAPULTA" ---
  // Quando pressionado, o pino vai para LOW
  if (digitalRead(pinoSW) == LOW) {
    meuServo.write(0); // Move o servo o mais rápido possível para 0°
  } 
  else {
    // Quando solto, o servo volta para a posição controlada pelo analógico
    meuServo.write((int)anguloServo);
  }

  // --- CONTROLE DO MOTOR DE PASSO (Eixo Y do Joystick) ---
  int leituraY = analogRead(pinoVRY);
  
  // Cria uma "zona morta" no meio (entre 462 e 562) para evitar movimentos sozinhos
  if (abs(leituraY - 512) > 50) { 
    // Mapeia a inclinação do joystick para a quantidade de passos
    int passosProporcionais = map(abs(leituraY - 512), 50, 512, 1, 80);
    
    if (leituraY > 512) {
      meuPasso.step(passosProporcionais); // Gira para um lado
    } else {
      meuPasso.step(-passosProporcionais); // Gira para o outro
    }
  }

  // --- CONTROLE SUAVE DO SERVO (Eixo X do Joystick) ---
  int leituraX = analogRead(pinoVRX);
  
  if (abs(leituraX - 512) > 50) {
    // Calcula a "velocidade" de mudança do ângulo
    float velServoProporcional = map(abs(leituraX - 512), 50, 512, 5, 80) / 10.0;
    
    if (leituraX > 512) {
      // Diminui o ângulo se inclinado para um lado
      if (anguloServo > 0) anguloServo -= velServoProporcional; 
    } 
    else {
      // Aumenta o ângulo se inclinado para o outro
      if (anguloServo < 180) anguloServo += velServoProporcional;
    }
  }

  // Pequeno delay para estabilidade do sistema
  delay(5); 
}
