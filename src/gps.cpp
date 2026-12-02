#include "gps.h"
#include "config.h"

// ---------------- ค่าล่าสุดจากโมดูล (เขียนจาก task บน core 0 / อ่านจากจอ core 1) ----------------
static volatile float    g_kmh = 0;
static volatile uint32_t g_kmhT = 0;           // เวลาที่ได้ RMC สถานะ A ล่าสุด (0 = ยังไม่ล็อก)
static volatile uint32_t g_seq = 0;            // เพิ่มทุกครั้งที่ได้พิกัดใหม่ (RMC A)
static volatile uint32_t g_nmeaT = 0;          // เวลาที่ได้ประโยค NMEA ที่ checksum ถูกล่าสุด
static volatile int      g_used = -1, g_vis = -1, g_acc = -1;
static volatile float    g_cn0 = 0;
static volatile uint32_t g_satT = 0;

// GSV : เก็บแยกตามระบบดาวเทียม (GP/GL/GA/GB...) แล้วรวม
constexpr int NTALK = 5;
static int   visT[NTALK], finSum[NTALK], finCnt[NTALK], accSum[NTALK], accCnt[NTALK];

static int talkerIdx(const char* f0) {         // f0 = "GPGSV" ...
  switch (f0[0]) {
    case 'G': return f0[1] == 'P' ? 0 : (f0[1] == 'L' ? 1 : (f0[1] == 'A' ? 2 : (f0[1] == 'B' ? 3 : 4)));
    case 'B': return 3;
    default:  return 4;
  }
}
static void gsvTotals() {
  int vis = 0, sum = 0, cnt = 0;
  for (int i = 0; i < NTALK; i++) { vis += visT[i]; sum += finSum[i]; cnt += finCnt[i]; }
  g_vis = vis; g_cn0 = cnt ? (float)sum / cnt : 0; g_satT = millis() | 1;
}

static void handle(char* s) {                  // s = "$GPRMC,....*hh"
  char* star = strchr(s, '*');
  if (!star) return;
  uint8_t cs = 0;
  for (char* p = s + 1; p < star; p++) cs ^= (uint8_t)*p;
  if (cs != (uint8_t)strtoul(star + 1, nullptr, 16)) return;
  *star = 0;
  g_nmeaT = millis() | 1;
  char* f[24]; int n = 0;                       // แยกฟิลด์ (ฟิลด์ว่างยังนับ)
  f[n++] = s + 1;
  for (char* p = s + 1; *p && n < 24; p++) if (*p == ',') { *p = 0; f[n++] = p + 1; }
  if (strlen(f[0]) < 5) return;
  const char* ty = f[0] + 2;
  if (!strcmp(ty, "RMC") && n > 7) {            // 2 = สถานะ A/V , 7 = ความเร็ว (knot)
    if (f[2][0] == 'A') {
      float kmh = atof(f[7]) * 1.852f;
      if (kmh < 1.5f) kmh = 0;                  // กันค่าแกว่งตอนจอดนิ่ง
      g_kmh = kmh; g_kmhT = millis() | 1; g_seq = g_seq + 1;
    } else g_kmhT = 0;                          // เสียการล็อก
  } else if (!strcmp(ty, "GGA") && n > 8) {     // 6 = คุณภาพ , 7 = จำนวนดาวเทียมที่ใช้ , 8 = HDOP
    g_used = atoi(f[7]);
    g_acc = (atoi(f[6]) > 0 && f[8][0]) ? (int)(atof(f[8]) * 3.0f + 0.5f) : -1;   // ประมาณความแม่นยำ (m) ~ HDOP x 3
    g_satT = millis() | 1;
  } else if (!strcmp(ty, "GSV") && n > 3) {     // 1 = จำนวนข้อความ , 2 = ลำดับ , 3 = ดาวเทียมที่เห็น , 4.. = (prn,elev,az,snr) x4
    const int t = talkerIdx(f[0]), tot = atoi(f[1]), num = atoi(f[2]);
    visT[t] = atoi(f[3]);
    if (num == 1) { accSum[t] = 0; accCnt[t] = 0; }
    for (int i = 4; i + 3 < n; i += 4) { int snr = atoi(f[i + 3]); if (snr > 0) { accSum[t] += snr; accCnt[t]++; } }
    if (num >= tot) { finSum[t] = accSum[t]; finCnt[t] = accCnt[t]; gsvTotals(); }
  }
}

static void feed(char c) {
  static char buf[128]; static uint8_t len = 0;
  if (c == '$') { len = 0; buf[len++] = c; return; }
  if (!len) return;
  if (c == '\r' || c == '\n') { buf[len] = 0; handle(buf); len = 0; return; }
  if (len < sizeof buf - 1) buf[len++] = c; else len = 0;
}
static void gpsTask(void*) {
  for (;;) {
    while (Serial1.available()) feed((char)Serial1.read());
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
void gpsBegin() {
#if GPS_MODULE
  Serial1.setRxBufferSize(512);
  Serial1.begin(GPS_BAUD, SERIAL_8N1, PIN_GPS_RX, -1);      // รับอย่างเดียว (ไม่ใช้ขา TX)
  xTaskCreatePinnedToCore(gpsTask, "gps", 3072, nullptr, 1, nullptr, 0);
#endif
}

// ---------------- โมดูล ----------------
bool gpsModuleAlive() { uint32_t t = g_nmeaT; return t && (int32_t)(millis() - t) < 3000; }
bool gpsModuleSpeed(float& kmh) {
  uint32_t t = g_kmhT;
  if (!t || (int32_t)(millis() - t) > 3000) return false;
  kmh = g_kmh; return true;
}

// ---------------- เลือกแหล่ง : มือถือก่อน (ถ้าต่ออยู่และมีค่า GPS สด) ไม่งั้นโมดูล ----------------
static bool phoneSpeed(float& k) { return mobileClients() > 0 && mobileSpeed(k); }
int  navSource() {
  float k;
  if (phoneSpeed(k)) return NAV_PHONE;
  if (gpsModuleSpeed(k)) return NAV_MODULE;
  return NAV_NONE;
}
bool navAvailable() { return mobileClients() > 0 || gpsModuleAlive(); }
bool navSpeed(float& kmh) { return phoneSpeed(kmh) || gpsModuleSpeed(kmh); }
bool navSat(MobSat& s) {
  if (mobileClients() > 0 && mobileSat(s)) return true;
  uint32_t t = g_satT;
  if (!t || (int32_t)(millis() - t) > 5000) return false;
  s.vis = g_vis; s.used = g_used; s.acc = g_acc; s.cn0 = g_cn0;
  return true;
}
bool navFix(float& kmh, uint32_t& tms, uint32_t& seq) {
  float k;
  if (phoneSpeed(k) || !gpsModuleSpeed(k)) {    // มือถือมีค่า (หรือไม่มีทั้งคู่) -> ตามมือถือ
    if (mobileClients() > 0 && mobileFix(kmh, tms, seq)) return true;
    if (!gpsModuleSpeed(k)) return false;
  }
  uint32_t t = g_kmhT;
  if (!t) return false;
  kmh = g_kmh; tms = t; seq = 0x80000000UL | g_seq;
  return true;
}
