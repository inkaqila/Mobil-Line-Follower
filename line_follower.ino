// Line Follower - sensor 3 pin (OUT, GND, VCC), digital saja

// ---- SENSOR (OUT) ----
#define IR_LEFT   12     // OUT sensor kiri  -> pin 12
#define IR_RIGHT  11     // OUT sensor kanan -> pin 11

// Motor kanan
#define ENA  6
#define IN1  7
#define IN2  8

// Motor kiri
#define IN3  9
#define IN4  10
#define ENB  5

// ---- PENGATURAN ----
#define GARIS_HITAM  HIGH   // kalau belok terbalik / sensor kebalikan, ubah ke LOW

#define SPEED_MAJU    90
#define SPEED_LUAR   125
#define SPEED_DALAM   65
#define SAMPEL         3
#define DEBUG      false    // true = tampilkan nilai di Serial Monitor

int arahTerakhir = 0;       // -1 kiri, 1 kanan, 0 lurus
int hitungCetak = 0;

void setup() {
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  if (DEBUG) Serial.begin(9600);
  berhenti();
  delay(2000);
}

void loop() {
  bool kiri  = bacaGaris(IR_LEFT);
  bool kanan = bacaGaris(IR_RIGHT);

  if (DEBUG && ++hitungCetak >= 20) {
    hitungCetak = 0;
    Serial.print("Kiri: ");  Serial.print(kiri);
    Serial.print(" | Kanan: "); Serial.println(kanan);
  }

  if (!kiri && !kanan) {
    motor(SPEED_MAJU, SPEED_MAJU);
    arahTerakhir = 0;
  }
  else if (kiri && !kanan) {
    motor(-SPEED_DALAM, SPEED_LUAR);
    arahTerakhir = -1;
  }
  else if (!kiri && kanan) {
    motor(SPEED_LUAR, -SPEED_DALAM);
    arahTerakhir = 1;
  }
  else {
    if (arahTerakhir == -1)      motor(0, SPEED_MAJU);
    else if (arahTerakhir == 1)  motor(SPEED_MAJU, 0);
    else                         motor(SPEED_MAJU, SPEED_MAJU);
  }

  delay(5);
}

bool bacaGaris(int pin) {
  int hitung = 0;
  for (int i = 0; i < SAMPEL; i++) {
    if (digitalRead(pin) == GARIS_HITAM) hitung++;
  }
  return hitung > (SAMPEL / 2);
}

void motor(int kiri, int kanan) {
  // Motor kiri
  digitalWrite(IN3, kiri >= 0 ? HIGH : LOW);
  digitalWrite(IN4, kiri >= 0 ? LOW : HIGH);
  analogWrite(ENB, constrain(abs(kiri), 0, 255));

  // Motor kanan (arah dibalik karena polaritas kabel berlawanan)
  digitalWrite(IN1, kanan >= 0 ? LOW : HIGH);
  digitalWrite(IN2, kanan >= 0 ? HIGH : LOW);
  analogWrite(ENA, constrain(abs(kanan), 0, 255));
}

void berhenti() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
