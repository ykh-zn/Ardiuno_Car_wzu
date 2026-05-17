//============================黑线循迹小车========================================
//  红外传感器循迹程序
//  两个红外传感器检测黑线，自动修正方向
//=============================================================================

// 电机引脚
int L_go = 5, L_back = 9, R_go = 6, R_back = 10;

// 按键和蜂鸣器
int key = A0;
int beep = A1;

// 循迹传感器引脚
const int SensorRight = A2;  // 右循迹红外传感器
const int SensorLeft = A3;   // 左循迹红外传感器

// 传感器状态
int SL, SR;

// 速度常量（可自行调节）
const int STRAIGHT_SPEED_L = 110;  // 左轮直行PWM
const int STRAIGHT_SPEED_R = 135;  // 右轮直行PWM
const int TURN_SPEED_L = 110;      // 左轮转向PWM
const int TURN_SPEED_R = 135;      // 右轮转向PWM

void setup()
{
  pinMode(L_go, OUTPUT); pinMode(L_back, OUTPUT);
  pinMode(R_go, OUTPUT); pinMode(R_back, OUTPUT);
  pinMode(key, INPUT); pinMode(beep, OUTPUT);
  pinMode(SensorRight, INPUT); pinMode(SensorLeft, INPUT);
  Serial.begin(9600);
}

//=======================运动控制函数=========================

void forward() {
  analogWrite(L_go, STRAIGHT_SPEED_L); analogWrite(L_back, 0);
  analogWrite(R_go, STRAIGHT_SPEED_R); analogWrite(R_back, 0);
}

void stop() {
  analogWrite(L_go, 0); analogWrite(L_back, 0);
  analogWrite(R_go, 0); analogWrite(R_back, 0);
}

void turnLeft() {
  analogWrite(L_go, 0); analogWrite(L_back, 0);
  analogWrite(R_go, TURN_SPEED_R); analogWrite(R_back, 0);
}

void turnRight() {
  analogWrite(L_go, TURN_SPEED_L); analogWrite(L_back, 0);
  analogWrite(R_go, 0); analogWrite(R_back, 0);
}

//==========================================================

// 按键扫描
void keyscan()
{
  while (!digitalRead(key)) {}     // 等待按键按下
  while (digitalRead(key)) {       // 按键已按下
    delay(10);
    if (digitalRead(key) == HIGH) {
      digitalWrite(beep, HIGH);
      while (!digitalRead(key))    // 等待松开
        digitalWrite(beep, LOW);
    } else {
      digitalWrite(beep, LOW);
    }
  }
}

void loop()
{
  while (1)
  {
    SR = digitalRead(SensorRight);  // HIGH=白色, LOW=黑线
    SL = digitalRead(SensorLeft);   // HIGH=白色, LOW=黑线

    // 串口调试：打印传感器状态
    Serial.print("SL="); Serial.print(SL);
    Serial.print(" SR="); Serial.println(SR);

    if (SL == LOW && SR == LOW)
      forward();      // 两传感器都在黑线上 → 直行
    else if (SL == HIGH && SR == LOW)
      turnLeft();     // 左传感器偏出 → 左转修正
    else if (SR == HIGH && SL == LOW)
      turnRight();    // 右传感器偏出 → 右转修正
    else
      stop();         // 都不在黑线上 → 停车
  }
}
