#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <M5Unified.h>
#include <M5GFX.h>


#define SD_SPI_CS_PIN   4
#define SD_SPI_SCK_PIN  18
#define SD_SPI_MISO_PIN 19
#define SD_SPI_MOSI_PIN 23

M5Canvas canvas(&M5.Display);

void setup() {
    // M5Unifiedの初期化
    auto cfg = M5.config();
    cfg.serial_baudrate = 115200;
    cfg.clear_display = true;
    cfg.output_power = false;
    cfg.internal_imu = true;
    cfg.internal_rtc = false;
    cfg.internal_mic = false;
    cfg.internal_spk = true;
    M5.begin(cfg);

    // ディスプレイの初期化
    M5.Display.setBrightness(128);
    M5.Display.setFont(&fonts::FreeMono12pt7b);
    M5.Display.setTextSize(1);
    M5.Display.setCursor(0, 0);
    M5.Display.fillScreen(BLACK);

    // IMUの初期化
    if(M5.Imu.isEnabled()){
        M5.Display.println("IMU is enabled.");
    } else {
        M5.Display.setTextColor(RED);
        M5.Display.println("IMU is not enabled.");
        while(true){ delay(1000); }
    }

    // SDカードの初期化
    SPI.begin(SD_SPI_SCK_PIN, SD_SPI_MISO_PIN, SD_SPI_MOSI_PIN, SD_SPI_CS_PIN);
    if (SD.begin(SD_SPI_CS_PIN, SPI, 25000000)) {
        M5.Display.println("SD Card Mount Success");
    }
    else {
        M5.Display.setTextColor(RED);
        M5.Display.println("SD Card Mount Failed");
        while(true){ delay(1000); }
    }

    // 起動待ち
    delay(1000);

    // キャンバスの初期化
    canvas.createSprite(M5.Lcd.width(), M5.Lcd.height());

    // ボタン表示    
    M5.Display.fillScreen(BLACK);
    M5.Display.fillRoundRect(30, 220, 80, 20, 10, M5.Display.color565(46, 139, 87));
    M5.Display.fillRoundRect(120, 220, 80, 20, 10, M5.Display.color565(255, 215, 0));
    M5.Display.setTextColor(WHITE);
    M5.Display.setCursor(35, 220);
    M5.Display.println("START");
    M5.Display.setCursor(130, 220);
    M5.Display.println("STOP");
}

void loop() {
    static uint32_t last_update_time = 0;
    uint64_t t = millis();
    // float ax, ay, az;
    // float gx, gy, gz;

    // M5.Imu.getAccelData(&ax, &ay, &az);
    // M5.Imu.getGyroData(&gx, &gy, &gz);

    // M5.Display.fillScreen(BLACK);
    // M5.Display.setCursor(0, 0);
    // M5.Display.setTextColor(WHITE);
    // M5.Display.printf("Accel [g]\n");
    // M5.Display.printf(" X: %.2f\n", ax);
    // M5.Display.printf(" Y: %.2f\n", ay);
    // M5.Display.printf(" Z: %.2f\n", az);


    

    // バッテリ残量を表示
    if(t - last_update_time > 10000) {
        int32_t battery = M5.Power.getBatteryLevel();
        M5.Display.fillRect(263, 0, 56, 20, BLACK);
        M5.Display.drawRoundRect(263, 0, 56, 20, 5, WHITE);
        if(battery > 75) {
            M5.Display.fillRoundRect(264, 1, 54, 18, 4, GREEN);
        } else if(battery > 50) {
            M5.Display.fillRoundRect(264, 1, 41, 18, 4, GREEN);
        } else if(battery > 25) {
            M5.Display.fillRoundRect(264, 1, 27, 18, 4, YELLOW);
        } else {
            M5.Display.fillRoundRect(264, 1, 14, 18, 4, GREEN);
        }
        char buf[8];
        sprintf(buf, "%d%%", battery);
        M5.Display.setTextColor(WHITE);
        M5.Display.drawRightString(buf, M5.Display.width()-1, 0);

        last_update_time = t;
    }   
    delay(10);
}
