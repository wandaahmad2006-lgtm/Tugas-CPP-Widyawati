#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

// 1. STRUKTUR DATA BARU (Gaya Klasik untuk Dev-C++ Lama)
struct BiodataNilaiSiswa {
    string idSiswa;
    string namaSiswa;
    float nilaiTugas;
    float nilaiUts;
    float nilaiUas;
};

// Nama database teks khusus berkas Widya
const string FILE_ARSIP_KLASIK = "arsip_widya.txt";

// 2. FUNGSI HITUNG NILAI AKHIR (20% Tugas, 30% UTS, 50% UAS)
float dapatkanNilaiAkhir(const BiodataNilaiSiswa& data) {
    return (data.nilaiTugas * 0.20f) + (data.nilaiUts * 0.30f) + (data.nilaiUas * 0.50f);
}

// 3. FUNGSI VALIDASI NIM GANDA (Struktur Perulangan For Indeks Klasik Terbalik)
bool validasiIdDuplikat(const vector<BiodataNilaiSiswa>& himpunan, const string& tokenNim) {
    if (himpunan.empty()) return false;
    
    // Menggunakan tipe data size_t dengan loop hitung mundur klasik
    for (size_t i = himpunan.size(); i > 0; --i) {
        if (himpunan[i - 1].idSiswa == tokenNim) {
            return true; // NIM ganda ditemukan
        }
    }
    return false; // NIM unik aman digunakan
}

// 4. FITUR 1: TAMBAH DATA MAHASISWA
void inputSiswaKeSistem(vector<BiodataNilaiSiswa>& himpunan) {
    BiodataNilaiSiswa entriBaru;
    cout << "\n=====================================\n";
    cout << "         REGISTRASI DATA BARU        \n";
    cout << "=====================================\n";
    
    while (true) {
        cout << "Masukkan NIM   : ";
        cin >> entriBaru.idSiswa;
        if (validasiIdDuplikat(himpunan, entriBaru.idSiswa)) {
            cout << "[Pemberitahuan] NIM ditolak! Identitas sudah ada di database.\n";
        } else {
            break;
        }
    }
    
    cin.ignore(); 
    cout << "Masukkan Nama  : ";
    getline(cin, entriBaru.namaSiswa);
    
    while (true) {
        cout << "Angka Tugas    : ";
        cin >> entriBaru.nilaiTugas;
        if (entriBaru.nilaiTugas >= 0.0f && entriBaru.nilaiTugas <= 100.0f) break;
        cout << "[Eror] Batasan nilai tidak valid! Input rentang 0-100.\n";
    }
    
    while (true) {
        cout << "Angka UTS      : ";
        cin >> entriBaru.nilaiUts;
        if (entriBaru.nilaiUts >= 0.0f && entriBaru.nilaiUts <= 100.0f) break;
        cout << "[Eror] Batasan nilai tidak valid! Input rentang 0-100.\n";
    }
    
    while (true) {
        cout << "Angka UAS      : ";
        cin >> entriBaru.nilaiUas;
        if (entriBaru.nilaiUas >= 0.0f && entriBaru.nilaiUas <= 100.0f) break;
        cout << "[Eror] Batasan nilai tidak valid! Input rentang 0-100.\n";
    }
    
    himpunan.push_back(entriBaru);
    cout << "\n[Sukses] Record baru berhasil disimpan ke struktur memori.\n";
}

// 5. FITUR 2: TAMPILKAN SEMUA DATA (Format Tabel Rapi Klasik)
void cetakDaftarTabel(const vector<BiodataNilaiSiswa>& himpunan) {
    cout << "\n===========================================================================\n";
    cout << "                        LAPORAN DATA AKADEMIK MAHASISWA                    \n";
    cout << "===========================================================================\n";
    
    if (himpunan.empty()) {
        cout << "               [Sistem] Lembar tabel kosong. Tidak ada data.               \n";
        cout << "===========================================================================\n";
        return;
    }
    
    cout << left << setw(15) << "NIM" 
         << setw(25) << "Nama Mahasiswa" 
         << right << setw(8) << "Tugas" 
         << setw(7) << "UTS" 
         << setw(7) << "UAS" 
         << setw(13) << "Nilai Akhir" << endl;
    cout << "---------------------------------------------------------------------------\n";
    
    // Perulangan indeks i standar untuk kompatibilitas compiler jadul
    for (size_t i = 0; i < himpunan.size(); ++i) {
        cout << left << setw(15) << himpunan[i].idSiswa 
             << setw(25) << himpunan[i].namaSiswa 
             << right << setw(8) << fixed << setprecision(2) << himpunan[i].nilaiTugas 
             << setw(7) << himpunan[i].nilaiUts 
             << setw(7) << himpunan[i].nilaiUas 
             << setw(13) << dapatkanNilaiAkhir(himpunan[i]) << endl;
    }
    cout << "===========================================================================\n";
}

