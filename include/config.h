#pragma once
#include <Arduino.h>

// ============================================================
//  PGM-FI Smart Gauge - การตั้งค่าทั้งหมดอยู่ที่ไฟล์นี้
// ============================================================

// ---------- จอ / ทัช (ESP32-2432S028R) ----------
#define SCREEN_W        320
#define SCREEN_H        240
#define SCREEN_ROTATION 1        // 1 = ปกติ, 3 = กลับหัว 180° (ทัชจะกลับให้อัตโนมัติ)
#define PIN_BL          21       // ไฟพื้นหลังจอ (PWM)
#define SCREEN_INVERT   0        // ส่งคำสั่งกลับขั้วสีให้จอ: 0 = INVOFF (พื้นดำ สีปกติ)  1 = INVON   ถ้าพื้นขาว/สีตรงข้ามให้สลับค่านี้

#define PIN_TOUCH_CLK   25
#define PIN_TOUCH_MOSI  32
#define PIN_TOUCH_MISO  39
#define PIN_TOUCH_CS    33
#define PIN_TOUCH_IRQ   36
// ค่า calibrate ทัช (ถ้าจิ้มแล้วตำแหน่งเพี้ยน ปรับตรงนี้)
#define TS_MINX 200
#define TS_MAXX 3700
#define TS_MINY 240
#define TS_MAXY 3800

// ---------- K-Line (ต่อผ่านวงจร L9637D / MC33290 ฯลฯ) ----------
#define K_BAUD          10400
#define PIN_K_RX        22       // CN1 pin IO22  (ต้องลดแรงดันเหลือ 3.3V !)
#define PIN_K_TX        27       // CN1 pin IO27
#define K_HAS_ECHO      1        // 1 = วงจร K-Line ส่งข้อมูลย้อนกลับมาที่ RX (ตรงกับสเปคที่ให้มา)
#define K_STRICT_CHECKSUM 0      // 1 = ทิ้งแพ็กเก็ตตอบกลับที่ checksum ไม่ผ่าน
#define K_REPLY_TIMEOUT_MS 250

// ---------- ค่าสเกลเกจ / โซนสี ----------
constexpr float RPM_MAX        = 12000.0f;  // เต็มสเกลวงล้อ
constexpr float RPM_WARN       = 8500.0f;   // เริ่มสีส้ม
constexpr float RPM_REDLINE    = 9500.0f;   // เรดไลน์ (แถบไฟเปลี่ยนเกียร์กระพริบ)
constexpr float RPM_SHIFT_START= 6000.0f;   // แถบ shift-light เริ่มติดที่รอบนี้

constexpr float EOT_COLD       = 60.0f;     // < นี้ = น้ำเงิน/ฟ้า (เครื่องยังเย็น)
constexpr float EOT_HOT        = 110.0f;    // > นี้ = เหลือง
constexpr float EOT_CRIT       = 125.0f;    // > นี้ = แดง

constexpr float BATT_LOW       = 11.8f;
constexpr float BATT_WARN_LOW  = 12.4f;
constexpr float BATT_HIGH      = 15.0f;

// ---------- UI ----------
#define FRAME_MS        28       // ~35 fps
#define HIST_MS         50       // กราฟ: เก็บตัวอย่างทุก 50 ms (300 จุด = 15 วินาที)

// ---------- NUI ssk Remap : AFR map recorder ----------
#define MAP_FILE        "/afrmap.bin"   // ไฟล์บันทึกใน flash (LittleFS)
#define TPS_TILE_USE_PCT 1              // 1 = ช่อง TPS ในหน้าใหม่แสดงค่า ECU 0-72.5 (ตรงกับแกนตาราง MAP)
                                        // 0 = แสดงสเกล 0-100%

// ---------- โหมดเด้ง ----------
#define BOUNCE_LOCK_VAL 0.998f   // ECU ที่ช่างล็อกโหมดแล้ว (ปิดค่าชดเชย): LTFT และ STFT จะนิ่งที่ค่านี้ และ MODE เป็น 0 หรือ 1 -> ไม่เตือน
#define BOUNCE_LOCK_TOL 0.003f   // ถ้า LTFT/STFT ไม่ใช่ค่านี้ หรือ MODE > 1 = ยังเป็นโหมดเด้ง -> หน้า HOME แจ้งเตือน "ล็อกโหมดด่วน"
                                 // (ค่า LTFT / STFT / MODE ที่แสดงอ่านจาก ECU จริง ไม่ได้ตั้งเอง)

// ---------- หน้า HOME ----------
#define HOME_USE_BG     1        // 1 = พื้นหลังสำเร็จรูปสวยแบบภาพต้นฉบับ (include/home_bg.h, ใช้ flash ~215 KB)   0 = วาดกรอบสดแบบเดิม

