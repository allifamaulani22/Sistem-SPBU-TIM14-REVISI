//Tugas PROJEK MATA KULIAH ALGORITMA PEMROGRAMAN

// TIM 14
// NAMA ANGGOTA:
// APRILLIA RAHMASARI DISTIAH (2500018112)
// AISYAH DWI WINDARTI        (2500018115)
// ALLIFA MAULANI              (2500018129)

// PROGRAM STUDI INFORMATIKA
// FAKULTAS TEKNOLOGI INDUSTRI
// UNIVERSITAS AHMAD DAHLAN

// TAHUN 2025/2026

// Aprillia Rahmasari Distiah (awal)
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Batas Maksimum Array Statis (Simulasi Database Terbatas)
const int MAX_BBM = 10;
const int MAX_PEGAWAI = 10;
const int MAX_TRANSAKSI = 50;

// ==================== STRUKTUR DATA ====================
struct BBM {
    string nama;
    double harga;
    double stok; // dalam Liter
};

struct Transaksi {
    string tanggal;
    string namaPetugas;
    string namaBBM;
    double liter;
    double totalBayar;
};

struct Pegawai {
    string username;
    string password;
    string nama;
};

// ==================== DATA GLOBAL (DATABASE AWAL) ====================
BBM daftarBBM[MAX_BBM] = {
    {"Pertalite", 10000, 1500.0},
    {"Pertamax", 12500, 1000.0},
    {"Pertamax Turbo", 14500, 500.0},
    {"Dexlite", 13000, 800.0}
};
int jumlahBBM = 4; // Menghitung total jenis BBM aktif

Pegawai daftarPegawai[MAX_PEGAWAI] = {
    {"petugas1", "123", "Aisyah"},
    {"petugas2", "123", "Aprillia"}
};
int jumlahPegawai = 2; // Menghitung total data pegawai aktif

// Budi Santoso
// Siti Aminah
Transaksi riwayatTransaksi[MAX_TRANSAKSI] = {
    {"18-06-2026", "Aisyah", "Pertalite", 5.0, 50000},
    {"18-06-2026", "Aprillia", "Pertamax", 10.0, 125000}
};
int jumlahTransaksi = 2; // Menghitung total data transaksi aktif

// Tanggal transaksi sistem saat ini (bisa diubah admin melalui menu pengaturan)
string tanggalSistem = "18-06-2026";

// ==================== DEKLARASI FUNGSI PROTOTYPE ====================
void menuUtama();
void loginAdmin();
void loginPetugas();
void menuPelanggan();

void dashboardAdmin();
void kelolaDataBBM();
void hapusDataBBM();
void kelolaStokBBM();
void kelolaHargaBBM();
void lihatLaporanPenjualan();
void lihatLaporanStok();
void lihatLaporanKeuangan();
void kelolaDataPegawai();
void hapusDataPegawai();
void editDataPegawai();
void ubahPasswordPegawai();
void pengaturanSistem();
void laporanBBMTerlaris();

void dashboardPetugas(Pegawai p);
void transaksiPengisianBBM(Pegawai p);
void cekTransaksiHarianPetugas(Pegawai p);
void gantiPasswordSendiri(Pegawai &p);

void lihatInformasiBBM();
void menuBantuan();

// ==================== FUNGSI UTILITAS ====================
bool konfirmasi(string pesan);
int bacaAngkaValid(string label);
double bacaAngkaDesimalValid(string label);
void jedaLayar();

// ==================== FUNGSI UTAMA (MAIN) ====================
int main() {
    cout << "Selamat datang di Sistem Manajemen SPBU Digital\n";
    cout << "Memuat data awal...\n";
    menuUtama();
    cout << "\nProgram selesai dijalankan. Sampai jumpa!\n";
    return 0;
}

// ==================== IMPLEMENTASI FUNGSI UTILITAS ====================

// Menampilkan pesan konfirmasi ya/tidak sebelum aksi penting (hapus, ubah, dsb)
bool konfirmasi(string pesan) {
    char jawab;
    cout << pesan << " (y/n): ";
    cin >> jawab;
    return (jawab == 'y' || jawab == 'Y');
}

// Membaca input angka bulat dengan validasi agar tidak menerima input non-angka
int bacaAngkaValid(string label) {
    int nilai;
    while(true) {
        cout << label;
        cin >> nilai;
        if(cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input tidak valid! Harap masukkan angka.\n";
            continue;
        }
        break;
    }
    return nilai;
}

// Membaca input angka desimal dengan validasi, memastikan nilai tidak negatif
double bacaAngkaDesimalValid(string label) {
    double nilai;
    while(true) {
        cout << label;
        cin >> nilai;
        if(cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input tidak valid! Harap masukkan angka.\n";
            continue;
        }
        if(nilai < 0) {
            cout << "Nilai tidak boleh negatif! Coba lagi.\n";
            continue;
        }
        break;
    }
    return nilai;
}

