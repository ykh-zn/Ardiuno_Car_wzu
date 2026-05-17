//==================== 绕行避障小车 ====================

// 引脚定义：超声波、舵机、电机驱动引脚
#define Trig A4          // 超声波触发信号引脚
#define Echo A5          // 超声波接收信号引脚
#define servopin 2       // 舵机控制引脚

int Left_motor_go = 5;    // 左电机正转引脚
int Left_motor_back = 9;  // 左电机反转引脚
int Right_motor_go = 6;   // 右电机正转引脚
int Right_motor_back = 10;// 右电机反转引脚

int avg = -25;

int speed_go_left = 180;     // 左轮前进速度
int speed_go_right = 170;    // 右轮前进速度
int speed_turn_left = 160;   // 左轮转弯速度
int speed_turn_right = 150;  // 右轮转弯速度

int front_threshold = 25;  // 触发避障的前方距离阈值 (cm)
int side_safe = 15;        // 选择转向方向的安全距离阈值 (cm)
int clear_dist = 40;       // 侧方距离大于此值认为已绕过障碍物 (cm)
int turn_90_time = 300;    // 原地转90°所需时间 (ms)，需根据实际校准
int back_time = 450;       // 后退时间 (ms)
int pass_time = 200;       // 绕过障碍物后额外前进时间 (ms)，确保车尾也越过

// 舵机单角度脉冲驱动函数：输出指定角度对应的PWM脉冲
void servopulse(int pin, int angle) {
  int pulsewidth = (angle * 11) + 500;  // 角度转脉冲宽度
  digitalWrite(pin, HIGH);              // 拉高舵机引脚
  delayMicroseconds(pulsewidth);        // 保持脉冲宽度
  digitalWrite(pin, LOW);               // 拉低舵机引脚
  delay(20 - pulsewidth / 1000);        // 延时完成周期
}

// 舵机角度设置函数：连续输出脉冲，让舵机稳定转到指定角度
void servo_write(int angle) {
  for (int i = 0; i < 15; i++) servopulse(servopin, angle);
}

// 超声波测距函数：连续测3次取中位数，减少误差，返回距离值(cm)
int get_distance() {
  int d[3];
  for (int i = 0; i < 3; i++) {
    digitalWrite(Trig, LOW);
    delayMicroseconds(2);
    digitalWrite(Trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(Trig, LOW);
    long duration = pulseIn(Echo, HIGH, 100000);  // 读取回波时间
    if (duration == 0) d[i] = 200;                // 超时赋值最大距离
    else d[i] = duration / 58;                    // 时间转距离(cm)
    if (d[i] < 2) d[i] = 2;
    if (d[i] > 400) d[i] = 400;
    delay(10);
  }
  // 排序取中位数，提高测距稳定性
  if (d[0] > d[1]) { int t = d[0]; d[0] = d[1]; d[1] = t; }
  if (d[1] > d[2]) { int t = d[1]; d[1] = d[2]; d[2] = t; }
  if (d[0] > d[1]) { int t = d[0]; d[0] = d[1]; d[1] = t; }
  return d[1];
}

// 小车前进函数：左右电机同时正转
void forward() {
  analogWrite(Left_motor_go, speed_go_left);
  analogWrite(Left_motor_back, 0);
  analogWrite(Right_motor_go, speed_go_right);
  analogWrite(Right_motor_back, 0);
}

// 小车后退函数：左右电机同时反转
void backward() {
  analogWrite(Left_motor_go, 0);
  analogWrite(Left_motor_back, speed_go_left);
  analogWrite(Right_motor_go, 0);
  analogWrite(Right_motor_back, speed_go_right);
}

// 小车停止函数：所有电机引脚输出0
void stop() {
  analogWrite(Left_motor_go, 0);
  analogWrite(Left_motor_back, 0);
  analogWrite(Right_motor_go, 0);
  analogWrite(Right_motor_back, 0);
}

// 小车原地左转函数：左电机反转、右电机正转
void turn_left() {
  analogWrite(Left_motor_go, 0);
  analogWrite(Left_motor_back, speed_turn_left);
  analogWrite(Right_motor_go, speed_turn_right);
  analogWrite(Right_motor_back, 0);
}

// 小车原地右转函数：左电机正转、右电机反转
void turn_right() {
  analogWrite(Left_motor_go, speed_turn_left);
  analogWrite(Left_motor_back, 0);
  analogWrite(Right_motor_go, 0);
  analogWrite(Right_motor_back, speed_turn_right);
}

// 初始化函数：只执行一次，设置引脚模式、串口、舵机归中
void setup() {
  pinMode(Left_motor_go, OUTPUT);
  pinMode(Left_motor_back, OUTPUT);
  pinMode(Right_motor_go, OUTPUT);
  pinMode(Right_motor_back, OUTPUT);
  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);
  pinMode(servopin, OUTPUT);
  Serial.begin(9600);       // 初始化串口波特率
  servo_write(90 + avg);          // 舵机转到正前方90°位置
  delay(500);
}

// 主循环函数：小车自动避障核心逻辑
void loop() {
  forward();                 // 小车默认前进
  int frontDist = get_distance();  // 获取前方障碍物距离

  if (frontDist < front_threshold) {  // 前方距离小于阈值，开始避障
    // -------------- 进入避障流程 --------------
    stop();
    delay(50);

    // 1. 舵机转左侧，测量左侧距离
    servo_write(180 + avg);
    delay(300);
    int leftDist = get_distance();
    if (leftDist < 3) leftDist = 0;

    // 2. 舵机转右侧，测量右侧距离
    servo_write(0 + avg);
    delay(300);
    int rightDist = get_distance();
    if (rightDist < 3) rightDist = 0;

    servo_write(90 + avg);  // 舵机回正
    delay(200);

    // 3. 判断左右侧是否安全，确定转向方向
    bool turnLeft = false;
    bool leftOK = (leftDist > side_safe);
    bool rightOK = (rightDist > side_safe);

    if (leftOK && rightOK) {
      turnLeft = (leftDist >= rightDist);  // 两侧都安全，选更远的一侧
    } else if (leftOK) {
      turnLeft = true;                     // 只有左侧安全
    } else if (rightOK) {
      turnLeft = false;                    // 只有右侧安全
    } 
//    else {
//      // 两侧都不安全，先后退再默认左转
//      backward();
//      delay(back_time);
//      stop();
//      delay(50);
//      turnLeft = true;
//    }

    // 4. 原地转向90度
    if (turnLeft) {
      turn_left();
    } else {
      turn_right();
    }
    delay(turn_90_time);
    stop();
    delay(100);

    // 5. 舵机转向侧面，监测障碍物边缘（左转看右侧，右转看左侧）
    int monitorAngle = turnLeft ? 0 + avg : 180 + avg;
    servo_write(monitorAngle);
    delay(300);

    // 6. 沿障碍物边缘前进，直到侧方无障碍物或超时
    unsigned long edgeStart = millis();
    while (millis() - edgeStart < 5000) {  // 最多沿边行驶5秒
      forward();
      int sideDist = get_distance();
      if (sideDist > clear_dist) break;    // 侧方距离足够，认为已绕过
      delay(50);
    }
    // 障碍物已越过，继续前进一段确保车尾也越过
    forward();
    delay(pass_time);
    stop();
    delay(100);

    // 7. 转回原行驶方向
    if (turnLeft) {
      turn_right();
    } else {
      turn_left();
    }
    delay(turn_90_time);
    stop();
    delay(100);

    // 8. 舵机归正，完成一次避障
    servo_write(90 + avg);
    delay(200);

  }
}
