// ===== Sensor Ultrassônico =====
#define TRIG 2
#define ECHO 3

// ===== Motor Esquerdo =====
#define IN1 8
#define IN2 9

// ===== Motor Direito =====
#define IN3 10
#define IN4 11

// ===== Ponte H =====
#define ENA 5
#define ENB 6

#define DIST_OBSTACULO 30
#define TEMPO_GIRO_45 450  // ajuste fino
#define VELOCIDADE 150

float distancia;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  digitalWrite(ENA, VELOCIDADE);
  digitalWrite(ENB, VELOCIDADE);

  Serial.begin(9600);
}

void loop() {
  distancia = medirDistancia();

  Serial.print("Distancia: ");
  Serial.println(distancia);

  if (distancia <= DIST_OBSTACULO) {
    evitarObstaculo();
  } else {
    frente();
  }

  delay(100);
}

// ===== Lógica de desvio =====
void evitarObstaculo() {
  parar();
  delay(200);

  // 1️⃣ Gira 45° para a esquerda
  girarEsquerda45();
  delay(200);

  if (medirDistancia() > DIST_OBSTACULO) return;

  // 2️⃣ Volta para posição original
  girarDireita45();
  delay(200);

  // 3️⃣ Gira 45° para a direita
  girarDireita45();
  delay(200);

  if (medirDistancia() > DIST_OBSTACULO) return;

  // 4️⃣ Gira mais 45° para a direita (total 90°)
  girarDireita45();
  delay(200);
}

// ===== Sensor =====
float medirDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long tempo = pulseIn(ECHO, HIGH, 30000);
  if (tempo == 0) return 999;

  return tempo * 0.034 / 2;
}

// ===== Movimento =====
void frente() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void parar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void girarEsquerda45() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  delay(TEMPO_GIRO_45);
  parar();
}

void girarDireita45() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(TEMPO_GIRO_45);
  parar();
}
