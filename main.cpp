#include <iostream>
#include <string>
#include <fstream> // Dosya okuma/yazma işlemleri için YENİ eklendi

using namespace std;

// --- Aşama 1: Film Sınıfı ---
class Movie {
private:
    string name;
    string genre;
    int duration;

public:
    Movie(string movieName, string movieGenre, int movieDuration) : name(movieName), genre(movieGenre), duration(movieDuration) {}
    Movie() : name(""), genre(""), duration(0) {}
    string getName() { return name; }
};

// --- Aşama 3: Bilet Sınıfları ---
class Ticket {
protected:
    int row;
    int col;
    double basePrice;

public:
    Ticket(int r, int c, double price) : row(r), col(c), basePrice(price) {}
    virtual ~Ticket() {}
    virtual double calculatePrice() = 0; 

    virtual void printInfo() {
        cout << "Koltuk: " << row << "-" << col << " | Odenecek Tutar: " << calculatePrice() << " TL\n" << endl;
    }
};

class StandardTicket : public Ticket {
public:
    StandardTicket(int r, int c, double price) : Ticket(r, c, price) {}
    double calculatePrice() override { return basePrice; }
    void printInfo() override {
        cout << "\n[TAM BILET KESILDI] ";
        Ticket::printInfo();
    }
};

class StudentTicket : public Ticket {
public:
    StudentTicket(int r, int c, double price) : Ticket(r, c, price) {}
    double calculatePrice() override { return basePrice * 0.8; }
    void printInfo() override {
        cout << "\n[OGRENCI BILETI KESILDI] ";
        Ticket::printInfo();
    }
};

// --- Aşama 2, 4 ve 5: Salon Sınıfı ve Dosya İşlemleri ---
class Hall {
private:
    int hallNumber;
    Movie playingMovie;
    int rows;
    int cols;
    int** seats;

    // YENİ: Dosya adını otomatik oluşturan yardımcı fonksiyon
    string getFileName() {
        return "salon_" + to_string(hallNumber) + "_veri.txt";
    }

    // YENİ: Verileri harddiske kaydeden fonksiyon (Encapsulation gereği private)
    void saveToFile() {
        ofstream outFile(getFileName()); // Dosyayı yazma modunda aç
        if (outFile.is_open()) {
            for(int i = 0; i < rows; i++) {
                for(int j = 0; j < cols; j++) {
                    outFile << seats[i][j] << " "; // Matrisi boşluklarla txt'ye yaz
                }
                outFile << "\n";
            }
            outFile.close();
        }
    }

public:
    Hall(int hNumber, Movie movie, int r, int c) : hallNumber(hNumber), playingMovie(movie), rows(r), cols(c) {
        // Bellek tahsisi
        seats = new int*[rows];
        for(int i = 0; i < rows; i++) {
            seats[i] = new int[cols];
        }

        // YENİ: Program açıldığında dosyadan eski verileri oku
        ifstream inFile(getFileName());
        if (inFile.is_open()) {
            // Eğer daha önceden kaydedilmiş bir dosya varsa, koltuk durumlarını oradan çek
            for(int i = 0; i < rows; i++) {
                for(int j = 0; j < cols; j++) {
                    inFile >> seats[i][j];
                }
            }
            inFile.close();
        } else {
            // Dosya yoksa (program ilk kez çalışıyorsa) her yeri 0 yap
            for(int i = 0; i < rows; i++) {
                for(int j = 0; j < cols; j++) {
                    seats[i][j] = 0; 
                }
            }
        }
    }

    ~Hall() {
        for(int i = 0; i < rows; i++) delete[] seats[i];
        delete[] seats;
    }

    void displaySeats() {
        cout << "\n--- SALON " << hallNumber << " (" << playingMovie.getName() << ") ---" << endl;
        cout << "  ";
        for(int j = 0; j < cols; j++) cout << j+1 << " ";
        cout << endl;

        for(int i = 0; i < rows; i++) {
            cout << i+1 << " ";
            for(int j = 0; j < cols; j++) {
                if(seats[i][j] == 0) cout << "O ";
                else cout << "X ";
            }
            cout << endl;
        }
    }

    bool reserveSeat(int r, int c) {
        if (r < 1 || r > rows || c < 1 || c > cols) {
            cout << "-> HATA: Gecersiz koltuk numarasi girdiniz!\n" << endl;
            return false;
        }
        if (seats[r-1][c-1] == 1) {
            cout << "-> HATA: " << r << "-" << c << " numarali koltuk zaten dolu!\n" << endl;
            return false;
        }
        
        seats[r-1][c-1] = 1; // Koltuğu rezerve et
        saveToFile(); // YENİ: Rezervasyon başarılı olduğu an dosyaya kaydet!
        return true;
    }
};

// --- Aşama 6: Ana Menü ---
int main() {
    Movie movie1("Dune: Col Gezegeni", "Bilim Kurgu", 155);
    Hall hall1(1, movie1, 5, 5); // Tek bir salon üzerinden gidiyoruz
    
    int choice;
    double baseTicketPrice = 120.0; // Bilet taban fiyatı 120 TL olsun

    while (true) {
        cout << "===================================" << endl;
        cout << "    SINEMA REZERVASYON SISTEMI" << endl;
        cout << "===================================" << endl;
        cout << "1. Koltuk Durumunu Goster" << endl;
        cout << "2. Bilet Satin Al" << endl;
        cout << "3. Cikis Yap" << endl;
        cout << "Seciminiz: ";
        cin >> choice;

        if (choice == 1) {
            hall1.displaySeats();
        } 
        else if (choice == 2) {
            int r, c, type;
            hall1.displaySeats(); // Seçim yapmadan önce salonu görsün
            
            cout << "\nSatin almak istediginiz SATIR numarasi: ";
            cin >> r;
            cout << "Satin almak istediginiz SUTUN numarasi: ";
            cin >> c;

            // Önce rezervasyon yapılabilir mi kontrol et
            if (hall1.reserveSeat(r, c)) {
                cout << "Bilet Turunu Seciniz (1: Tam Bilet, 2: Ogrenci Bileti): ";
                cin >> type;

                Ticket* myTicket = nullptr; // Pointer başlat

                if (type == 1) {
                    myTicket = new StandardTicket(r, c, baseTicketPrice);
                } else if (type == 2) {
                    myTicket = new StudentTicket(r, c, baseTicketPrice);
                } else {
                    cout << "Hatalı bilet turu secimi, standart bilet kesiliyor..." << endl;
                    myTicket = new StandardTicket(r, c, baseTicketPrice);
                }

                myTicket->printInfo(); // Bileti yazdır
                delete myTicket; // Belleği temizle
            }
        } 
        else if (choice == 3) {
            cout << "Sistemden cikiliyor. Iyi gunler dileriz!" << endl;
            break; // Döngüyü kır ve programı bitir
        } 
        else {
            cout << "Gecersiz secim! Lutfen tekrar deneyin.\n" << endl;
        }
    }

    return 0; 
}