// ---------- หน้าบูต/รีบูต ----------
// ภาพบูตแต่ละรูปกินพื้นที่แอป ~150 KB และต้องอยู่ได้ในช่อง OTA (1.94 MB) -> เลือกว่าจะใส่รูปไหนลงเฟิร์มแวร์ด้วย SPLASH_MASK
#define SPLASH_MASK  0x01        // บิต: 1 = ช่านแซน  2 = Nat Phongchai  4 = Nui Remap (หมา)  8 = TAR ECU Remap   (เช่น 0x09 = ช่านแซน + TAR ; ถ้า build ขึ้น "program size too big" ให้ลดรูป)
#define SPLASH_IMAGE 5           // รูปที่ใช้: 1 = ช่านแซน  2 = Nat Phongchai  3 = Nui Remap  4 = TAR ECU Remap  5 = สุ่มจากรูปที่อยู่ใน SPLASH_MASK ทุกครั้งที่บูต
// ภาพบูตที่แปลงจากแอป: วางไฟล์ include/splash_custom.h (ดาวน์โหลดจากแอป ตั้งค่า > โลโก้หน้าบูตของเกจ) แล้ว build ใหม่ -> เฟิร์มแวร์ใช้ภาพนี้แทนภาพมาตรฐานทั้งหมดอัตโนมัติ (SPLASH_MASK/SPLASH_IMAGE ไม่มีผล)
#define SPLASH_MAP_LABEL 0       // 1 = วาดป้ายเล็ก "AFR MAP ..." มุมซ้ายบนทับภาพบูตที่ตั้งเอง   0 = ไม่วาด (ภาพเต็มสะอาด)

// ---------- เชื่อมแอปมือถือ (Wi-Fi) ----------
#define MOBILE_SSID  "NUI-GAUGE"     // ชื่อ Wi-Fi ที่เกจปล่อย
#define MOBILE_PASS  "12345678"      // รหัสผ่าน (ต้องยาว 8 ตัวขึ้นไป) ควรเปลี่ยนเป็นของตัวเอง
#define MOBILE_CH    6               // ช่อง Wi-Fi 1-11

// ---------- เซ็นเซอร์ O2 ----------
#define O2_FULLSCALE_V 1.0f      // แรงดัน O2 เมื่อไบต์จาก ECU = 255 (ปกติ 1.0 V) ; ถ้าค่าบนเกจไม่ตรงกับมิเตอร์ ปรับตัวเลขนี้ (เช่น 1.1)

// ---------- เชื่อมแอปมือถือ: บลูทูธ (BLE) เป็นหลัก ----------
#define BLE_NAME     "NUI-GAUGE"   // ชื่อที่เห็นตอนเลือกอุปกรณ์ในแอป
#define BLE_HID_PROFILE 1          // 1 = คอมไพล์โปรไฟล์ HID เข้าไป (เปิด/ปิดตอนใช้งานได้จากแอป: ตั้งค่า > การเชื่อมต่อ)   0 = ตัดออกทั้งหมด (BLE ล้วน)
#define BLE_HID_DEFAULT 1          // ค่าเริ่มต้นของเกจที่ยังไม่เคยตั้ง: 1 = เปิดโปรไฟล์ HID ให้มือถือจับคู่ในตั้งค่าบลูทูธได้
#define PIN_SAFE_BTN    0          // ปุ่ม BOOT บนบอร์ด: เปิดเครื่องแล้วกดค้าง 3 วินาทีภายใน 20 วินาทีแรก = โหมดปลอดภัย (ปิด HID + ล้างการจับคู่ + รีสตาร์ต) ใช้กู้เมื่อมือถือจับคู่ค้าง
                                   // หมายเหตุ: ถ้าเป็น 1 แล้วมือถือค้างที่ "กำลังจับคู่อุปกรณ์…" แอปอาจต่อ GATT ไม่ติดไปด้วย -> ตั้งเป็น 0 แล้วลืมอุปกรณ์ในตั้งค่ามือถือ
#define MOBILE_WEB_UI 0            // 1 = เกจเสิร์ฟหน้าเว็บแอปเต็มที่ http://192.168.4.1 (กินแฟลช ~137 KB)   0 = เสิร์ฟเฉพาะหน้าอัปเดต OTA เล็ก ๆ

// ---------- โมดูล GPS ของเกจ (NMEA) ----------
#define GPS_MODULE   1             // 1 = เปิดรับ GPS จากโมดูลที่ต่อกับเกจ   0 = ปิด (ใช้ GPS มือถืออย่างเดียว)
#define PIN_GPS_RX   35            // ขา IO35 (รับอย่างเดียว) <- ต่อกับขา TX ของโมดูล GPS ; ไฟ/GND ของโมดูลต่อแยก (ส่วนใหญ่ 3.3V หรือ 5V)
#define GPS_BAUD     9600          // NEO-6M/7M/8M ค่าเริ่มต้น 9600 (ถ้าตั้งโมดูลไว้อย่างอื่นให้แก้ตรงนี้)
