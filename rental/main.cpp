// =========================================================
// Rental.in - Program Utama
// Fauzan Ahmad Choiry (103012400120) & A. Najwa Sabrina Nusawan (103012400180)
// =========================================================

#include <iostream>
#include "MLL-01/header/penyewa_103012400120.h"
#include "MLL-01/header/kendaraan_103012400120.h"
#include "MLL-01/header/transaksi_103012400120.h"
#include "BST/bst_103012400120.h"
#include "dummy_103012400120.h"
#include "interface_103012400120.h"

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

    // Menjalankan menu utama (MLL-01, BST, Khusus, Bonus)
    mainMenu(LP, LK, T);

    return 0;
}
