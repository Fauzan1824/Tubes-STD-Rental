#include <iostream>
#include "MLL-01/header/penyewa_103012400120.h"
#include "MLL-01/header/kendaraan_103012400120.h"
#include "MLL-01/header/transaksi_103012400120.h"
#include "dummy_103012400120.h"

using namespace std;

int main() {
    ListPenyedia LP;
    ListKendaraan LK;

    createListPenyedia(LP);
    createListKendaraan(LK);

    // Memuat data dummy MLL-01 (5 Penyedia, 6 Mobil, 10 Relasi)
    loadDummyMLL(LP, LK);

    cout << "=== KATALOG MODEL MOBIL (CHILD - DLL) ===" << endl;
    printAllKendaraan(LK);

    cout << "\n=== DAFTAR PENYEDIA & PENAWARAN MOBIL (PARENT SLL + RELASI DLL) ===" << endl;
    printAllPenyedia(LP);

    // Pengujian Find Parent & Relasi
    cout << "\n=== UJI PENCARIAN PENYEDIA & RELASI ===" << endl;
    adrPenyedia cariP = findPenyedia(LP, "P01");
    if (cariP != NULL) {
        cout << "Penyedia ditemukan: " << cariP->info.nama << endl;
        adrRelasi cariR = findRelasi(cariP->relasi, "M03");
        if (cariR != NULL) {
            cout << "Penawaran ditemukan: " << cariR->valChild->info.model
                 << " | Harga: Rp" << cariR->info.harga_sewa_per_hari << "/hari" << endl;
        }
    }

    // Pengujian Delete Relasi
    cout << "\n=== UJI HAPUS RELASI PERTAMA PADA P01 ===" << endl;
    adrRelasi hapusR;
    deleteFirstRelasi(cariP->relasi, hapusR);
    if (hapusR != NULL) {
        cout << "Berhasil melepas penawaran mobil: " << hapusR->valChild->info.model << endl;
        delete hapusR;
    }
    printAllRelasi(cariP->relasi);

    return 0;
}