// Memberi jeda tampilan agar pengguna dapat membaca hasil sebelum kembali ke menu
void jedaLayar() {
    cout << "\nTekan ENTER untuk melanjutkan...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ==================== IMPLEMENTASI FUNGSI MODUL ====================

void menuUtama() {
    int pilihan;
    do {
        cout << "\n=========================================\n";
        cout << "      SISTEM MANAJEMEN SPBU DIGITAL      \n";
        cout << "=========================================\n";
        cout << "Pilih Role Pengguna:\n";
        cout << "1. Admin\n";
        cout << "2. Petugas\n";
        cout << "3. Pelanggan\n";
        cout << "4. Bantuan / Panduan Penggunaan\n";
        cout << "5. Keluar Aplikasi\n";
        cout << "-----------------------------------------\n";
        cout << "Masukkan pilihan (1-5): ";
        cin >> pilihan;

        switch(pilihan) {
            case 1: loginAdmin(); break;
            case 2: loginPetugas(); break;
            case 3: menuPelanggan(); break;
            case 4: menuBantuan(); break;
            case 5: cout << "\nTerima kasih telah menggunakan sistem SPBU.\n"; break;
            default: cout << "\nPilihan tidak valid. Silakan coba lagi.\n";
        }
    } while(pilihan != 5);
}

// Menampilkan panduan singkat penggunaan aplikasi bagi pengguna baru
void menuBantuan() {
    cout << "\n=========================================\n";
    cout << "          PANDUAN PENGGUNAAN APLIKASI    \n";
    cout << "=========================================\n";
    cout << "1. Pilih role Anda pada menu utama (Admin/Petugas/Pelanggan).\n";
    cout << "2. Admin dapat mengelola data BBM, stok, harga, pegawai,\n";
    cout << "   serta melihat laporan penjualan, stok, dan keuangan.\n";
    cout << "3. Petugas dapat melayani transaksi pengisian BBM pelanggan\n";
    cout << "   dan melihat rekap transaksi harian miliknya.\n";
    cout << "4. Pelanggan dapat melihat info harga BBM dan melakukan\n";
    cout << "   pengisian secara mandiri atau dilayani petugas.\n";
    cout << "5. Login default Admin -> username: admin, password: admin123\n";
    cout << "=========================================\n";
    cout << "Versi Aplikasi : 2.0\n";
    cout << "Dikembangkan oleh Tim 14 - Universitas Ahmad Dahlan\n";
    cout << "Tahun Ajaran   : 2025/2026\n";
    cout << "=========================================\n";
    jedaLayar();
}

//-------------------------------------------------------------------
//-------------------------------------------------------------------
//-------------------------------------------------------------------
//-------------------------------------------------------------------
// username: admin
// password: admin123
//-------------------------------------------------------------------
//-------------------------------------------------------------------
//-------------------------------------------------------------------
//-------------------------------------------------------------------
// -------------------- MODUL ADMIN --------------------
void loginAdmin() {
    string username, password;
    int percobaan = 0;
    const int MAKS_PERCOBAAN = 3;

    cout << "\n--- LOGIN ADMIN ---\n";
    while(percobaan < MAKS_PERCOBAAN) {
        cout << "Username: "; cin >> username;
        cout << "Password: "; cin >> password;

        if(username == "admin" && password == "admin123") {
            cout << "\nLogin Berhasil! Selamat datang di Dashboard Admin.\n";
            dashboardAdmin();
            return;
        } else {
            percobaan++;
            cout << "\nUsername atau Password salah! (Percobaan " << percobaan << "/" << MAKS_PERCOBAAN << ")\n";
        }
    }
    cout << "\nGagal login sebanyak " << MAKS_PERCOBAAN << " kali. Kembali ke menu utama.\n";
}

void dashboardAdmin() {
    int pilihan;
    do {
        cout << "\n=========================================\n";
        cout << "             DASHBOARD ADMIN             \n";
        cout << "=========================================\n";
        cout << "1. Kelola Data BBM (Lihat/Tambah/Hapus)\n";
        cout << "2. Kelola Stok Bahan Bakar (Restock)\n";
        cout << "3. Kelola Harga BBM\n";
        cout << "4. Lihat Riwayat Transaksi Penjualan\n";
        cout << "5. Lihat Laporan Stok LOGISTIK\n";
        cout << "6. Lihat Laporan KEUANGAN\n";
        cout << "7. Kelola Data Pegawai\n";
        cout << "8. Laporan BBM Terlaris\n";
        cout << "9. Pengaturan Sistem (Tanggal)\n";
        cout << "10. Logout\n";
        cout << "-----------------------------------------\n";
        cout << "Pilihan: "; cin >> pilihan;

        switch(pilihan) {
            case 1: kelolaDataBBM(); break;
            case 2: kelolaStokBBM(); break;
            case 3: kelolaHargaBBM(); break;
            case 4: lihatLaporanPenjualan(); break;
            case 5: lihatLaporanStok(); break;
            case 6: lihatLaporanKeuangan(); break;
            case 7: kelolaDataPegawai(); break;
            case 8: laporanBBMTerlaris(); break;
            case 9: pengaturanSistem(); break;
            case 10: cout << "\nKeluar dari Dashboard Admin.\n"; break;
            default: cout << "\nPilihan tidak valid!\n";
        }
    } while(pilihan != 10);
}

void kelolaDataBBM() {
    cout << "\n--- FORM TAMBAH / LIHAT DATA BBM ---\n";
    cout << "Daftar BBM Saat Ini:\n";
    cout << left << setw(5) << "No" << setw(20) << "Nama BBM" << setw(15) << "Harga" << setw(10) << "Stok (L)" << endl;
    for(int i = 0; i < jumlahBBM; ++i) {
        cout << left << setw(5) << i+1 
             << setw(20) << daftarBBM[i].nama 
             << "Rp " << setw(12) << daftarBBM[i].harga 
             << setw(10) << daftarBBM[i].stok << endl;
    }
    
    cout << "\nPilih aksi:\n";
    cout << "1. Tambah Jenis BBM Baru\n";
    cout << "2. Hapus Jenis BBM\n";
    cout << "3. Kembali\n";
    int aksi = bacaAngkaValid("Pilihan: ");

    if(aksi == 1) {
        if(jumlahBBM >= MAX_BBM) {
            cout << "\nGagal menambah data! Kapasitas database BBM penuh.\n";
            return;
        }

        string namaBaru;
        cout << "Masukkan Nama BBM Baru: "; cin.ignore(); getline(cin, namaBaru);

        // --- VALIDASI PENGECEKAN DUPLIKASI DATA NAMA ---
        bool sudahAda = false;
        for(int i = 0; i < jumlahBBM; ++i) {
            if(daftarBBM[i].nama == namaBaru) {
                sudahAda = true;
                break;
            }
        }

        if(sudahAda) {
            cout << "\n[PERINGATAN] Gagal menambahkan! Jenis BBM \"" << namaBaru << "\" sudah terdaftar di sistem.\n";
            return; 
        }

        if(namaBaru.empty()) {
            cout << "\nNama BBM tidak boleh kosong!\n";
            return;
        }

        daftarBBM[jumlahBBM].nama = namaBaru;
        daftarBBM[jumlahBBM].harga = bacaAngkaDesimalValid("Masukkan Harga per Liter: Rp ");
        daftarBBM[jumlahBBM].stok = bacaAngkaDesimalValid("Masukkan Stok Awal (Liter): ");
        jumlahBBM++;
        cout << "\nJenis BBM baru berhasil ditambahkan!\n";
    } else if(aksi == 2) {
        hapusDataBBM();
    }
}
// Aprillia Rahmasari (akhir)
// Allifa Maulani (awal)
// Fitur baru: menghapus jenis BBM dari daftar dengan menggeser elemen array
void hapusDataBBM() {
    if(jumlahBBM == 0) {
        cout << "\nBelum ada data BBM untuk dihapus.\n";
        return;
    }

    cout << "\n--- HAPUS DATA BBM ---\n";
    for(int i = 0; i < jumlahBBM; ++i) {
        cout << i+1 << ". " << daftarBBM[i].nama << endl;
    }

    int nomor = bacaAngkaValid("Pilih nomor BBM yang akan dihapus (0 untuk batal): ");
    if(nomor <= 0 || nomor > jumlahBBM) {
        cout << "\nDibatalkan atau nomor tidak valid.\n";
        return;
    }

    string namaTerpilih = daftarBBM[nomor-1].nama;
    if(!konfirmasi("Yakin ingin menghapus \"" + namaTerpilih + "\"?")) {
        cout << "\nPenghapusan dibatalkan.\n";
        return;
    }

    for(int i = nomor-1; i < jumlahBBM-1; ++i) {
        daftarBBM[i] = daftarBBM[i+1];
    }
    jumlahBBM--;
    cout << "\nData BBM \"" << namaTerpilih << "\" berhasil dihapus.\n";
}

void kelolaStokBBM() {
    cout << "\n--- TABEL STOK BBM ---\n";
    cout << left << setw(5) << "No" << setw(20) << "Nama BBM" << setw(15) << "Stok Saat Ini (L)" << endl;
    for(int i = 0; i < jumlahBBM; ++i) {
        cout << left << setw(5) << i+1 << setw(20) << daftarBBM[i].nama << setw(15) << daftarBBM[i].stok << endl;
    }
    
    int nomor = bacaAngkaValid("\nPilih nomor BBM untuk restock (0 untuk batal): ");
    if(nomor > 0 && nomor <= jumlahBBM) {
        double tambahanStok = bacaAngkaDesimalValid("Masukkan jumlah pasokan stok baru (Liter): ");
        daftarBBM[nomor-1].stok += tambahanStok;
        cout << "\nStok " << daftarBBM[nomor-1].nama << " berhasil diperbarui!\n";
        cout << "Stok terbaru: " << daftarBBM[nomor-1].stok << " Liter\n";
    } else if(nomor != 0) {
        cout << "\nNomor tidak valid!\n";
    }
}

void kelolaHargaBBM() {
    cout << "\n--- KELOLA HARGA BBM ---\n";
    for(int i = 0; i < jumlahBBM; ++i) {
        cout << i+1 << ". " << daftarBBM[i].nama << " (Harga Sekarang: Rp " << daftarBBM[i].harga << ")\n";
    }
    int nomor = bacaAngkaValid("Pilih nomor BBM yang akan diubah harganya (0 untuk batal): ");
    if(nomor > 0 && nomor <= jumlahBBM) {
        double hargaLama = daftarBBM[nomor-1].harga;
        double hargaBaru = bacaAngkaDesimalValid("Masukkan Harga Baru untuk " + daftarBBM[nomor-1].nama + ": Rp ");
        daftarBBM[nomor-1].harga = hargaBaru;
        cout << "\nHarga " << daftarBBM[nomor-1].nama << " berhasil diubah dari Rp "
             << hargaLama << " menjadi Rp " << hargaBaru << "\n";
    } else if(nomor != 0) {
        cout << "\nNomor tidak valid!\n";
    }
}

void lihatLaporanPenjualan() {
    cout << "\n=============================================================\n";
    cout << "                RIWAYAT PENJUALAN HARIAN                     \n";
    cout << "=============================================================\n";
    cout << left << setw(12) << "Tanggal" << setw(15) << "Petugas" << setw(15) << "BBM" << setw(10) << "Liter" << setw(15) << "Total Pendapatan" << endl;
    cout << "-------------------------------------------------------------\n";
    double totalSemua = 0;
    for(int i = 0; i < jumlahTransaksi; ++i) {
        cout << left << setw(12) << riwayatTransaksi[i].tanggal 
             << setw(15) << riwayatTransaksi[i].namaPetugas 
             << setw(15) << riwayatTransaksi[i].namaBBM 
             << setw(10) << riwayatTransaksi[i].liter 
             << "Rp " << riwayatTransaksi[i].totalBayar << endl;
        totalSemua += riwayatTransaksi[i].totalBayar;
    }
    cout << "-------------------------------------------------------------\n";
    cout << "TOTAL PENDAPATAN HARIAN: Rp " << totalSemua << "\n";
    cout << "=============================================================\n";
}

// ==================== FUNGSI: LAPORAN STOK LOGISTIK ====================
void lihatLaporanStok() {
    cout << "\n=============================================================\n";
    cout << "                LAPORAN STOK & LOGISTIK BBM                 \n";
    cout << "=============================================================\n";
    cout << left << setw(5) << "No" << setw(20) << "Nama Produk" << setw(18) << "Sisa Stok (L)" << setw(15) << "Status" << endl;
    cout << "-------------------------------------------------------------\n";
    
    for(int i = 0; i < jumlahBBM; ++i) {
    string status = "AMAN";
    if(daftarBBM[i].stok <= 200.0) {
        status = "KRITIS (Butuh Restock!)";
    } else if(daftarBBM[i].stok <= 600.0) {
        status = "WASPADA (Menipis)";
    }
    
    cout << left << setw(5) << i+1 
         << setw(20) << daftarBBM[i].nama 
         << setw(18) << daftarBBM[i].stok 
         << status << endl;
    }
    cout << "=============================================================\n";
    cout << "*Catatan: Segera lakukan pengisian (Restock) jika status Waspada/Kritis.\n";
}

// ==================== FUNGSI: LAPORAN KEUANGAN DETAIL ====================
void lihatLaporanKeuangan() {
    double totalPendapatan = 0;
    double totalVolumeBBM = 0;
    
    cout << "\n=============================================================\n";
    cout << "                    LAPORAN KEUANGAN SPBU                    \n";
    cout << "=============================================================\n";
    
    // Rincian Penjualan per Kategori BBM
    cout << "A. RINGKASAN PENDAPATAN PRODUK:\n";
    cout << "-------------------------------------------------------------\n";
    cout << left << setw(20) << "Nama BBM" << setw(18) << "Volume Terjual" << setw(20) << "Total Omset" << endl;
    cout << "-------------------------------------------------------------\n";
    
    for(int i = 0; i < jumlahBBM; ++i) {
    double volTerjual = 0;
    double omsetProduk = 0;
    
    for(int j = 0; j < jumlahTransaksi; ++j) {
        if(riwayatTransaksi[j].namaBBM == daftarBBM[i].nama) {
            volTerjual += riwayatTransaksi[j].liter;
            omsetProduk += riwayatTransaksi[j].totalBayar;
        }
    }
    
    cout << left << setw(20) << daftarBBM[i].nama 
         << fixed << setprecision(1) << setw(10) << volTerjual << setw(8) << "Liter"
         << "Rp " << fixed << setprecision(0) << omsetProduk << endl;
         
    totalPendapatan += omsetProduk;
    totalVolumeBBM += volTerjual;
}
    
    // Analisis Statistik Keuangan Makro
    cout << "-------------------------------------------------------------\n";
    cout << "B. STATISTIK KEUANGAN GLOBAL:\n";
    cout << "1. Total Transaksi Terjadi   : " << jumlahTransaksi << " Transaksi\n";
    cout << "2. Total Volume BBM Terjual  : " << totalVolumeBBM << " Liter\n";
    cout << "3. TOTAL PENDAPATAN KOTOR    : Rp " << totalPendapatan << "\n";
    
    if(jumlahTransaksi > 0) {
        cout << "4. Rata-rata per Transaksi   : Rp " << (totalPendapatan / jumlahTransaksi) << "\n";
    } else {
        cout << "4. Rata-rata per Transaksi   : Rp 0\n";
    }
    cout << "=============================================================\n";
}

// ==================== FUNGSI BARU: LAPORAN BBM TERLARIS ====================
// Menggunakan algoritma sederhana (selection-like) untuk mengurutkan
// jenis BBM berdasarkan volume terjual tanpa mengubah data asli array daftarBBM.
void laporanBBMTerlaris() {
    if(jumlahBBM == 0) {
        cout << "\nBelum ada data BBM.\n";
        return;
    }

    string namaUrut[MAX_BBM];
    double volumeUrut[MAX_BBM];

    for(int i = 0; i < jumlahBBM; ++i) {
        double vol = 0;
        for(int j = 0; j < jumlahTransaksi; ++j) {
            if(riwayatTransaksi[j].namaBBM == daftarBBM[i].nama) {
                vol += riwayatTransaksi[j].liter;
            }
        }
        namaUrut[i] = daftarBBM[i].nama;
        volumeUrut[i] = vol;
    }

    // Pengurutan menurun (bubble sort sederhana) berdasarkan volume
    for(int i = 0; i < jumlahBBM - 1; ++i) {
        for(int j = 0; j < jumlahBBM - 1 - i; ++j) {
            if(volumeUrut[j] < volumeUrut[j+1]) {
                double tmpVol = volumeUrut[j];
                volumeUrut[j] = volumeUrut[j+1];
                volumeUrut[j+1] = tmpVol;

                string tmpNama = namaUrut[j];
                namaUrut[j] = namaUrut[j+1];
                namaUrut[j+1] = tmpNama;
            }
        }
    }

    cout << "\n=============================================================\n";
    cout << "               LAPORAN BBM TERLARIS (RANKING)                \n";
    cout << "=============================================================\n";
    cout << left << setw(8) << "Rank" << setw(20) << "Nama BBM" << setw(15) << "Volume (L)" << endl;
    cout << "-------------------------------------------------------------\n";
    for(int i = 0; i < jumlahBBM; ++i) {
        cout << left << setw(8) << (i+1) << setw(20) << namaUrut[i]
             << fixed << setprecision(1) << volumeUrut[i] << endl;
    }
    cout << "=============================================================\n";
    if(jumlahBBM > 0) {
        cout << "BBM Paling Laris saat ini: " << namaUrut[0] << "\n";
    }
}

void kelolaDataPegawai() {
    cout << "\n--- KELOLA DATA PEGAWAI ---\n";
    cout << "Daftar Pegawai Aktif:\n";
    cout << left << setw(5) << "No" << setw(15) << "Username" << setw(20) << "Nama Pegawai" << endl;
    for(int i = 0; i < jumlahPegawai; ++i) {
        cout << left << setw(5) << i+1 << setw(15) << daftarPegawai[i].username << setw(20) << daftarPegawai[i].nama << endl;
    }
    
    cout << "\nPilih aksi:\n";
    cout << "1. Tambah Pegawai Baru\n";
    cout << "2. Edit Data Pegawai\n";
    cout << "3. Hapus Pegawai\n";
    cout << "4. Kembali\n";
    int aksi = bacaAngkaValid("Pilihan: ");

    if(aksi == 1) {
        if(jumlahPegawai >= MAX_PEGAWAI) {
            cout << "\nGagal menambah data! Kapasitas database pegawai penuh.\n";
            return;
        }

        string usernameBaru;
        cout << "Username Baru: "; cin >> usernameBaru;

        // Validasi duplikasi username
        for(int i = 0; i < jumlahPegawai; ++i) {
            if(daftarPegawai[i].username == usernameBaru) {
                cout << "\nUsername sudah digunakan pegawai lain! Gagal menambah data.\n";
                return;
            }
        }

        daftarPegawai[jumlahPegawai].username = usernameBaru;
        cout << "Password: "; cin >> daftarPegawai[jumlahPegawai].password;
        cout << "Nama Lengkap Pegawai: "; cin.ignore(); getline(cin, daftarPegawai[jumlahPegawai].nama);
        jumlahPegawai++;
        cout << "\nPegawai baru berhasil didaftarkan!\n";
    } else if(aksi == 2) {
        editDataPegawai();
    } else if(aksi == 3) {
        hapusDataPegawai();
    }
}

// Fitur baru: mengubah data nama/username pegawai yang sudah terdaftar
void editDataPegawai() {
    if(jumlahPegawai == 0) {
        cout << "\nBelum ada data pegawai.\n";
        return;
    }

    for(int i = 0; i < jumlahPegawai; ++i) {
        cout << i+1 << ". " << daftarPegawai[i].nama << " (" << daftarPegawai[i].username << ")\n";
    }

    int nomor = bacaAngkaValid("Pilih nomor pegawai yang akan diedit (0 untuk batal): ");
    if(nomor <= 0 || nomor > jumlahPegawai) {
        cout << "\nDibatalkan atau nomor tidak valid.\n";
        return;
    }

    cout << "Nama baru (kosongkan dengan Enter jika tidak diubah): ";
    cin.ignore();
    string namaBaru;
    getline(cin, namaBaru);
    if(!namaBaru.empty()) {
        daftarPegawai[nomor-1].nama = namaBaru;
    }

    cout << "\nData pegawai berhasil diperbarui!\n";
}
// Allifa Maulani (Akhir)
// Aisyah Dwi Windarti (awal)
// Fitur baru: menghapus data pegawai dari sistem dengan menggeser array
void hapusDataPegawai() {
    if(jumlahPegawai == 0) {
        cout << "\nBelum ada data pegawai untuk dihapus.\n";
        return;
    }

    for(int i = 0; i < jumlahPegawai; ++i) {
        cout << i+1 << ". " << daftarPegawai[i].nama << " (" << daftarPegawai[i].username << ")\n";
    }

    int nomor = bacaAngkaValid("Pilih nomor pegawai yang akan dihapus (0 untuk batal): ");
    if(nomor <= 0 || nomor > jumlahPegawai) {
        cout << "\nDibatalkan atau nomor tidak valid.\n";
        return;
    }

    string namaTerpilih = daftarPegawai[nomor-1].nama;
    if(!konfirmasi("Yakin ingin menghapus pegawai \"" + namaTerpilih + "\"?")) {
        cout << "\nPenghapusan dibatalkan.\n";
        return;
    }

    for(int i = nomor-1; i < jumlahPegawai-1; ++i) {
        daftarPegawai[i] = daftarPegawai[i+1];
    }
    jumlahPegawai--;
    cout << "\nData pegawai \"" << namaTerpilih << "\" berhasil dihapus.\n";
}

// Fitur baru: admin dapat mereset password pegawai tertentu jika lupa password
void ubahPasswordPegawai() {
    if(jumlahPegawai == 0) {
        cout << "\nBelum ada data pegawai.\n";
        return;
    }

    for(int i = 0; i < jumlahPegawai; ++i) {
        cout << i+1 << ". " << daftarPegawai[i].nama << " (" << daftarPegawai[i].username << ")\n";
    }

    int nomor = bacaAngkaValid("Pilih nomor pegawai (0 untuk batal): ");
    if(nomor <= 0 || nomor > jumlahPegawai) {
        cout << "\nDibatalkan.\n";
        return;
    }

    string passwordBaru;
    cout << "Masukkan password baru: ";
    cin >> passwordBaru;
    daftarPegawai[nomor-1].password = passwordBaru;
    cout << "\nPassword untuk " << daftarPegawai[nomor-1].nama << " berhasil diubah.\n";
}

// Fitur baru: mengatur tanggal transaksi sistem, disimpan di variabel global tanggalSistem
void pengaturanSistem() {
    cout << "\n--- PENGATURAN SISTEM ---\n";
    cout << "Tanggal transaksi saat ini: " << tanggalSistem << "\n";
    cout << "1. Ubah Tanggal Sistem\n";
    cout << "2. Ubah Password Pegawai\n";
    cout << "3. Kembali\n";
    int pilihan = bacaAngkaValid("Pilihan: ");

    if(pilihan == 1) {
        string tanggalBaru;
        cout << "Masukkan tanggal baru (format DD-MM-YYYY): ";
        cin >> tanggalBaru;
        tanggalSistem = tanggalBaru;
        cout << "\nTanggal sistem berhasil diperbarui menjadi " << tanggalSistem << "\n";
    } else if(pilihan == 2) {
        ubahPasswordPegawai();
    }
}

// -------------------- MODUL PETUGAS --------------------
//Username: petugas1 Password : 123
//username: petugas2 password : 123
void loginPetugas() {
    string username, password;
    cout << "\n--- LOGIN PETUGAS ---\n";
    cout << "Username: "; cin >> username;
    cout << "Password: "; cin >> password;

    bool ditemukan = false;
    for(int i = 0; i < jumlahPegawai; ++i) {
        if(daftarPegawai[i].username == username && daftarPegawai[i].password == password) {
            ditemukan = true;
            cout << "\nLogin Berhasil! Selamat bekerja, " << daftarPegawai[i].nama << ".\n";
            dashboardPetugas(daftarPegawai[i]);
            break;
        }
    }
    if(!ditemukan) {
        cout << "\nUsername atau Password Petugas salah!\n";
    }
}

void dashboardPetugas(Pegawai p) {
    int pilihan;
    do {
        cout << "\n=========================================\n";
        cout << "            HALAMAN PETUGAS              \n";
        cout << "            " << p.nama << "\n";
        cout << "=========================================\n";
        cout << "1. Transaksi Pengisian BBM (Layani Pelanggan)\n";
        cout << "2. Cek Transaksi Harian Saya\n";
        cout << "3. Ganti Password Saya\n";
        cout << "4. Logout\n";
        cout << "-----------------------------------------\n";
        cout << "Pilihan: "; cin >> pilihan;

        switch(pilihan) {
            case 1: transaksiPengisianBBM(p); break;
            case 2: cekTransaksiHarianPetugas(p); break;
            case 3: gantiPasswordSendiri(p); break;
            case 4: cout << "\nPetugas keluar sistem.\n"; break;
            default: cout << "\nPilihan tidak valid!\n";
        }
    } while(pilihan != 4);
}

// Fitur baru: petugas dapat mengganti password miliknya sendiri secara mandiri
void gantiPasswordSendiri(Pegawai &p) {
    string passwordLama, passwordBaru, konfirmasiBaru;

    cout << "\n--- GANTI PASSWORD ---\n";
    cout << "Masukkan password lama: "; cin >> passwordLama;

    // Mencari data pegawai asli di array global agar perubahan tersimpan permanen
    int indexAsli = -1;
    for(int i = 0; i < jumlahPegawai; ++i) {
        if(daftarPegawai[i].username == p.username) {
            indexAsli = i;
            break;
        }
    }

    if(indexAsli == -1 || daftarPegawai[indexAsli].password != passwordLama) {
        cout << "\nPassword lama salah! Gagal mengganti password.\n";
        return;
    }

    cout << "Masukkan password baru: "; cin >> passwordBaru;
    cout << "Konfirmasi password baru: "; cin >> konfirmasiBaru;

    if(passwordBaru != konfirmasiBaru) {
        cout << "\nKonfirmasi password tidak cocok! Gagal mengganti password.\n";
        return;
    }

    daftarPegawai[indexAsli].password = passwordBaru;
    p.password = passwordBaru;
    cout << "\nPassword berhasil diganti!\n";
}

void transaksiPengisianBBM(Pegawai p) {
    cout << "\n--- HALAMAN TRANSAKSI PENGISIAN BBM ---\n";
    cout << "Pilih Jenis BBM Pelanggan:\n";
    for(int i = 0; i < jumlahBBM; ++i) {
        cout << i+1 << ". " << daftarBBM[i].nama << " (Rp " << daftarBBM[i].harga << "/L) - Stok: " << daftarBBM[i].stok << " L\n";
    }
    int nomor = bacaAngkaValid("Pilihan BBM (nomor): ");
    if(nomor <= 0 || nomor > jumlahBBM) {
        cout << "\nPilihan tidak valid!\n";
        return;
    }

    BBM& bbmDipilih = daftarBBM[nomor-1];
    double liter = bacaAngkaDesimalValid("Masukkan Jumlah Liter Pengisian: ");

    if(liter <= 0) {
        cout << "\nJumlah liter harus lebih dari 0!\n";
        return;
    }

    if(liter > bbmDipilih.stok) {
        cout << "\nTransaksi Gagal! Stok tidak mencukupi.\n";
        cout << "Stok tersedia hanya " << bbmDipilih.stok << " Liter.\n";
        return;
    }

    double totalBayar = liter * bbmDipilih.harga;
    cout << "Total yang harus dibayar: Rp " << totalBayar << endl;
    
    // Form Pembayaran
    double uangBayar = bacaAngkaDesimalValid("\nMasukkan Uang Pembayaran: Rp ");

    if(uangBayar < totalBayar) {
        cout << "Uang tidak cukup! Transaksi dibatalkan.\n";
        cout << "Kekurangan: Rp " << (totalBayar - uangBayar) << "\n";
        return;
    }

    if(jumlahTransaksi >= MAX_TRANSAKSI) {
        cout << "Database transaksi penuh! Transaksi gagal disimpan.\n";
        return;
    }

    // Proses sukses & Potong Stok
    bbmDipilih.stok -= liter;
    double kembalian = uangBayar - totalBayar;

    // Catat Transaksi Tradisional ke Array
    riwayatTransaksi[jumlahTransaksi].tanggal = tanggalSistem;
    riwayatTransaksi[jumlahTransaksi].namaPetugas = p.nama;
    riwayatTransaksi[jumlahTransaksi].namaBBM = bbmDipilih.nama;
    riwayatTransaksi[jumlahTransaksi].liter = liter;
    riwayatTransaksi[jumlahTransaksi].totalBayar = totalBayar;
    jumlahTransaksi++;

    // Cetak Struk Transaksi
    cout << "\n=========================================\n";
    cout << "             STRUK TRANSAKSI SPBU        \n";
    cout << "=========================================\n";
    cout << "Tanggal   : " << tanggalSistem << "\n";
    cout << "Petugas   : " << p.nama << "\n";
    cout << "BBM       : " << bbmDipilih.nama << "\n";
    cout << "Harga/L   : Rp " << bbmDipilih.harga << "\n";
    cout << "Jumlah    : " << liter << " Liter\n";
    cout << "-----------------------------------------\n";
    cout << "Total     : Rp " << totalBayar << "\n";
    cout << "Bayar     : Rp " << uangBayar << "\n";
    cout << "Kembali   : Rp " << kembalian << "\n";
    cout << "=========================================\n";
    cout << "      Terima Kasih & Selamat Jalan       \n";
    cout << "=========================================\n";

    if(bbmDipilih.stok <= 200.0) {
        cout << "\n[PERINGATAN UNTUK ADMIN] Stok " << bbmDipilih.nama
             << " sudah berada pada level KRITIS (" << bbmDipilih.stok << " L).\n";
    }
}

void cekTransaksiHarianPetugas(Pegawai p) {
    cout << "\n--- TRANSAKSI HARIAN OLEH: " << p.nama << " ---\n";
    cout << left << setw(15) << "BBM" << setw(10) << "Liter" << setw(15) << "Total" << endl;
    cout << "-----------------------------------------\n";
    double total = 0;
    int jumlahLayanan = 0;
    for(int i = 0; i < jumlahTransaksi; ++i) {
        if(riwayatTransaksi[i].namaPetugas == p.nama) {
            cout << left << setw(15) << riwayatTransaksi[i].namaBBM << setw(10) << riwayatTransaksi[i].liter << "Rp " << riwayatTransaksi[i].totalBayar << endl;
            total += riwayatTransaksi[i].totalBayar;
            jumlahLayanan++;
        }
    }
    cout << "-----------------------------------------\n";
    cout << "Jumlah Pelanggan Dilayani Hari Ini: " << jumlahLayanan << "\n";
    cout << "Total Kontribusi Anda Hari Ini: Rp " << total << "\n";
}

// --------------------------------------------
//              MODUL PELANGGAN
// --------------------------------------------

void menuPelanggan() {
    int pilihan;
    do {
        cout << "\n=========================================\n";
        cout << "             MODUL PELANGGAN             \n";
        cout << "=========================================\n";
        cout << "1. Lihat Halaman Informasi BBM & Harga\n";
        cout << "2. Lakukan Pengisian & Pembayaran\n";
        cout << "3. Kembali ke Menu Utama\n";
        cout << "-----------------------------------------\n";
        cout << "Pilihan: "; cin >> pilihan;

        switch(pilihan) {
            case 1: lihatInformasiBBM(); break;
            case 2: {
                int tipePelayanan;
                cout << "\nPilih Metode Pelayanan:\n";
                cout << "1. Melalui Petugas (Dilayani)\n";
                cout << "2. Mandiri (Self-Service)\n";
                cout << "Masukkan pilihan (1-2): ";
                cin >> tipePelayanan;

                if (tipePelayanan == 1) {
                    cout << "\n--- PILIH PETUGAS YANG MELAYANI ---\n";
                    for(int i = 0; i < jumlahPegawai; ++i) {
                        cout << i+1 << ". " << daftarPegawai[i].nama << endl;
                    }
                    int pilihPetugas;
                    cout << "Pilih nomor petugas: "; cin >> pilihPetugas;

                    if (pilihPetugas > 0 && pilihPetugas <= jumlahPegawai) {
                        transaksiPengisianBBM(daftarPegawai[pilihPetugas-1]);
                    } else {
                        cout << "\nPetugas tidak valid! Transaksi dibatalkan.\n";
                    }
                } 
                else if (tipePelayanan == 2) {
                    Pegawai selfService = {"-", "self", "Mesin Mandiri"};
                    transaksiPengisianBBM(selfService);
                } 
                else {
                    cout << "\nPilihan metode tidak valid!\n";
                }
                break;
            }
            case 3: cout << "\nKembali ke menu utama.\n"; break;
            default: cout << "\nPilihan tidak valid!\n";
        }
    } while(pilihan != 3);
}

void lihatInformasiBBM() {
    cout << "\n=========================================\n";
    cout << "            HALAMAN INFORMASI BBM        \n";
    cout << "=========================================\n";
    cout << left << setw(5) << "No" << setw(20) << "Jenis BBM" << setw(15) << "Harga Per Liter" << setw(12) << "Status Stok" << endl;
    cout << "-----------------------------------------\n";
    for(int i = 0; i < jumlahBBM; ++i) {
        string status = "Tersedia";
        if(daftarBBM[i].stok <= 200.0) status = "Terbatas";

        cout << left << setw(5) << i+1 << setw(20) << daftarBBM[i].nama << "Rp " << setw(12) << daftarBBM[i].harga << status << endl;
    }
    cout << "=========================================\n";
    cout << "*Harga dapat berubah sewaktu-waktu mengikuti kebijakan SPBU.\n";
}
// Aisyah Dwi Windarti (akhir)
