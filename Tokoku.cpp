#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <iomanip>

using namespace std;

struct Item {
    string id;
    string nama;
    double harga;
    int stok;
};

const int MAX_ITEMS = 100; 
Item gudang[MAX_ITEMS];    
int jumlahBarang = 0;     

stack<string> riwayatTransaksi; 
queue<string> antrianPelanggan; 

// --- FUNGSI-FUNGSI ---


void tambahBarang() {
    if (jumlahBarang >= MAX_ITEMS) {
        cout << "[!] Gudang penuh!\n";
        return;
    }

    Item barangBaru;
    cout << "\n--- Tambah Barang Baru ---\n";
    cout << "ID Barang   : "; cin >> barangBaru.id;
    cin.ignore(); 
    cout << "Nama Barang : "; getline(cin, barangBaru.nama);
    cout << "Harga       : Rp "; cin >> barangBaru.harga;
    cout << "Stok Awal   : "; cin >> barangBaru.stok;

    gudang[jumlahBarang] = barangBaru;
    jumlahBarang++;
    cout << "[✓] Barang berhasil ditambahkan!\n";
}


void lihatBarang() {
    cout << "\n--- Daftar Barang TokoKu ---\n";
    cout << left << setw(10) << "ID" 
         << left << setw(20) << "Nama" 
         << left << setw(15) << "Harga" 
         << left << setw(10) << "Stok" << endl;
    cout << "------------------------------------------------------\n";

    if (jumlahBarang == 0) {
        cout << " (Gudang Kosong) \n";
    } else {
        for (int i = 0; i < jumlahBarang; i++) {
            cout << left << setw(10) << gudang[i].id 
                 << left << setw(20) << gudang[i].nama 
                 << left << setw(15) << gudang[i].harga 
                 << left << setw(10) << gudang[i].stok << endl;
        }
    }
}


int cariIndexBarang(string idCari) {
    for (int i = 0; i < jumlahBarang; i++) {
        if (gudang[i].id == idCari) {
            return i;
        }
    }
    return -1;
}

void cariBarangUI() {
    string id;
    cout << "\nMasukkan ID Barang yang dicari: "; cin >> id;
    int idx = cariIndexBarang(id);
    
    if (idx != -1) {
        cout << "[✓] Ditemukan: " << gudang[idx].nama 
             << " | Stok: " << gudang[idx].stok 
             << " | Harga: " << gudang[idx].harga << endl;
    } else {
        cout << "[!] Barang tidak ditemukan.\n";
    }
}


void ambilAntrian() {
    string namaPelanggan;
    cout << "\nMasukkan Nama Pelanggan: ";
    
    getline(cin, namaPelanggan);
    antrianPelanggan.push(namaPelanggan);
    cout << "[v] Pelanggan " << namaPelanggan << " masuk antrian.\n";
}


void prosesAntrian() {
    if (antrianPelanggan.empty()) {
        cout << "[!] Tidak ada antrian pelanggan.\n";
        return;
    }

    string pelanggan = antrianPelanggan.front(); 
    cout << "\n--- Melayani Pelanggan: " << pelanggan << " ---\n";
    
    lihatBarang(); 

    string idBarang;
    int qty;
    cout << "Masukkan ID Barang yang dibeli: "; cin >> idBarang;
    
    int idx = cariIndexBarang(idBarang);

    if (idx != -1) {
        cout << "Masukkan Jumlah Beli: "; cin >> qty;
        
        if (gudang[idx].stok >= qty) {
           
            gudang[idx].stok -= qty;
            
            
            double total = gudang[idx].harga * qty;
            cout << "[✓] Transaksi Berhasil! Total: Rp " << total << endl;

            string log = "Pelanggan: " + pelanggan + " | Beli: " + gudang[idx].nama + " (" + to_string(qty) + " pcs)";
            riwayatTransaksi.push(log);

            antrianPelanggan.pop(); 

        } else {
            cout << "[!] Stok tidak mencukupi!\n";
        }
    } else {
        cout << "[!] Barang tidak valid. Pelanggan masih dalam antrian.\n";
    }
}

void lihatRiwayat() {
    cout << "\n--- Riwayat Transaksi Terbaru (LIFO) ---\n";
    if (riwayatTransaksi.empty()) {
        cout << "(Belum ada transaksi)\n";
        return;
    }

    stack<string> tempStack = riwayatTransaksi;
    
    while (!tempStack.empty()) {
        cout << ">> " << tempStack.top() << endl;
        tempStack.pop(); 
    }
}

void cekStokMenipis() {
    cout << "\n--- Peringatan Stok Menipis (< 5) ---\n";
    bool ada = false;
    for (int i = 0; i < jumlahBarang; i++) {
        if (gudang[i].stok < 5) {
            cout << "[!] WARN: " << gudang[i].nama << " (Sisa: " << gudang[i].stok << ")\n";
            ada = true;
        }
    }
    if (!ada) cout << "[✓] Semua stok aman.\n";
}

int main() {
    int pilihan;
    
    gudang[jumlahBarang++] = {"B01", "Kemeja Pria", 155000, 15};
    gudang[jumlahBarang++] = {"G01", "Kaos Kaki Skena", 12500, 3}; // Stok tipis
    gudang[jumlahBarang++] = {"M01", "Hoodie", 350000, 12};

    do {
        cout << "\n------------------------------------";
        cout << "\n   TOKOKU INVENTORY MANAGER";
        cout << "\n------------------------------------";
        cout << "\n1. Lihat Semua Stok";
        cout << "\n2. Tambahkan Barang";
        cout << "\n3. Cari Barang";
        cout << "\n4. Ambil Antrian";
        cout << "\n5. Proses Antrian";
        cout << "\n6. History Transaksi";
        cout << "\n7. Stok Menipis";
        cout << "\n0. Keluar";
        cout << "\n------------------------------------";
        cout << "\nPilihan Anda: "; 
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: lihatBarang(); break;
            case 2: tambahBarang(); break;
            case 3: cariBarangUI(); break;
            case 4: ambilAntrian(); break;
            case 5: prosesAntrian(); break;
            case 6: lihatRiwayat(); break;
            case 7: cekStokMenipis(); break;
            case 0: cout << "Terima kasih telah menggunakan TokoKu!\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}