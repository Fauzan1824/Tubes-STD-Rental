#include <iostream>
#include "MLL-01/header/penyewa_103012400120.h"
#include "MLL-01/header/kendaraan_103012400120.h"
#include "MLL-01/header/transaksi_103012400120.h"
#include "BST/bst_103012400120.h"
#include "dummy_103012400120.h"
#include "Khusus/khusus_103012400120.h"

using namespace std;

void menuKhususFauzan(ListPenyedia &LP, ListKendaraan &LK, BST &T) {
    // I.S. : LP, LK, dan T sudah terisi data dummy
    // F.S. : menjalankan menu interaktif untuk seluruh fungsionalitas khusus hingga pengguna memilih 0
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n=======================================================" << endl;
        cout << "   MENU FUNGSIONAL KHUSUS RENTAL MOBIL (MINGGU 13)     " << endl;
        cout << "=======================================================" << endl;
        cout << "1. Tampilkan Semua Penyedia & Penawaran (MLL-01)" << endl;
        cout << "2. Tampilkan Riwayat Transaksi Urut Tanggal (BST)" << endl;
        cout << "3. Cari Mobil berdasarkan Transmisi & Kapasitas" << endl;
        cout << "4. Cari Harga Sewa Termurah untuk Model Mobil" << endl;
        cout << "5. Proses Pemesanan Sewa Baru (Update MLL + Insert BST)" << endl;
        cout << "6. Tampilkan Riwayat Transaksi per Penyedia" << endl;
        cout << "0. Keluar Program" << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << "Pilih aksi [0-6]: ";
        cin >> pilih;

        if (pilih == 1) {
            printAllPenyedia(LP);
        } else if (pilih == 2) {
            if (isEmptyBST(T)) {
                cout << "Data transaksi penyewaan masih kosong." << endl;
            } else {
                inOrder(T.root);
            }
        } else if (pilih == 3) {
            string trans;
            int kap;
            cout << "Jenis Transmisi (Manual/Matic): "; cin >> trans;
            cout << "Kapasitas Penumpang Minimal   : "; cin >> kap;
            cariPenawaranKriteria(LP, trans, kap);
        } else if (pilih == 4) {
            string idM;
            cout << "Masukkan ID Mobil (cth M01): "; cin >> idM;
            cariTermurahByMobil(LP, LK, idM);
        } else if (pilih == 5) {
            infotypeBST data;
            int durasi;
            cout << "Nomor Booking (cth 1011)     : "; cin >> data.nomor_booking;
            cin.ignore();
            cout << "Nama Penyewa                 : "; getline(cin, data.nama_penyewa);
            cout << "ID Penyedia (cth P01)        : "; cin >> data.id_penyedia;
            cout << "ID Mobil (cth M01)           : "; cin >> data.id_mobil;
            cout << "Tanggal Mulai (YYYY-MM-DD)   : "; cin >> data.tanggal_mulai;
            cout << "Tanggal Selesai (YYYY-MM-DD) : "; cin >> data.tanggal_selesai;
            cout << "Durasi Sewa (hari)           : "; cin >> durasi;
            prosesSewaBaru(LP, T, data, durasi);
        } else if (pilih == 6) {
            string idP;
            int ketemu = 0;
            cout << "Masukkan ID Penyedia (cth P01): "; cin >> idP;
            cout << "\n=== RIWAYAT TRANSAKSI PENYEDIA " << idP << " ===" << endl;
            tampilkanTransaksiPenyedia(T.root, idP, ketemu);
            if (ketemu == 0) {
                cout << "Belum ada transaksi untuk penyedia ini." << endl;
            }
        } else if (pilih == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

int main() {
    ListPenyedia LP;
    ListKendaraan LK;
    BST T;

    createListPenyedia(LP);
    createListKendaraan(LK);
    createBST(T);

    loadDummyMLL(LP, LK);
    loadDummyBST(T);

    // Menjalankan antarmuka menu porsi Fauzan (Fungsional Khusus)
    menuKhususFauzan(LP, LK, T);

    return 0;
}
