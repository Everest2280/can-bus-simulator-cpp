#include <iostream>      // Giriş-çıkış işlemleri için
#include <iomanip> // Sayıları hexadecimal (16'lık sistemde) yazdırmak için
#include <string>        // Metin işlemleri için
#include <vector>        // Dinamik Dizi(liste) kullanmak için 
#include <sstream>       // String parçalama (ID ve data ayırmak için)
#include <cstdint>  // uint8_t, uint16_t gibi sabit veri tiplerini tanımak

using namespace std; //std::cout, std::string gibi ifadelerdeki std:: kısmını her seferinde yazmamak için.

// CAN mesajını temsil eden basit bir yapı (struct)
// Her mesajın bir kimliği (ID) ve veri alanı olur.
// CAN verileri genellikle 8 byte’tan oluşur.

struct CANFrame {
    uint16_t id;               // 11-bit CAN ID (0x000 - 0x7FF)
    vector<uint8_t> data;  // 8 byte'a kadar veri tutacak liste (0x00-0xFF)
};

// Örnek olarak alınan CAN mesajını parse eden fonksiyon
// Bu fonksiyon, kullanıcının yazdığı satırı (string) alır ve CANFrame yapısına dönüştürür.
CANFrame parseCANMessage(const string& input) {
    CANFrame frame;
    stringstream ss(input);
    string token;
// stringstream, gelen stringi kelime kelime ayırmak için kullanılır.
// token, bu kelimelerin her birini geçici olarak tutar.


    
    ss >> token;
    frame.id = static_cast<uint16_t>(stoi(token, nullptr, 16));  
    //İlk kelime CAN ID’sidir (örnek: 0x100).
//  stoi fonksiyonu bu hex stringi sayıya çevirir.
//  uint16_t olarak çevirip frame.id içine kaydederiz.
    
    
    // Geri kalan: veri byte'ları
    while (ss >> token) {
        frame.data.push_back(static_cast<uint8_t>(stoi(token, nullptr, 16)));  // Her byte hex olarak alınır
    }
    return frame;
    //Artık elimizde CAN ID ve veri içeren CANFrame var, onu döndürür.
    }

// ID'ye göre gelen mesajı yorumlayan fonksiyon
void interpretCANFrame(const CANFrame& frame) {
    cout << ">> ID: 0x" << hex << uppercase << setw(3) << setfill('0') << frame.id << " | Data: ";

    // Tüm verileri hex olarak yazdır
    for (auto byte : frame.data) {
        cout << "0x" << hex << setw(2) << setfill('0') << (int)byte << " ";
    }

    cout << dec << endl;  // Formatı tekrar ondalığa döndür

    // Mesaj ID'sine göre veriyi yorumla
    switch (frame.id) {
        case 0x100: {  // Örneğin: Hız mesajı
            if (frame.data.size() >= 2) {
                // İlk 2 byte birleştirilerek hız hesaplanır.
                uint16_t speed = (frame.data[0] << 8) | frame.data[1];
                cout << "Vehicle Speed: " << speed << " km/h" << endl;
            }
            break;
        }

        case 0x200: {  // İlk byte, motor sıcaklığı olarak yorumlanır.
            if (!frame.data.empty()) {
                uint8_t temp = frame.data[0];  // İlk byte sıcaklık
                cout << "Engine Temp: " << (int)temp << " °C" << endl;
            }
            break;
        }

        case 0x300: { //İlk byte’ın 1. biti kontrol edilir.1 ise fren                  basılı, 0 ise basılmamış.
            if (!frame.data.empty()) {
                bool brakePressed = (frame.data[0] & 0x01);  // 1. bit fren mi?
                cout << "Brake Status: " << (brakePressed ? "ON" : "OFF") << endl;
            }
            break;
        }

        default:
            cout << "Unknown CAN ID – no parser available." << endl;
    }
}

int main() {
    cout << "=== Terminal CAN Bus Simülatörü ===" << endl;
    cout << "Format: [ID] [DATA BYTE 1] [DATA BYTE 2] ... [DATA BYTE 8]" << endl;
    cout << "Örnek: 0x100 0x00 0x64 (hız = 100 km/h)" << endl;

    string inputLine;

    // Kullanıcıdan veri al ve işleyene kadar döngüde kal
    while (true) {
        cout << "\nCAN Frame Girin ('q' ile çık): ";
        getline(cin, inputLine);

        if (inputLine == "q" || inputLine == "Q") {
            break;  // Çıkış
        }

        try {
            CANFrame frame = parseCANMessage(inputLine);  // Satırı parse et
            interpretCANFrame(frame);                     // Veriyi yorumla
        } catch (...) { //catch (...):Ne tür bir hata olursa olsun yakalamak anlamına gelir.
            cerr << "!! Hatalı giriş formatı. Tekrar deneyin." << endl;
        }
    }

    cout << "\nProgram sonlandırıldı." << endl;
    return 0;
}
