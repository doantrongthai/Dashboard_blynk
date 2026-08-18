/* =====================================================================
   HỆ THỐNG IOT GIÁM SÁT MÔI TRƯỜNG & TỐI ƯU ĐIỆN NĂNG LỚP HỌC
   ESP32 Main + SHT30 (nhiệt độ/độ ẩm) + BH1750 (ánh sáng)
             + PZEM-004T (công suất/điện năng) + 4 Relay (2 quạt, 2 đèn)
   Nền tảng giám sát: Blynk (Web/Mobile Dashboard)
   ===================================================================== */

// ---------- 1. THÔNG TIN BLYNK (đã lấy từ Blynk Console) ----------
#define BLYNK_TEMPLATE_ID   "TMPL6fBpnbhij"
#define BLYNK_TEMPLATE_NAME "KHKT"
#define BLYNK_AUTH_TOKEN    "Iy3Et9UyspYZtJv9cOTAvhwtEIiGCayJ"
#define BLYNK_PRINT Serial

// ---------- 2. THƯ VIỆN ----------
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_SHT31.h>      // cảm biến SHT30 (nhiệt độ, độ ẩm)
#include <BH1750.h>               // cảm biến BH1750 (ánh sáng) - lib "BH1750" by claws
#include <PZEM004Tv30.h>          // công tơ điện PZEM-004T v3.0 - lib "PZEM004Tv30" by Jakub Mandula

// ---------- 3. WIFI ----------
char ssid[] = "TEN_WIFI_CUA_BAN";
char pass[] = "MAT_KHAU_WIFI";

// ---------- 4. ĐỊNH NGHĨA CHÂN (GPIO) ----------
// Cảm biến I2C dùng chung bus: SDA=21, SCL=22 (mặc định ESP32)
#define PZEM_RX_PIN 16   // ESP32 RX2 <- PZEM TX
#define PZEM_TX_PIN 17   // ESP32 TX2 -> PZEM RX

#define RELAY_QUAT1 25
#define RELAY_QUAT2 26
#define RELAY_DEN1  27
#define RELAY_DEN2  14

// Đa số module relay là LOW = đóng (bật). Đổi thành false nếu relay nhà anh là HIGH-trigger.
#define RELAY_ACTIVE_LOW true
#define RELAY_ON  (RELAY_ACTIVE_LOW ? LOW  : HIGH)
#define RELAY_OFF (RELAY_ACTIVE_LOW ? HIGH : LOW)

// ---------- 5. KHỞI TẠO ĐỐI TƯỢNG CẢM BIẾN ----------
Adafruit_SHT31 sht30 = Adafruit_SHT31();
BH1750 lightMeter;
HardwareSerial pzemSerial(2); // UART2
PZEM004Tv30 pzem(pzemSerial, PZEM_RX_PIN, PZEM_TX_PIN);

BlynkTimer timer;

// ---------- 6. HÀM ĐỌC CẢM BIẾN + ĐẨY DỮ LIỆU LÊN BLYNK ----------
void guiDuLieuCamBien() {
  float nhietDo = sht30.readTemperature();   // °C
  float doAm    = sht30.readHumidity();      // %
  float anhSang = lightMeter.readLightLevel(); // lux
  float congSuat = pzem.power();             // W
  float dienNang  = pzem.energy();           // kWh

  // Kiểm tra NaN (cảm biến lỗi/chưa đọc kịp) trước khi gửi
  if (!isnan(nhietDo)) Blynk.virtualWrite(V0, nhietDo);
  if (!isnan(doAm))    Blynk.virtualWrite(V1, doAm);
  if (anhSang >= 0)    Blynk.virtualWrite(V2, anhSang);
  if (!isnan(congSuat)) Blynk.virtualWrite(V3, congSuat);
  if (!isnan(dienNang))  Blynk.virtualWrite(V4, dienNang);

  Serial.printf("Nhiệt độ: %.1f C | Độ ẩm: %.1f %% | Ánh sáng: %.1f lux | Công suất: %.1f W | Điện năng: %.3f kWh\n",
                nhietDo, doAm, anhSang, congSuat, dienNang);
}

// ---------- 7. NHẬN LỆNH ĐIỀU KHIỂN TỪ DASHBOARD (SWITCH) ----------
BLYNK_WRITE(V5) { // Relay Quạt 1
  digitalWrite(RELAY_QUAT1, param.asInt() ? RELAY_ON : RELAY_OFF);
}
BLYNK_WRITE(V6) { // Relay Quạt 2
  digitalWrite(RELAY_QUAT2, param.asInt() ? RELAY_ON : RELAY_OFF);
}
BLYNK_WRITE(V7) { // Relay Đèn 1
  digitalWrite(RELAY_DEN1, param.asInt() ? RELAY_ON : RELAY_OFF);
}
BLYNK_WRITE(V8) { // Relay Đèn 2
  digitalWrite(RELAY_DEN2, param.asInt() ? RELAY_ON : RELAY_OFF);
}

// Đồng bộ trạng thái relay hiện tại lên dashboard mỗi khi ESP32 kết nối lại Blynk
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V5, V6, V7, V8);
}

// ---------- 8. SETUP ----------
void setup() {
  Serial.begin(115200);

  pinMode(RELAY_QUAT1, OUTPUT);
  pinMode(RELAY_QUAT2, OUTPUT);
  pinMode(RELAY_DEN1, OUTPUT);
  pinMode(RELAY_DEN2, OUTPUT);
  digitalWrite(RELAY_QUAT1, RELAY_OFF);
  digitalWrite(RELAY_QUAT2, RELAY_OFF);
  digitalWrite(RELAY_DEN1, RELAY_OFF);
  digitalWrite(RELAY_DEN2, RELAY_OFF);

  Wire.begin(); // SDA=21, SCL=22

  if (!sht30.begin(0x44)) {
    Serial.println("Không tìm thấy SHT30! Kiểm tra dây I2C.");
  }
  if (!lightMeter.begin()) {
    Serial.println("Không tìm thấy BH1750! Kiểm tra dây I2C.");
  }

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Cứ 2 giây đọc cảm biến 1 lần và gửi lên Blynk (tùy chỉnh theo yêu cầu <500ms nếu cần nhanh hơn)
  timer.setInterval(2000L, guiDuLieuCamBien);
}

// ---------- 9. LOOP ----------
void loop() {
  Blynk.run();
  timer.run();
}
