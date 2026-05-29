#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const string USER_SAYA = "MUMTAZUDIN AINUL FALAH"; 
const string NIM_SAYA  = "2500018101";   

string kode_buku[100];
string judul_buku[100];
string penulis_buku[100];
int stok_buku[100];
int jumlah_buku = 0; 

int hitungTotalStokRekursif(int n) {
    if (n <= 0) {
        return 0; 
    }
    return stok_buku[n - 1] + hitungTotalStokRekursif(n - 1); 
}

void simpanKeFile() {
    ofstream file("buku.txt");
    if (file.is_open()) {
        for (int i = 0; i < jumlah_buku; i++) {
            file << kode_buku[i] << "\n";
            file << judul_buku[i] << "\n";
            file << penulis_buku[i] << "\n";
            file << stok_buku[i] << "\n";
        }
        file.close();
    }
}

void bacaDariFile() {
    ifstream file("buku.txt");
    jumlah_buku = 0;
    if (file.is_open()) {
        while (file >> kode_buku[jumlah_buku]) {
            file.ignore(); 
            getline(file, judul_buku[jumlah_buku]);
            getline(file, penulis_buku[jumlah_buku]);
            file >> stok_buku[jumlah_buku];
            
            jumlah_buku++;
        }
        file.close();
    }
}

int main() {
    bacaDariFile(); 

    string input_user, input_pass;
    bool login_sukses = false;

    cout << "===========================================\n";
    cout << "      SISTEM PERPUSTAKAAN DIGILIB          \n"; 
    cout << "===========================================\n";
    
    while (!login_sukses) {
        cout << "Silakan Login Terlebih Dahulu\n"; 
        cout << "Username (Nama Pembuat): ";
        getline(cin, input_user);
        cout << "Password (NIM Pembuat) : ";
        getline(cin, input_pass);

        if (input_user == USER_SAYA && input_pass == NIM_SAYA) {
            cout << "\n>>> Login Berhasil! Selamat Datang <<<\n\n";
            login_sukses = true;
        } else {
            cout << "\n[!] Username atau Password SALAH. Coba lagi.\n\n";
        }
    }

    int pilihan;
    do {
        cout << "=== MENU UTAMA DIGILIB ===\n"; 
        cout << "1. Tambah Buku\n"; 
        cout << "2. Hapus Buku\n";  
        cout << "3. Lihat Buku\n";  
        cout << "4. Keluar\n";      
        cout << "Pilih Menu (1-4): ";
        cin >> pilihan;
        cin.ignore(); 

        cout << "-------------------------------------------\n";

        if (pilihan == 1) {
            if (jumlah_buku >= 100) {
                cout << "[!] Memori penuh!\n";
            } else {
                cout << "--- TAMBAH DATA BUKU ---\n";
                cout << "Masukkan Kode Buku   : "; getline(cin, kode_buku[jumlah_buku]);
                cout << "Masukkan Judul Buku  : "; getline(cin, judul_buku[jumlah_buku]);
                cout << "Masukkan Penulis Buku: "; getline(cin, penulis_buku[jumlah_buku]);
                cout << "Masukkan Stok Buku   : "; cin >> stok_buku[jumlah_buku];
                cin.ignore();
                
                jumlah_buku++;
                simpanKeFile(); 
                cout << "\n[v] Data buku berhasil ditambahkan!\n";
            }
        } 
        else if (pilihan == 2) {
            cout << "--- HAPUS DATA BUKU ---\n";
            cout << "Masukkan Kode Buku yang akan dihapus: ";
            string cari_kode;
            getline(cin, cari_kode);

            bool ditemukan = false;
            for (int i = 0; i < jumlah_buku; i++) {
                if (kode_buku[i] == cari_kode) { 
                    ditemukan = true;
                    for (int j = i; j < jumlah_buku - 1; j++) {
                        kode_buku[j] = kode_buku[j + 1];
                        judul_buku[j] = judul_buku[j + 1];
                        penulis_buku[j] = penulis_buku[j + 1];
                        stok_buku[j] = stok_buku[j + 1];
                    }
                    jumlah_buku--;
                    simpanKeFile(); 
                    cout << "\n[v] Buku dengan kode " << cari_kode << " berhasil dihapus.\n";
                    break;
                }
            }
            if (!ditemukan) {
                cout << "\n[!] Buku tidak ditemukan.\n";
            }
        } 
        else if (pilihan == 3) {
            cout << "--- DAFTAR BUKU DI PERPUSTAKAAN ---\n";
            if (jumlah_buku == 0) {
                cout << "[ Data masih kosong ]\n";
            } else {
                for (int i = 0; i < jumlah_buku; i++) {
                    cout << i + 1 << ". Kode: " << kode_buku[i] 
                         << " | Judul: " << judul_buku[i] 
                         << " | Penulis: " << penulis_buku[i] 
                         << " | Stok: " << stok_buku[i] << "\n";
                }
                cout << "-------------------------------------------\n";
                int total_stok = hitungTotalStokRekursif(jumlah_buku);
                cout << "TOTAL SELURUH STOK BUKU: " << total_stok << " eksemplar.\n";
            }
        } 
        else if (pilihan == 4) {
            cout << "[!] Keluar dari program.\n";
        } 
        else {
            cout << "[!] Pilihan tidak valid!\n";
        }
        cout << "===========================================\n\n";

    } while (pilihan != 4); 

    return 0;
}
