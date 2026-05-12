#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Metni resmin icine gizleme fonksiyonu
bool mesajGizle(const string& girdiResmi, const string& ciktiResmi, string gizliMesaj) {
    // Orijinal resmi okumak icin, yeni resmi yazmak icin ac (Binary formatinda)
    ifstream girisDosyasi(girdiResmi.c_str(), ios::binary);
ofstream cikisDosyasi(ciktiResmi.c_str(), ios::binary);

    if (!girisDosyasi || !cikisDosyasi) {
        cout << "[!] Hata: Orijinal resmin programla ayni dizinde oldugundan emin olun." << endl;
        return false;
    }

    // BMP dosyasinin basligini (her zaman 54 bayt) oku ve yeni resme oldugu gibi kopyala
    char baslik[54];
    girisDosyasi.read(baslik, 54);
    cikisDosyasi.write(baslik, 54);

    // Sifre cozuldugunde nerede bittigini bilmek icin mesajin sonuna 'Null' karakteri ekle
    gizliMesaj += '\0'; 

    int bitIndeksi = 0;
    int karakterIndeksi = 0;
    char bayt;

    // Resim verilerini bayt bayt oku
    while (girisDosyasi.get(bayt)) {
        // Mesajin harfleri bitmedigi surece
        if (karakterIndeksi < gizliMesaj.length()) {
            // Harften mevcut biti cikar
            int bit = (gizliMesaj[karakterIndeksi] >> bitIndeksi) & 1;

            // Resim baytindaki en onemsiz biti (LSB) degistir
            if (bit == 1) 
                bayt |= 1;      // Biti 1 yap
            else 
                bayt &= ~1;     // Biti 0 yap

            bitIndeksi++;
            // 8 biti (yani tam bir harfi) tamamlarsak bir sonraki harfe gec
            if (bitIndeksi == 8) {
                bitIndeksi = 0;
                karakterIndeksi++;
            }
        }
        // Bayti (degistirilmis veya ayni birakilmis) yeni resme yaz
        cikisDosyasi.put(bayt);
    }

    girisDosyasi.close();
    cikisDosyasi.close();
    cout << "[+] Mesaj basariyla sifrelendi ve yeni resmin icine gizlendi!" << endl;
    return true;
}

// Sifreli resimden gizli metni cikarma fonksiyonu
void mesajiCikar(const string& sifreliResim) {
ifstream girisDosyasi(sifreliResim.c_str(), ios::binary);    if (!girisDosyasi) {
        cout << "[!] Hata: Sifreli resim acilamadi." << endl;
        return;
    }

    // Sifrelenmis verileri dogrudan okumaya baslamak icin basligi (54 bayt) atla
    girisDosyasi.seekg(54, ios::beg); 

    char bayt;
    int bitIndeksi = 0;
    char mevcutKarakter = 0;
    string gizliMesaj = "";

    // Metni cikarmak icin baytlari oku
    while (girisDosyasi.get(bayt)) {
        // Resim baytindan en onemsiz biti (LSB) cikar
        int bit = bayt & 1; 
        
        // Harfi olusturmak icin bitleri topla
        mevcutKarakter |= (bit << bitIndeksi);

        bitIndeksi++;
        // 8 bit (tam bir harf) toplarsak
        if (bitIndeksi == 8) {
            // Null karakterine ulasirsak, mesaj bitti demektir
            if (mevcutKarakter == '\0') break; 
            
            gizliMesaj += mevcutKarakter;
            bitIndeksi = 0;
            mevcutKarakter = 0; // Sonraki harf icin degiskeni sifirla
        }
    }

    cout << "\n[+] Cikarilan gizli mesaj: \n" << gizliMesaj << endl;
    girisDosyasi.close();
}

int main() {
    int secim;
    string girdiResmi, ciktiResmi, gizliMesaj;

    cout << "=== Steganografi (Veri Gizleme) Sistemi ===" << endl;
    cout << "1. Resmin icine mesaj gizle" << endl;
    cout << "2. Sifreli resimden mesaji cikar" << endl;
    cout << "Seciminiz (1 veya 2): ";
    cin >> secim;
    cin.ignore(); // Arabellegi (Buffer) temizlemek icin

    if (secim == 1) {
        cout << "Orijinal resmin adini girin (ornek: resim.bmp): ";
        getline(cin, girdiResmi);
        cout << "Sifreli yeni resmin adini girin (ornek: gizli.bmp): ";
        getline(cin, ciktiResmi);
        cout << "Gizli mesaji girin: ";
        getline(cin, gizliMesaj);

        mesajGizle(girdiResmi, ciktiResmi, gizliMesaj);
    } 
    else if (secim == 2) {
        cout << "Sifreli resmin adini girin (ornek: gizli.bmp): ";
        getline(cin, girdiResmi);
        
        mesajiCikar(girdiResmi);
    } 
    else {
        cout << "Gecersiz secim!" << endl;
    }

    return 0;
}

