// =========================================================
// Nama  : Fauzan Ahmad Choiry
// NIM   : 103012400120
// Bagian: Pengujian MLL-01 & BST Part 1 (Minggu 12)
// =========================================================

#include <iostream>
#include "MLL-01/header/penyewa_103012400120.h"
#include "MLL-01/header/kendaraan_103012400120.h"
#include "MLL-01/header/transaksi_103012400120.h"
#include "BST/bst_103012400120.h"
#include "dummy_103012400120.h"

using namespace std;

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

    cout << "=== DATA TRANSAKSI BST - IN-ORDER (URUT TANGGAL MULAI) ===" << endl;
    inOrder(T.root);

    cout << "\n=== DATA TRANSAKSI BST - PRE-ORDER ===" << endl;
    preOrder(T.root);

    cout << "\n=== DATA TRANSAKSI BST - POST-ORDER ===" << endl;
    postOrder(T.root);

    cout << "\n=== UJI PENCARIAN BST (2026-11-12) ===" << endl;
    adrBST cariT = searchBST(T.root, "2026-11-12");
    if (cariT != NULL) {
        cout << "Ditemukan Booking #" << cariT->info.nomor_booking
             << " atas nama " << cariT->info.nama_penyewa
             << " | Total: Rp" << cariT->info.total_biaya << endl;
    } else {
        cout << "Transaksi tidak ditemukan." << endl;
    }

    return 0;
}