// 6. FITUR 3: CARI DATA BERDASARKAN NIM
void temukanSiswaViaNim(const vector<BiodataNilaiSiswa>& himpunan) {
    cout << "\n=== PANEL LAYANAN PENCARIAN ===\n";
    if (himpunan.empty()) {
        cout << "Database kosong. Operasi dibatalkan.\n";
        return;
    }
    
    string keyword;
    cout << "Masukkan NIM target: ";
    cin >> keyword;
    
    for (size_t i = 0; i < himpunan.size(); ++i) {
        if (himpunan[i].idSiswa == keyword) {
            cout << "\n[Data Berhasil Ditemukan]\n";
            cout << "NIM         : " << himpunan[i].idSiswa << endl;
            cout << "Nama Mhs    : " << himpunan[i].namaSiswa << endl;
            cout << "Skor Tugas  : " << himpunan[i].nilaiTugas << endl;
            cout << "Skor UTS    : " << himpunan[i].nilaiUts << endl;
            cout << "Skor UAS    : " << himpunan[i].nilaiUas << endl;
            cout << "Skor Akhir  : " << fixed << setprecision(2) << dapatkanNilaiAkhir(himpunan[i]) << endl;
            return;
        }
    }
    cout << "Notif: Profil NIM '" << keyword << "' tidak ada dalam arsip.\n";
}

// 7. FITUR 4: HAPUS DATA BERDASARKAN NIM
void pangkasSiswaViaNim(vector<BiodataNilaiSiswa>& himpunan) {
    cout << "\n=== PANEL LAYANAN PENGHAPUSAN ===\n";
    if (himpunan.empty()) {
        cout << "Database kosong. Tidak ada objek hapus.\n";
        return;
    }
    
    string targetNim;
    cout << "Masukkan NIM yang mau dihapus: ";
    cin >> targetNim;
    
    for (size_t i = 0; i < himpunan.size(); ++i) {
        if (himpunan[i].idSiswa == targetNim) {
            himpunan.erase(himpunan.begin() + i);
            cout << "[Sukses] Data mahasiswa berhasil dieliminasi selamanya.\n";
            return;
        }
    }
    cout << "[Gagal] Target identitas salah atau tidak ditemukan.\n";
}

// 8. FITUR 5: HITUNG RATA-RATA NILAI AKHIR KELAS
void kalkulasiRerataTotal(const vector<BiodataNilaiSiswa>& himpunan) {
    cout << "\n=== STATISTIK NILAI AKHIR KELAS ===\n";
    if (himpunan.empty()) {
        cout << "Sampel data kosong. Rata-rata bernilai 0.\n";
        return;
    }
    
    float akumulator = 0.0f;
    for (size_t i = 0; i < himpunan.size(); ++i) {
        akumulator += dapatkanNilaiAkhir(himpunan[i]);
    }
    
    float rerataKelas = akumulator / himpunan.size();
    cout << "Total Record Mahasiswa: " << himpunan.size() << " jiwa\n";
    cout << "Nilai Rata-rata Kelas : " << fixed << setprecision(2) << rerataKelas << endl;
}

// 9. FITUR 6: SIMPAN DATA KE FILE TEKS
void eksporKeDokumenTeks(const vector<BiodataNilaiSiswa>& himpunan) {
    // Pada C++ lama, argumen open file wajib dikonversi ke .c_str() demi keamanan compiler
    ofstream fileOutput(FILE_ARSIP_KLASIK.c_str());
    if (!fileOutput.is_open()) {
        cout << "[Gagal] Penulisan dokumen ditolak oleh mesin compiler.\n";
        return;
    }
    
    for (size_t i = 0; i < himpunan.size(); ++i) {
        fileOutput << himpunan[i].idSiswa << "&" 
                   << himpunan[i].namaSiswa << "&" 
                   << himpunan[i].nilaiTugas << "&" 
                   << himpunan[i].nilaiUts << "&" 
                   << himpunan[i].nilaiUas << "\n";
    }
    
    fileOutput.close();
    cout << "[Sukses] Duplikasi data aman tersimpan di berkas '" << FILE_ARSIP_KLASIK << "'.\n";
}

