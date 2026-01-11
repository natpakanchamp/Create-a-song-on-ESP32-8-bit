#define BUZZER_PIN 21
#define Button_Pin 35
hw_timer_t *My_timer = NULL;

int melody[] = {1319, 1319, 1319, 1319, 1319, 1319, 1319, 1568, 1047, 1175, 1319};
int noteDurations[] = {200, 200, 400, 200, 200, 400, 200, 200, 200, 200, 800};

// 1. เปลี่ยนเป็น float เพื่อรองรับทศนิยม และใส่ ; ปิดท้าย
float a[] = {0.5, 0.75, 1.0, 1.25, 1.5}; 
int noteCount = sizeof(melody) / sizeof(int);

// 2. ใช้ volatile สำหรับตัวแปรที่ใช้ใน Interrupt
volatile int n = 0; 

void IRAM_ATTR onTimer() {
  digitalWrite(BUZZER_PIN, !digitalRead(BUZZER_PIN));
}

// 3. ปรับ ISR ให้วนลูปตามจำนวนสมาชิกใน Array a (0 ถึง 5)
void IRAM_ATTR IO_INT_ISR() {
  static unsigned long last_interrupt_time = 0;
  unsigned long interrupt_time = millis();
  
  // Simple Debounce: ป้องกันการกดปุ่มแล้วสัญญาณเด้งซ้ำๆ
  if (interrupt_time - last_interrupt_time > 200) {
    n = (n + 1) % 6; // 0=หยุด, 1-5=ระดับความเร็ว
  }
  last_interrupt_time = interrupt_time;
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  My_timer = timerBegin(1000000); 
  timerAttachInterrupt(My_timer, &onTimer);
  
  // GPIO 35 ไม่มี Internal Pull-up ต้องต่อตัวต้านทานภายนอก หรือใช้ขาอื่นที่มี Pull-up
  pinMode(Button_Pin, INPUT); 
  attachInterrupt(Button_Pin, IO_INT_ISR, RISING);
}

void loop() {
  // ถ้า n = 0 เพลงจะไม่เล่น
  if(n > 0) {
    for (int i = 0; i < noteCount; i++) {
      // ถ้าอยู่ๆ n กลายเป็น 0 ระหว่างเล่น ให้หยุดทันที
      if (n == 0) break;

      playTone(melody[i]);
      delay(noteDurations[i] / a[n - 1]); // n=1 ใช้ a[0], n=2 ใช้ a[1]...
      
      stopTone();
      delay(50); 
    }
    if (n > 0) delay(2000); 
  }
}

void playTone(int hz) {
  if (hz > 0) {
    uint64_t alarmValue = 1000000 / (hz * 2);
    timerAlarm(My_timer, alarmValue, true, 0);
    timerRestart(My_timer);
    timerStart(My_timer);
  }
}

void stopTone() {
  timerStop(My_timer);
  digitalWrite(BUZZER_PIN, LOW);
}