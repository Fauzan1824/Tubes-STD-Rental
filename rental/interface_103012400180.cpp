#include <iostream>
#include "interface_103012400120.h"
#include "Bonus/bonus_103012400180.h"

using namespace std;

void menuMLL(ListPenyedia &LP, ListKendaraan &LK) {
    // I.S. : LP dan LK sudah terisi
    // F.S. : menjalankan menu pengelolaan penyedia, mobil, dan penawaran (MLL-01)
    //        hingga pengguna memilih 0
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n=============== MENU DATA MLL-01 ===============" << endl;
        cout << "1. Tampilkan semua mobil" << endl;
        cout << "2. Tampilkan semua penyedia beserta penawaran" << endl;
        cout << "3. Cari penyedia berdasarkan ID" << endl;
        cout << "4. Tambah penyedia baru" << endl;
        cout << "5. Ubah alamat dan kontak penyedia" << endl;
        cout << "6. Hapus penyedia" << endl;
        cout << "7. Tambah penawaran mobil ke penyedia" << endl;
        cout << "8. Ubah penawaran mobil" << endl;
        cout << "9. Hapus penawaran mobil" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih [0-9]: ";
        cin >> pilih;

        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilih = -1;
        }

        if (pilih == 1) {
            printAllKendaraan(LK);
        } else if (pilih == 2) {
            printAllPenyedia(LP);
        } else if (pilih == 3) {
            string idP;
            cout << "ID Penyedia: "; cin >> idP;
            adrPenyedia P = findPenyedia(LP, idP);
            if (P != NULL) {
                cout << "Ditemukan: " << P->info.nama << " | " << P->info.alamat
                     << " | " << P->info.kontak << endl;
                printAllRelasi(P->relasi);
            } else {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            }
        } else if (pilih == 4) {
            infotypePenyedia data;
            cout << "ID Penyedia (cth P06): "; cin >> data.id_penyedia;
            if (findPenyedia(LP, data.id_penyedia) != NULL) {
                cout << "[Gagal] ID penyedia sudah dipakai." << endl;
            } else {
                cin.ignore(1000, '\n');
                cout << "Nama                 : "; getline(cin, data.nama);
                cout << "Alamat               : "; getline(cin, data.alamat);
                cout << "Kontak               : "; cin >> data.kontak;
                insertLastPenyedia(LP, allocatePenyedia(data));
                cout << "[Berhasil] Penyedia " << data.nama << " ditambahkan." << endl;
            }
        } else if (pilih == 5) {
            string idP, alamat, kontak;
            cout << "ID Penyedia          : "; cin >> idP;
            if (findPenyedia(LP, idP) == NULL) {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            } else {
                cin.ignore(1000, '\n');
                cout << "Alamat baru          : "; getline(cin, alamat);
                cout << "Kontak baru          : "; cin >> kontak;
                updatePenyedia(LP, idP, alamat, kontak);
                cout << "[Berhasil] Data penyedia diubah." << endl;
            }
        } else if (pilih == 6) {
            string idP;
            adrPenyedia hapus;
            cout << "ID Penyedia yang dihapus: "; cin >> idP;
            deletePenyedia(LP, idP, hapus);
            if (hapus != NULL) {
                cout << "[Berhasil] Penyedia " << hapus->info.nama << " dihapus." << endl;
                adrRelasi R;
                while (!isEmptyRelasi(hapus->relasi)) {
                    deleteFirstRelasi(hapus->relasi, R);
                    delete R;
                }
                delete hapus;
            } else {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            }
        } else if (pilih == 7) {
            string idP, idM;
            infotypeRelasi data;
            cout << "ID Penyedia          : "; cin >> idP;
            adrPenyedia P = findPenyedia(LP, idP);
            if (P == NULL) {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            } else {
                cout << "ID Mobil             : "; cin >> idM;
                adrKendaraan M = findKendaraan(LK, idM);
                if (M == NULL) {
                    cout << "[Gagal] Mobil tidak ada di katalog." << endl;
                } else if (findRelasi(P->relasi, idM) != NULL) {
                    cout << "[Gagal] Penyedia sudah menawarkan mobil ini." << endl;
                } else {
                    cout << "Harga sewa per hari  : "; cin >> data.harga_sewa_per_hari;
                    cout << "Jumlah unit          : "; cin >> data.jumlah_unit_tersedia;
                    data.status_ketersediaan = "Habis";
                    if (data.jumlah_unit_tersedia > 0) {
                        data.status_ketersediaan = "Tersedia";
                    }
                    insertLastRelasi(P->relasi, allocateRelasi(data, M));
                    cout << "[Berhasil] Penawaran ditambahkan." << endl;
                }
            }
        } else if (pilih == 8) {
            string idP, idM;
            int harga, unit;
            cout << "ID Penyedia          : "; cin >> idP;
            adrPenyedia P = findPenyedia(LP, idP);
            if (P == NULL) {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            } else {
                cout << "ID Mobil             : "; cin >> idM;
                if (findRelasi(P->relasi, idM) == NULL) {
                    cout << "[Gagal] Penawaran tidak ditemukan." << endl;
                } else {
                    cout << "Harga baru per hari  : "; cin >> harga;
                    cout << "Jumlah unit baru     : "; cin >> unit;
                    string statusBaru = "Habis";
                    if (unit > 0) {
                        statusBaru = "Tersedia";
                    }
                    updateRelasi(P->relasi, idM, harga, unit, statusBaru);
                    cout << "[Berhasil] Penawaran diubah." << endl;
                }
            }
        } else if (pilih == 9) {
            string idP, idM;
            adrRelasi hapus;
            cout << "ID Penyedia          : "; cin >> idP;
            adrPenyedia P = findPenyedia(LP, idP);
            if (P == NULL) {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            } else {
                cout << "ID Mobil             : "; cin >> idM;
                deleteRelasi(P->relasi, idM, hapus);
                if (hapus != NULL) {
                    cout << "[Berhasil] Penawaran dihapus." << endl;
                    delete hapus;
                } else {
                    cout << "[Gagal] Penawaran tidak ditemukan." << endl;
                }
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuBST(BST &T) {
    // I.S. : T sudah terisi data transaksi
    // F.S. : menjalankan menu pengelolaan data transaksi (BST) hingga pengguna memilih 0
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n============== MENU TRANSAKSI (BST) ==============" << endl;
        cout << "1. Tampilkan transaksi urut tanggal mulai (in-order)" << endl;
        cout << "2. Tampilkan pre-order" << endl;
        cout << "3. Tampilkan post-order" << endl;
        cout << "4. Cari transaksi berdasarkan tanggal mulai" << endl;
        cout << "5. Hapus transaksi berdasarkan tanggal mulai" << endl;
        cout << "6. Info BST (jumlah, tinggi, tanggal terawal dan terakhir)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih [0-6]: ";
        cin >> pilih;

        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilih = -1;
        }

        if (pilih == 1) {
            if (isEmptyBST(T)) {
                cout << "Data transaksi masih kosong." << endl;
            } else {
                inOrder(T.root);
            }
        } else if (pilih == 2) {
            if (isEmptyBST(T)) {
                cout << "Data transaksi masih kosong." << endl;
            } else {
                preOrder(T.root);
            }
        } else if (pilih == 3) {
            if (isEmptyBST(T)) {
                cout << "Data transaksi masih kosong." << endl;
            } else {
                postOrder(T.root);
            }
        } else if (pilih == 4) {
            string tgl;
            cout << "Tanggal mulai (YYYY-MM-DD): "; cin >> tgl;
            adrBST N = searchBST(T.root, tgl);
            if (N != NULL) {
                cout << "Ditemukan: Booking #" << N->info.nomor_booking << " | " << N->info.nama_penyewa
                     << " | Penyedia " << N->info.id_penyedia << " | Mobil " << N->info.id_mobil
                     << " | Rp" << N->info.total_biaya << " (" << N->info.status_pengembalian << ")" << endl;
            } else {
                cout << "[Gagal] Transaksi tidak ditemukan." << endl;
            }
        } else if (pilih == 5) {
            string tgl;
            cout << "Tanggal mulai yang dihapus (YYYY-MM-DD): "; cin >> tgl;
            if (searchBST(T.root, tgl) != NULL) {
                deleteBST(T.root, tgl);
                cout << "[Berhasil] Transaksi tanggal " << tgl << " dihapus." << endl;
            } else {
                cout << "[Gagal] Transaksi tidak ditemukan." << endl;
            }
        } else if (pilih == 6) {
            if (isEmptyBST(T)) {
                cout << "Data transaksi masih kosong." << endl;
            } else {
                cout << "Jumlah transaksi : " << countNodesBST(T.root) << endl;
                cout << "Tinggi BST       : " << heightBST(T.root) << endl;
                cout << "Tanggal terawal  : " << findMinBST(T.root)->info.tanggal_mulai << endl;
                cout << "Tanggal terakhir : " << findMaxBST(T.root)->info.tanggal_mulai << endl;
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuKhusus(ListPenyedia &LP, ListKendaraan &LK, BST &T) {
    // I.S. : LP, LK, dan T sudah terisi
    // F.S. : menjalankan menu fungsional khusus (integrasi MLL dan BST) hingga pengguna memilih 0
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n============== MENU FUNGSIONAL KHUSUS ==============" << endl;
        cout << "1. Cari mobil berdasarkan transmisi dan kapasitas" << endl;
        cout << "2. Cari harga sewa termurah untuk model mobil" << endl;
        cout << "3. Proses pemesanan sewa baru" << endl;
        cout << "4. Tampilkan riwayat transaksi per penyedia" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih [0-4]: ";
        cin >> pilih;

        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilih = -1;
        }

        if (pilih == 1) {
            string trans;
            int kap;
            cout << "Jenis Transmisi (Manual/Matic): "; cin >> trans;
            cout << "Kapasitas Penumpang Minimal   : "; cin >> kap;
            cariPenawaranKriteria(LP, trans, kap);
        } else if (pilih == 2) {
            string idM;
            cout << "Masukkan ID Mobil (cth M01): "; cin >> idM;
            cariTermurahByMobil(LP, LK, idM);
        } else if (pilih == 3) {
            infotypeBST data;
            int durasi;
            cout << "Nomor Booking (cth 1011)     : "; cin >> data.nomor_booking;
            cin.ignore(1000, '\n');
            cout << "Nama Penyewa                 : "; getline(cin, data.nama_penyewa);
            cout << "ID Penyedia (cth P01)        : "; cin >> data.id_penyedia;
            adrPenyedia P = findPenyedia(LP, data.id_penyedia);
            if (P == NULL) {
                cout << "[Gagal] ID Penyedia '" << data.id_penyedia << "' tidak ditemukan." << endl;
            } else {
                cout << "ID Mobil (cth M01)           : "; cin >> data.id_mobil;
                adrRelasi R = findRelasi(P->relasi, data.id_mobil);
                if (R == NULL) {
                    cout << "[Gagal] Penyedia " << P->info.nama << " tidak menawarkan mobil '" << data.id_mobil << "'." << endl;
                } else if (R->info.jumlah_unit_tersedia <= 0) {
                    cout << "[Gagal] Stok unit mobil " << R->valChild->info.model << " di " << P->info.nama << " sedang habis." << endl;
                } else {
                    cout << "Tanggal Mulai (YYYY-MM-DD)   : "; cin >> data.tanggal_mulai;
                    cout << "Tanggal Selesai (YYYY-MM-DD) : "; cin >> data.tanggal_selesai;
                    cout << "Durasi Sewa (hari)           : "; cin >> durasi;
                    prosesSewaBaru(LP, T, data, durasi);
                }
            }
        } else if (pilih == 4) {
            string idP;
            int ketemu = 0;
            cout << "Masukkan ID Penyedia (cth P01): "; cin >> idP;
            if (findPenyedia(LP, idP) == NULL) {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            } else {
                cout << "\n=== RIWAYAT TRANSAKSI PENYEDIA " << idP << " ===" << endl;
                tampilkanTransaksiPenyedia(T.root, idP, ketemu);
                if (ketemu == 0) {
                    cout << "Belum ada transaksi untuk penyedia ini." << endl;
                }
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuBonus(ListPenyedia &LP, ListKendaraan &LK, BST &T) {
    // I.S. : LP, LK, dan T sudah terisi
    // F.S. : menjalankan menu fitur bonus (statistik dan pengembalian mobil)
    //        hingga pengguna memilih 0
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n================= MENU BONUS =================" << endl;
        cout << "1. Statistik ringkasan rental" << endl;
        cout << "2. Pendapatan per penyedia" << endl;
        cout << "3. Daftar mobil yang belum dikembalikan" << endl;
        cout << "4. Proses pengembalian mobil" << endl;
        cout << "5. Rata-rata harga sewa per model mobil" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih [0-5]: ";
        cin >> pilih;

        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilih = -1;
        }

        if (pilih == 1) {
            tampilkanStatistik(LP, LK, T);
        } else if (pilih == 2) {
            string idP;
            cout << "ID Penyedia: "; cin >> idP;
            if (findPenyedia(LP, idP) != NULL) {
                cout << "Total pendapatan " << idP << " : Rp" << hitungPendapatanPenyedia(T.root, idP) << endl;
            } else {
                cout << "[Gagal] Penyedia tidak ditemukan." << endl;
            }
        } else if (pilih == 3) {
            int jumlah = 0;
            cout << "\n=== MOBIL YANG BELUM DIKEMBALIKAN ===" << endl;
            tampilkanBelumKembali(T.root, jumlah);
            if (jumlah == 0) {
                cout << "Semua mobil sudah dikembalikan." << endl;
            }
        } else if (pilih == 4) {
            string tgl;
            cout << "Tanggal mulai transaksi (YYYY-MM-DD): "; cin >> tgl;
            prosesPengembalian(LP, T, tgl);
        } else if (pilih == 5) {
            string idM;
            cout << "ID Mobil: "; cin >> idM;
            adrKendaraan M = findKendaraan(LK, idM);
            if (M == NULL) {
                cout << "[Gagal] Mobil tidak ditemukan di katalog." << endl;
            } else if (rataRataHargaMobil(LP, idM) == 0) {
                cout << "Belum ada penyedia yang menawarkan " << M->info.model << "." << endl;
            } else {
                cout << "Rata-rata harga sewa " << M->info.merek << " " << M->info.model
                     << " : Rp" << rataRataHargaMobil(LP, idM) << "/hari" << endl;
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void mainMenu(ListPenyedia &LP, ListKendaraan &LK, BST &T) {
    // I.S. : LP, LK, dan T sudah terisi data dummy
    // F.S. : menjalankan menu utama aplikasi Rental.in hingga pengguna memilih 0
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n=======================================================" << endl;
        cout << "          RENTAL.IN - SISTEM PENYEWAAN MOBIL            " << endl;
        cout << "=======================================================" << endl;
        cout << "1. Data Penyedia, Mobil, dan Penawaran (MLL-01)" << endl;
        cout << "2. Data Transaksi Penyewaan (BST)" << endl;
        cout << "3. Fungsional Khusus" << endl;
        cout << "4. Fitur Bonus (Statistik dan Pengembalian)" << endl;
        cout << "0. Keluar Program" << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << "Pilih [0-4]: ";
        cin >> pilih;

        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilih = -1;
        }

        if (pilih == 1) {
            menuMLL(LP, LK);
        } else if (pilih == 2) {
            menuBST(T);
        } else if (pilih == 3) {
            menuKhusus(LP, LK, T);
        } else if (pilih == 4) {
            menuBonus(LP, LK, T);
        } else if (pilih == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}
