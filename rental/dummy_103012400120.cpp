#include "dummy_103012400120.h"

void loadDummyMLL(ListPenyedia &LP, ListKendaraan &LK) {
    // I.S. : ListPenyedia LP dan ListKendaraan LK terdefinisi (kosong)
    // F.S. : LP terisi 5 data penyedia, LK terisi 6 data model mobil,
    //        dan terbentuk 10 relasi penawaran sewa antara penyedia dan mobil
    insertLastKendaraan(LK, allocateKendaraan({"M01", "Toyota", "Avanza", 7, "Manual"}));
    insertLastKendaraan(LK, allocateKendaraan({"M02", "Honda", "Brio", 5, "Matic"}));
    insertLastKendaraan(LK, allocateKendaraan({"M03", "Toyota", "Innova Reborn", 7, "Matic"}));
    insertLastKendaraan(LK, allocateKendaraan({"M04", "Mitsubishi", "Xpander", 7, "Matic"}));
    insertLastKendaraan(LK, allocateKendaraan({"M05", "Daihatsu", "Sigra", 7, "Manual"}));
    insertLastKendaraan(LK, allocateKendaraan({"M06", "Toyota", "Hiace", 14, "Manual"}));

    insertLastPenyedia(LP, allocatePenyedia({"P01", "Bandung Jaya Trans", "Jl. Soekarno Hatta No. 12", "081211112222"}));
    insertLastPenyedia(LP, allocatePenyedia({"P02", "Dago Rent Car", "Jl. Ir. H. Juanda No. 88", "081233334444"}));
    insertLastPenyedia(LP, allocatePenyedia({"P03", "Bojongsoang Auto", "Jl. Raya Bojongsoang No. 45", "081255556666"}));
    insertLastPenyedia(LP, allocatePenyedia({"P04", "Pasteur Prima Mobil", "Jl. Dr. Djunjunan No. 101", "081277778888"}));
    insertLastPenyedia(LP, allocatePenyedia({"P05", "Buah Batu Garage", "Jl. Buah Batu No. 210", "081299990000"}));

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

    insertLastRelasi(P1->relasi, allocateRelasi({350000, 3, "Tersedia"}, M1));
    insertLastRelasi(P1->relasi, allocateRelasi({300000, 2, "Tersedia"}, M2));
    insertLastRelasi(P1->relasi, allocateRelasi({550000, 1, "Tersedia"}, M3));

    insertLastRelasi(P2->relasi, allocateRelasi({320000, 4, "Tersedia"}, M2));
    insertLastRelasi(P2->relasi, allocateRelasi({450000, 2, "Tersedia"}, M4));

    insertLastRelasi(P3->relasi, allocateRelasi({330000, 3, "Tersedia"}, M1));
    insertLastRelasi(P3->relasi, allocateRelasi({280000, 5, "Tersedia"}, M5));

    insertLastRelasi(P4->relasi, allocateRelasi({520000, 2, "Tersedia"}, M3));
    insertLastRelasi(P4->relasi, allocateRelasi({950000, 1, "Tersedia"}, M6));

    insertLastRelasi(P5->relasi, allocateRelasi({430000, 2, "Tersedia"}, M4));
}

void loadDummyBST(BST &T) {
    // I.S. : Tree T terdefinisi (kosong)
    // F.S. : Tree T terisi 10 node data transaksi penyewaan berdasarkan tanggal_mulai
    insertBST(T.root, allocateBST({"2026-11-15", 1001, "Fauzan Ahmad", "P01", "M01", "2026-11-17", 700000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-08", 1002, "Putra Rizaqi", "P02", "M02", "2026-11-10", 640000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-22", 1003, "Budi Santoso", "P04", "M06", "2026-11-24", 1900000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-04", 1004, "Siti Aminah", "P03", "M05", "2026-11-06", 560000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-12", 1005, "Rizky Pratama", "P01", "M03", "2026-11-14", 1100000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-18", 1006, "Nadia Putri", "P02", "M04", "2026-11-20", 900000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-26", 1007, "Dimas Anggara", "P05", "M04", "2026-11-28", 860000, "Lunas", "Belum Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-02", 1008, "Ayu Lestari", "P03", "M01", "2026-11-03", 330000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-10", 1009, "Farhan Kamil", "P04", "M03", "2026-11-11", 520000, "Lunas", "Sudah Kembali"}));
    insertBST(T.root, allocateBST({"2026-11-20", 1010, "Rina Marlina", "P01", "M02", "2026-11-21", 300000, "Lunas", "Sudah Kembali"}));
}
