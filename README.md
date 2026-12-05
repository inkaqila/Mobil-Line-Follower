#  Mobil Line Follower Berbasis Mikrokontroler Arduino Uno

> **Tugas Besar Ujian Tengah Semester (UTS) — Praktikum Internet of Things**  
> **Program Studi Teknik Informatika, Fakultas Teknologi Informasi**  
> **Universitas Bale Bandung — Tahun Ajaran 2026 Ganjil**  
> **Dosen Pengampu:** Mohammad Bayu Anggara, S.Kom., M.Kom.

---

## Deskripsi Project

**Mobil Line Follower** adalah prototipe robot bergerak otonom (*autonomous mobile robot*) yang dirancang untuk mendeteksi dan mengikuti garis lintasan (garis hitam di atas permukaan latar putih) secara mandiri tanpa kendali manual.

Sistem ini menggunakan mikrokontroler **Arduino Uno R3 (CH340)** sebagai pusat kendali yang memproses sinyal digital dari **dua buah modul sensor inframerah (IR)** di bagian depan, kemudian mengendalikan arah putaran dan kecepatan motor DC melalui **driver motor L298N** menggunakan sinyal *Pulse Width Modulation* (**PWM**). Secara mekanik, robot menggunakan rangka akrilik empat roda dengan sistem penggerak **2WD (*Rear-Wheel Drive*)** pada dua roda belakang (sementara dinamo dan *gear* pada kedua roda depan dilepas sebagai roda pasif/*free-wheel*) guna mengoptimalkan efisiensi arus daya dari **baterai 9V**.

---

## Daftar Anggota Kelompok 2

| No | Nama Lengkap | NIM | Kelas | Peran / Kontribusi |
| :---: | :--- | :---: | :---: | :--- |
| 1 | **Inka Aqila Nurfalqi** | `301230043` | 7A | Koordinasi kelompok, penyusunan laporan tutorial, dokumentasi pengujian, dan produksi video tutorial |
| 2 | **Risda Nurajizah** | `301230008` | 7A | Desain mekanik *chassis* dan pemrograman *firmware* (Arduino IDE) |
| 3 | **Rahma Fauzi Nurul Islami** | `301230056` | 7A | Perancangan *hardware* dan perakitan rangkaian elektrik |
| 4 | **Nisa Muziyawati** | `301230045` | 7B | Kalibrasi lintasan uji dan penyusunan *slide* presentasi |
| 5 | **Muhammad Nazriel Hilman Abdilah** | `301230034` | 7B | Perancangan *hardware* dan pengujian motor DC (konfigurasi 2WD & catu daya) |

---

## Daftar Alat dan Bahan

| No | Nama Komponen | Spesifikasi | Jumlah | Fungsi |
| :---: | :--- | :--- | :---: | :--- |
| 1 | **Arduino Uno R3 (SMD)** | Mikrokontroler ATmega328P, 5V, Chip USB CH340 | 1 unit | Pusat pemrosesan logika sensor dan pengendali sinyal PWM |
| 2 | **Driver Motor L298N** | Dual H-Bridge, 5V–35V, maks. 2A/kanal | 1 unit | Mengatur arah putaran dan kecepatan motor DC kiri & kanan |
| 3 | **Sensor Inframerah (IR)** | Modul IR Line/Obstacle biru (IC LM393, 3.3V–5V) | 2 unit | Mendeteksi kontras pantulan cahaya garis hitam vs latar putih |
| 4 | **Motor DC Gearbox + Roda** | 3V–6V DC, rasio gear 1:48, ban karet | 4 set | Roda mekanik 2WD (2 motor belakang aktif, 2 roda depan pasif) |
| 5 | **Chassis Mobil Robot** | Akrilik transparan 2 tingkat + *spacer* kuningan & mur baut | 1 set | Rangka utama dudukan komponen elektronik dan motor |
| 6 | **Baterai 9V + Soket** | Baterai kotak 9V DC & konektor snap | 1 set | Sumber catu daya utama untuk L298N dan Arduino Uno |
| 7 | **Kabel Jumper** | *Male-to-Male*, *Male-to-Female*, *Female-to-Female* | 1 paket | Menghubungkan jalur sinyal dan daya antar pin komponen |
| 8 | **Kabel Data USB Type-B** | Kabel USB biru Arduino Uno ke komputer | 1 unit | Media unggah (*upload*) program dari Arduino IDE |
| 9 | **Peralatan Pendukung** | *Double tape* busa, timah solder, obeng kecil, isolasi hitam | 1 set | Perakitan bodi, isolator papan, kalibrasi trimpot, & jalur uji |
| 10 | **Perangkat Lunak** | Arduino IDE & Driver Serial `CH341SER.EXE` | 1 paket | Penulisan, kompilasi, dan *upload* kode C/C++ ke mikrokontroler |

---

##  Konfigurasi Pin (*Pinout*)

### 1. Jalur Catu Daya (*Power Supply*)
* **Baterai 9V (`+` Merah)** ➔ Terminal **`+12V`** (L298N)
* **Baterai 9V (`-` Hitam)** ➔ Terminal **`GND`** (L298N)
* **Terminal `+12V` (L298N)** ➔ Pin **`Vin`** (Arduino Uno)
* **Terminal `GND` (L298N)** ➔ Pin **`GND`** (Arduino Uno)

### 2. Jalur Sinyal Kendali Motor (L298N ➔ Arduino Uno)
* **`ENA`** ➔ Pin Digital **`11`** *(PWM Motor Kiri)*
* **`IN1`** ➔ Pin Digital **`10`**
* **`IN2`** ➔ Pin Digital **`9`**
* **`IN3`** ➔ Pin Digital **`8`**
* **`IN4`** ➔ Pin Digital **`7`**
* **`ENB`** ➔ Pin Digital **`6`** *(PWM Motor Kanan)*

### 3. Jalur Keluaran Motor DC Belakang (L298N ➔ Motor)
* **Motor DC Belakang Kiri:** Kabel Merah ➔ **`OUT3`**, Kabel Hitam ➔ **`OUT4`**
* **Motor DC Belakang Kanan:** Kabel Hitam ➔ **`OUT1`**, Kabel Merah ➔ **`OUT2`**

### 4. Jalur Sensor Inframerah (Sensor IR ➔ Arduino Uno)
* **Sensor IR Kanan:** `VCC` ➔ **`5V`**, `GND` ➔ **`GND`**, `OUT` ➔ Pin Digital **`3`**
* **Sensor IR Kiri:** `VCC` ➔ **`5V`**, `GND` ➔ **`GND`**, `OUT` ➔ Pin Digital **`2`**