// 10. FITUR 7: MUAT DATA DARI FILE TEKS (Data Default: Widyawati Musa)
void imporDariDokumenTeks(vector<BiodataNilaiSiswa>& himpunan, bool statusAwal = false) {
    ifstream fileInput(FILE_ARSIP_KLASIK.c_str());
    
    // JIKA FILE BELUM PERNAH DIBUAT -> DAFTARKAN WIDYAWATI MUSA SECARA OTOMATIS
    if (!fileInput.is_open()) {
        if (statusAwal) {
            BiodataNilaiSiswa mhsDefault;
            mhsDefault.idSiswa = "F401125017";
            mhsDefault.namaSiswa = "Widyawati Musa";
            mhsDefault.nilaiTugas = 85.0f;
            mhsDefault.nilaiUts = 90.0f;
            mhsDefault.nilaiUas = 95.0f;
            himpunan.push_back(mhsDefault);
        }
        return;
    }
    
    himpunan.clear();
    string barisTeks;
    
    while (getline(fileInput, barisTeks)) {
        if (barisTeks.empty()) continue;
        
        stringstream streamKalimat(barisTeks);
        BiodataNilaiSiswa mhs;
        string t, u, a;
        
        getline(streamKalimat, mhs.idSiswa, '&');
        getline(streamKalimat, mhs.namaSiswa, '&');
        getline(streamKalimat, t, '&');
        getline(streamKalimat, u, '&');
        getline(streamKalimat, a, '&');
        
        stringstream ts(t), us(u), as(a);
        if (ts >> mhs.nilaiTugas && us >> mhs.nilaiUts && as >> mhs.nilaiUas) {
            himpunan.push_back(mhs);
        }
    }
    fileInput.close();
    if (!statusAwal) {
        cout << "[Sistem] Sinkronisasi sukses. Menampilkan " << himpunan.size() << " record teranyar.\n";
    }
}

// 11. STRUKTUR MENU UTAMA INTERAKTIF (C++ KLASIK)
int main() {
    vector<BiodataNilaiSiswa> databaseKelas;
    int pilihanMenu;
    
    // Inisialisasi awal membaca profil default Widyawati Musa
    imporDariDokumenTeks(databaseKelas, true);
    
    do {
        cout << "\n=====================================\n";
        cout << "       SISTEM DATABASE AKADEMIK      \n";
        cout << "=====================================\n";
        cout << "1. Input Lembar Siswa Baru\n";
        cout << "2. Tampilkan Format Tabel Utama\n";
        cout << "3. Lacak Data Siswa Berdasarkan NIM\n";
        cout << "4. Hapus Data Siswa Berdasarkan NIM\n";
        cout << "5. Hitung Nilai Rata-rata Kelas\n";
        cout << "6. Backup Data ke File Eksternal\n";
        cout << "7. Sinkronisasi Ulang dari File\n";
        cout << "8. Keluar Aplikasi Konsol\n";
        cout << "-------------------------------------\n";
        cout << "Masukkan Pilihan Anda (1-8): ";
        
        if (!(cin >> pilihanMenu)) {
            cout << "[Sistem] Format salah! Gunakan angka numerik.\n";
            cin.clear();
            
            // Format ignore klasik agar kompatibel dengan std::pilihanMenu di C++98
            cin.ignore(1000, '\n');
            continue;
        }
        
        switch (pilihanMenu) {
            case 1: inputSiswaKeSistem(databaseKelas); break;
            case 2: cetakDaftarTabel(databaseKelas); break;
            case 3: temukanSiswaViaNim(databaseKelas); break;
            case 4: pangkasSiswaViaNim(databaseKelas); break;
            case 5: kalkulasiRerataTotal(databaseKelas); break;
            case 6: eksporKeDokumenTeks(databaseKelas); break;
            case 7: imporDariDokumenTeks(databaseKelas, false); break;
            case 8: cout << "\n[Selesai] Aplikasi ditutup. Sukses selalu buat Widyawati!\n"; break;
            default: cout << "[Sistem] Angka salah. Gunakan jangkauan nomor menu 1 s/d 8.\n";
        }
    } while (pilihanMenu != 8);
    
    return 0;
}
