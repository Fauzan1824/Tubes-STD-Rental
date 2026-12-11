#include <iostream>
#include <cstdlib>
#include <ctime>
#include "MLL-01/header/penyewa_103012400120.h"
#include "MLL-01/header/kendaraan_103012400120.h"
#include "MLL-01/header/transaksi_103012400120.h"
#include "BST/bst_103012400120.h"
#include "dummy_103012400120.h"
#include "interface_103012400120.h"

using namespace std;

int main() {
    srand(time(0));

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
