//======================== 绝对距离跟随小车（20-40cm范围） ========================

int trig = A4, echo = A5;
int L_go = 5, L_back = 9, R_go = 6, R_back = 10;

int Lspeed = 180;      // 左速度
int Rspeed = 170;      // 右速度
int minDist = 10;        // 小于此值后退
int maxDist = 20;        // 大于此值前进
int safeMax = 50;       // 太远停止（可选）
int safeMin = 2;         // 太近强制后退

float getDist() {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  float d = pulseIn(echo, HIGH, 100000) * 0.034 / 2;
  if (d < 2) d = 2;
  if (d > 400) d = 400;
  return d;
}

void forward() {
  analogWrite(L_go, Lspeed); analogWrite(L_back, 0);
  analogWrite(R_go, Rspeed); analogWrite(R_back, 0);
}
void backward() {
  analogWrite(L_go, 0); analogWrite(L_back, Lspeed);
  analogWrite(R_go, 0); analogWrite(R_back, Rspeed);
}
void stop() {
  analogWrite(L_go, 0); analogWrite(L_back, 0);
  analogWrite(R_go, 0); analogWrite(R_back, 0);
}

void setup() {
  pinMode(trig, OUTPUT); pinMode(echo, INPUT);
  pinMode(L_go, OUTPUT); pinMode(L_back, OUTPUT);
  pinMode(R_go, OUTPUT); pinMode(R_back, OUTPUT);
  Serial.begin(9600);
  Serial.println("Absolute distance following: 20-40cm");
}

void loop() {
  float dist = getDist();

  // 安全边界
  if (dist < safeMin) {
    backward();
    Serial.println("Emergency back");
  }
  else if (dist > safeMax) {
    stop();
    Serial.println("Stop (too far)");
  }
  else if (dist < minDist) {
    backward();
    Serial.print("Back  dist="); Serial.println(dist);
  }
  else if (dist > maxDist) {
    forward();
    Serial.print("Forward dist="); Serial.println(dist);
  }
  else {
    stop();
    Serial.print("Stop  dist="); Serial.println(dist);
  }

  delay(50);  // 响应频率20Hz，稳定可靠
}
