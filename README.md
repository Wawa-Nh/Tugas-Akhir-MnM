# Perancangan dan Implementasi Sistem Kontrol Suhu Otomatis Berbasis ESP32 dengan Pengaturan Kecepatan Kipas Menggunakan PWM 

Kode ini dirancang agar dapat dikompilasi pada platform **Arduino IDE,** dan tertulis dalam bahasa C++.
Source code untuk tugas akhir ini tertera pada file **coolingsystem.ino** yang dapat diakses dari repositori ini.

# Konfigurasi

Pertama, dependensi library yang dibutuhkan untuk menjalankan source code disertakan sebagai berikut:
- **AccelStepper,** tautan: https://www.airspayce.com/mikem/arduino/AccelStepper/
  > Digunakan sebagai pembungkus objek AccelStepper yang merepresentasikan objek motor stepper dan fungsinya pada kode di Arduino IDE.
- **LiquidCrystal_I2C,** tautan: https://github.com/markub3327/LiquidCrystal_I2C
  > Digunakan sebagai sarana kontrol untuk perangkat LCD I2C.

Selain itu, ada juga dependensi board handler yang harus diunduh agar Arduino IDE dapat mengenal dan melakukan upload kode pada board ESP32.
- **Esp32 by Espressif Systems,** tautan: https://github.com/espressif/arduino-esp32
  > Diperlukan agar dapat memilih board "ESP32 Dev Module"

Untuk implementasi, board yang digunakan berupa model **ESP32 D - 38 Pin Wi-Fi/Bluetooth**
ESP32 terhubung secara serial melalui kabel USB-to-UART yang terhubung melalui hubungan VCP (Virtual COM Port) seperti COM3 dengan komputer.

Penerjemahan data antara komputer dan UART ditangani oleh chip CP2102 pada ESP32 dengan dependensi driver berikut pada komputer:
- **CP210x USB to UART Bridge VCP Drivers by Silicon Labs** Tautan: https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers
  > Driver yang digunakan berupa **CP210x Universal Windows Driver**.

# Kompilasi

Pada Arduino IDE, **pastikan semua dependensi sudah diunduh** sebelum kode dijalankan. Ini dapat dipastikan dengan memeriksa tab **Boards Manager** dan **Library Manager**.
Jika semua dependensi sudah tersedia dan siap digunakan, lakukan setup dan jalankan kompilasi dengan cara berikut"

1. Seleksi board yang digunakan melalui Tools > Board > esp32 > ESP32 Dev Module
2. Seleksi port yang digunakan melalui Tools > Port > COM3 (atau port lain yang muncul seperti /dev/ttyUSB0 di linux)
   > Jika tidak muncul, maka sesuaikan dengan yang terbaca pada software seperti Device manager
3. Pastikan 'ESP32 Dev Module' telah muncul sebagai pilihan dropdown di bagian kanan tombol _Start Debugging_.
4. Lakukan Tools > Serial Monitor (Atau shortcut ctrl + shift + M) untuk membuka serial monitor.
5. Atur properti serial monitor sehingga menggunakan 'New Line' dan '115200 baud' agar sesuai dengan inisialisasi Serial.begin() pada kode.

# Dokumentasi

Adapun dokumentasi rangkaian disertakan sebagai berikut:


