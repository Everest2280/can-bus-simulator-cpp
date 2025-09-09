# CAN Bus Terminal Simulator

Bu proje, C++ ile geliştirilmiş terminal tabanlı basit bir **CAN Bus mesaj simülatörü** ve yorumlayıcısıdır.  
CAN protokolü üzerinden gelen mesajları alır, ayrıştırır ve anlamlı şekilde ekranda gösterir.

---

## Özellikler

- CAN mesajlarını 11-bit ID ve 8 byte’a kadar veri olarak işler.
- Terminal üzerinden kullanıcıdan gelen CAN mesajlarını (örnek: `"123 11 22 33 44"`) ayrıştırır.
- Gelen mesajları anlamlı şekilde yorumlayıp, araç hız sensörü, motor sıcaklığı ve fren durumu gibi bilgileri ekranda gösterir.
- Kullanımı kolay, anlaşılır ve açık kaynaklıdır.

---

## Dosyalar

- `can_bus_simulator.cpp` : Projenin C++ kaynak kodu.

---

## Gereksinimler

- C++11 veya daha üstü destekleyen derleyici (`g++`, `clang++`, `MSVC` vb.)
- Terminal/komut satırı ortamı

---

## Derleme ve Çalıştırma
```bash
g++ -std=c++11 -o can_sim can_bus_simulator.cpp
./can_sim


##Terminale CAN mesajları girişi:
<ID_hex> <byte1_hex> <byte2_hex> ... <byteN_hex>

Lisans:
MIT License © 2025