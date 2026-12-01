#include <iostream>
#include "MLL-01/header/penyewa_103012400120.h"
#include "MLL-01/header/kendaraan_103012400120.h"
#include "MLL-01/header/transaksi_103012400120.h"
#include "BST/bst_103012400120.h"
#include "dummy_103012400120.h"
#include "Khusus/khusus_103012400120.h"

using namespace std;

void ujiKhusus(ListPenyedia &LP, ListKendaraan &LK, BST &T) {
    // I.S. : LP, LK, dan T sudah terisi data dummy
    // F.S. : hasil pengujian 4 fungsionalitas khusus tercetak dan data sewa baru masuk ke BST
    cariPenawaranKriteria(LP, "Matic", 7);
    cariTermurahByMobil(LP, LK, "M01");

    infotypeBST sewaBaru = {
        "2026-11-29", 1011, "Adi Susanto", "P03", "M01",
        "2026-12-01", 0, "", ""
    };
    prosesSewaBaru(LP, T, sewaBaru, 2);

    int ketemu = 0;
    cout << "\n=== RIWAYAT TRANSAKSI PENYEDIA P03 ===" << endl;
    tampilkanTransaksiPenyedia(T.root, "P03", ketemu);
    cout << "Total transaksi P03: " << ketemu << endl;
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

    // Pengujian Fungsionalitas Khusus (Minggu 13 Part 1)
    ujiKhusus(LP, LK, T);

    cout << "\n=== DATA TRANSAKSI BST SETELAH SEWA BARU (IN-ORDER) ===" << endl;
    inOrder(T.root);

    return 0;
}
