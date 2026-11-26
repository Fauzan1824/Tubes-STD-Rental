#include "dummy_103012400120.h"

void loadDummyMLL(ListPenyedia &LP, ListKendaraan &LK) {
    // 1. Insert 6 Data Child (Model Mobil)
    insertLastKendaraan(LK, allocateKendaraan({"M01", "Toyota", "Avanza", 7, "Manual"}));
    insertLastKendaraan(LK, allocateKendaraan({"M02", "Honda", "Brio", 5, "Matic"}));
    insertLastKendaraan(LK, allocateKendaraan({"M03", "Toyota", "Innova Reborn", 7, "Matic"}));
    insertLastKendaraan(LK, allocateKendaraan({"M04", "Mitsubishi", "Xpander", 7, "Matic"}));
    insertLastKendaraan(LK, allocateKendaraan({"M05", "Daihatsu", "Sigra", 7, "Manual"}));
    insertLastKendaraan(LK, allocateKendaraan({"M06", "Toyota", "Hiace", 14, "Manual"}));

    // 2. Insert 5 Data Parent (Penyedia Rental)
    insertLastPenyedia(LP, allocatePenyedia({"P01", "Bandung Jaya Trans", "Jl. Soekarno Hatta No. 12", "081211112222"}));
    insertLastPenyedia(LP, allocatePenyedia({"P02", "Dago Rent Car", "Jl. Ir. H. Juanda No. 88", "081233334444"}));
    insertLastPenyedia(LP, allocatePenyedia({"P03", "Bojongsoang Auto", "Jl. Raya Bojongsoang No. 45", "081255556666"}));
    insertLastPenyedia(LP, allocatePenyedia({"P04", "Pasteur Prima Mobil", "Jl. Dr. Djunjunan No. 101", "081277778888"}));
    insertLastPenyedia(LP, allocatePenyedia({"P05", "Buah Batu Garage", "Jl. Buah Batu No. 210", "081299990000"}));

    // Ambil alamat tiap Penyedia dan Mobil untuk dihubungkan
    adrPenyedia P1 = findPenyedia(LP, "P01");
    adrPenyedia P2 = findPenyedia(LP, "P02");
    adrPenyedia P3 = findPenyedia(LP, "P03");
    adrPenyedia P4 = findPenyedia(LP, "P04");
    adrPenyedia P5 = findPenyedia(LP, "P05");

    adrKendaraan M1 = findKendaraan(LK, "M01");
    adrKendaraan M2 = findKendaraan(LK, "M02");
    adrKendaraan M3 = findKendaraan(LK, "M03");
    adrKendaraan M4 = findKendaraan(LK, "M04");
    adrKendaraan M5 = findKendaraan(LK, "M05");
    adrKendaraan M6 = findKendaraan(LK, "M06");

    // 3. Insert 10 Data Relasi (Penawaran Sewa)
    // P01 menawarkan 3 mobil
    insertLastRelasi(P1->relasi, allocateRelasi({350000, 3, "Tersedia"}, M1));
    insertLastRelasi(P1->relasi, allocateRelasi({300000, 2, "Tersedia"}, M2));
    insertLastRelasi(P1->relasi, allocateRelasi({550000, 1, "Tersedia"}, M3));

    // P02 menawarkan 2 mobil
    insertLastRelasi(P2->relasi, allocateRelasi({320000, 4, "Tersedia"}, M2));
    insertLastRelasi(P2->relasi, allocateRelasi({450000, 2, "Tersedia"}, M4));

    // P03 menawarkan 2 mobil
    insertLastRelasi(P3->relasi, allocateRelasi({330000, 3, "Tersedia"}, M1));
    insertLastRelasi(P3->relasi, allocateRelasi({280000, 5, "Tersedia"}, M5));

    // P04 menawarkan 2 mobil
    insertLastRelasi(P4->relasi, allocateRelasi({520000, 2, "Tersedia"}, M3));
    insertLastRelasi(P4->relasi, allocateRelasi({950000, 1, "Tersedia"}, M6));

    // P05 menawarkan 1 mobil
    insertLastRelasi(P5->relasi, allocateRelasi({430000, 2, "Tersedia"}, M4));
}
