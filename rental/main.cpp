// =========================================================
// Nama  : Fauzan Ahmad Choiry
// NIM   : 103012400120
// Bagian: Pengujian Fungsional Umum MLL-01 & BST Lengkap (Minggu 12)
// =========================================================

#include <iostream>
#include "MLL-01/header/penyewa_103012400120.h"
#include "MLL-01/header/kendaraan_103012400120.h"
#include "MLL-01/header/transaksi_103012400120.h"
#include "BST/bst_103012400120.h"
#include "dummy_103012400120.h"

using namespace std;

// =========================================================
// Nama  : A. Najwa Sabrina Nusawan
// NIM   : 103012400180
// Bagian: Pengujian MLL-01 (Minggu 11)
// =========================================================
void ujiMLL(ListPenyedia &LP, ListKendaraan &LK) {
    // I.S. : LP dan LK sudah terisi data dummy MLL-01
    // F.S. : hasil uji print, find, insert, dan delete pada MLL-01 tercetak,
    //        lalu satu penawaran dihapus dari penyedia P01
    adrPenyedia P;
    adrKendaraan M;
    adrRelasi R;
    adrRelasi hapus;

    cout << "=== DATA MOBIL (CHILD) ===" << endl;
    printAllKendaraan(LK);

    cout << "\n=== DATA PENYEDIA BESERTA PENAWARAN (PARENT & RELASI) ===" << endl;
    printAllPenyedia(LP);

    cout << "\n=== UJI PENCARIAN PENYEDIA P03 ===" << endl;
    P = findPenyedia(LP, "P03");
    if (P != NULL) {
        cout << "Ditemukan: " << P->info.nama << endl;
        printAllRelasi(P->relasi);
    } else {
        cout << "Penyedia tidak ditemukan." << endl;
    }

    cout << "\n=== UJI PENCARIAN PENAWARAN MOBIL M03 DI PENYEDIA P01 ===" << endl;
    P = findPenyedia(LP, "P01");
    R = findRelasi(P->relasi, "M03");
    if (R != NULL) {
        cout << "Ditemukan: " << R->valChild->info.merek << " " << R->valChild->info.model
             << " | Rp" << R->info.harga_sewa_per_hari << "/hari" << endl;
    } else {
        cout << "Penawaran tidak ditemukan." << endl;
    }

    cout << "\n=== UJI TAMBAH PENAWARAN M06 KE PENYEDIA P05 ===" << endl;
    P = findPenyedia(LP, "P05");
    M = findKendaraan(LK, "M06");
    insertLastRelasi(P->relasi, allocateRelasi({900000, 1, "Tersedia"}, M));
    printAllRelasi(P->relasi);

    cout << "\n=== UJI HAPUS PENAWARAN PERTAMA PENYEDIA P01 ===" << endl;
    P = findPenyedia(LP, "P01");
    deleteFirstRelasi(P->relasi, hapus);
    if (hapus != NULL) {
        cout << "Dihapus: " << hapus->valChild->info.merek << " " << hapus->valChild->info.model << endl;
        delete hapus;
    }
    printAllRelasi(P->relasi);
}

int main() {
    ListPenyedia LP;
    ListKendaraan LK;
    BST T;

    createListPenyedia(LP);
    createListKendaraan(LK);
    createBST(T);

    // Memuat data dummy MLL-01 & BST
    loadDummyMLL(LP, LK);
    loadDummyBST(T);

    // Pengujian Minggu 11 (MLL-01)
    ujiMLL(LP, LK);

    // Pengujian Minggu 12 (BST Lengkap)
    cout << "\n=== DATA TRANSAKSI BST - IN-ORDER (URUT TANGGAL MULAI) ===" << endl;
    if (isEmptyBST(T)) {
        cout << "Tree transaksi kosong." << endl;
    } else {
        inOrder(T.root);
    }

    cout << "\n=== DATA TRANSAKSI BST - PRE-ORDER ===" << endl;
    preOrder(T.root);

    cout << "\n=== DATA TRANSAKSI BST - POST-ORDER ===" << endl;
    postOrder(T.root);

    cout << "\n=== STATISTIK & EKSTREMUM BST ===" << endl;
    cout << "Total Node Transaksi : " << countNodesBST(T.root) << endl;
    cout << "Tinggi Pohon BST     : " << heightBST(T.root) << endl;

    adrBST minNode = findMinBST(T.root);
    adrBST maxNode = findMaxBST(T.root);
    if (minNode != NULL) {
        cout << "Transaksi Paling Awal  : " << minNode->info.tanggal_mulai
             << " (" << minNode->info.nama_penyewa << ")" << endl;
    }
    if (maxNode != NULL) {
        cout << "Transaksi Paling Akhir : " << maxNode->info.tanggal_mulai
             << " (" << maxNode->info.nama_penyewa << ")" << endl;
    }

    cout << "\n=== UJI PENCARIAN BST (2026-11-12) ===" << endl;
    adrBST cariT = searchBST(T.root, "2026-11-12");
    if (cariT != NULL) {
        cout << "Ditemukan Booking #" << cariT->info.nomor_booking
             << " atas nama " << cariT->info.nama_penyewa
             << " | Total: Rp" << cariT->info.total_biaya << endl;
    } else {
        cout << "Transaksi tidak ditemukan." << endl;
    }

    cout << "\n=== UJI HAPUS NODE BST (2026-11-15 - ROOT 2 ANAK) ===" << endl;
    deleteBST(T.root, "2026-11-15");
    cout << "Total Node setelah penghapusan: " << countNodesBST(T.root) << endl;
    inOrder(T.root);

    return 0;
}
