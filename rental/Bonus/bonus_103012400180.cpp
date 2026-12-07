#include "bonus_103012400180.h"

int hitungPendapatanPenyedia(adrBST root, string id_penyedia) {
    // I.S. : root BST terdefinisi, id_penyedia terisi
    // F.S. : mengembalikan jumlah total_biaya dari seluruh transaksi lunas milik id_penyedia
    int total;
    if (root == NULL) {
        total = 0;
    } else {
        total = hitungPendapatanPenyedia(root->left, id_penyedia)
              + hitungPendapatanPenyedia(root->right, id_penyedia);
        if (root->info.id_penyedia == id_penyedia && root->info.status_pembayaran == "Lunas") {
            total = total + root->info.total_biaya;
        }
    }
    return total;
}

int hitungPendapatanTotal(adrBST root) {
    // I.S. : root BST terdefinisi
    // F.S. : mengembalikan jumlah total_biaya dari seluruh transaksi lunas di BST
    int total;
    if (root == NULL) {
        total = 0;
    } else {
        total = hitungPendapatanTotal(root->left)
              + hitungPendapatanTotal(root->right);
        if (root->info.status_pembayaran == "Lunas") {
            total = total + root->info.total_biaya;
        }
    }
    return total;
}

int hitungSewaMobil(adrBST root, string id_mobil) {
    // I.S. : root BST terdefinisi, id_mobil terisi
    // F.S. : mengembalikan berapa kali mobil id_mobil disewa (jumlah transaksi)
    int jumlah;
    if (root == NULL) {
        jumlah = 0;
    } else {
        jumlah = hitungSewaMobil(root->left, id_mobil) + hitungSewaMobil(root->right, id_mobil);
        if (root->info.id_mobil == id_mobil) {
            jumlah = jumlah + 1;
        }
    }
    return jumlah;
}

void tampilkanBelumKembali(adrBST root, int &jumlah) {
    // I.S. : root BST terdefinisi, jumlah sudah diisi 0 oleh pemanggil
    // F.S. : menampilkan transaksi yang mobilnya belum dikembalikan (urut tanggal mulai)
    //        dan jumlah bertambah sesuai banyaknya transaksi tersebut
    if (root != NULL) {
        tampilkanBelumKembali(root->left, jumlah);
        if (root->info.status_pengembalian == "Belum Kembali") {
            cout << "- [" << root->info.tanggal_mulai << " s/d " << root->info.tanggal_selesai << "] "
                 << "Booking #" << root->info.nomor_booking
                 << " | Penyewa: " << root->info.nama_penyewa
                 << " | Penyedia: " << root->info.id_penyedia
                 << " | Mobil: " << root->info.id_mobil << endl;
            jumlah = jumlah + 1;
        }
        tampilkanBelumKembali(root->right, jumlah);
    }
}

int rataRataHargaMobil(ListPenyedia LP, string id_mobil) {
    // I.S. : LP terdefinisi, id_mobil terisi
    // F.S. : mengembalikan rata-rata harga sewa per hari mobil id_mobil dari semua
    //        penyedia yang menawarkannya, atau 0 jika tidak ada yang menawarkan
    int total = 0;
    int banyak = 0;
    int rata = 0;
    adrPenyedia P = LP.first;
    adrRelasi R;
    while (P != NULL) {
        R = findRelasi(P->relasi, id_mobil);
        if (R != NULL) {
            total = total + R->info.harga_sewa_per_hari;
            banyak = banyak + 1;
        }
        P = P->next;
    }
    if (banyak > 0) {
        rata = total / banyak;
    }
    return rata;
}

void penyediaPenawaranTerbanyak(ListPenyedia LP) {
    // I.S. : LP terdefinisi (boleh kosong)
    // F.S. : menampilkan penyedia dengan jumlah penawaran mobil terbanyak,
    //        atau pesan kosong jika belum ada penyedia
    adrPenyedia P = LP.first;
    adrPenyedia terbaik = NULL;
    if (P == NULL) {
        cout << "Belum ada data penyedia." << endl;
    } else {
        while (P != NULL) {
            if (terbaik == NULL || countRelasi(P->relasi) > countRelasi(terbaik->relasi)) {
                terbaik = P;
            }
            P = P->next;
        }
        cout << "Penyedia dengan penawaran terbanyak: " << terbaik->info.nama
             << " (" << terbaik->info.id_penyedia << ") - "
             << countRelasi(terbaik->relasi) << " penawaran" << endl;
    }
}

void mobilTerlaris(ListKendaraan LK, BST T) {
    // I.S. : LK dan T terdefinisi (boleh kosong)
    // F.S. : menampilkan mobil yang paling sering disewa berdasarkan data transaksi BST
    adrKendaraan M = LK.first;
    adrKendaraan terbaik = NULL;
    int terbanyak = 0;
    int sewa;
    if (M == NULL) {
        cout << "Belum ada data mobil." << endl;
    } else {
        while (M != NULL) {
            sewa = hitungSewaMobil(T.root, M->info.id_mobil);
            if (terbaik == NULL || sewa > terbanyak) {
                terbaik = M;
                terbanyak = sewa;
            }
            M = M->next;
        }
        cout << "Mobil paling sering disewa: " << terbaik->info.merek << " " << terbaik->info.model
             << " (" << terbaik->info.id_mobil << ") - " << terbanyak << " kali" << endl;
    }
}

void prosesPengembalian(ListPenyedia &LP, BST &T, string tanggal_mulai) {
    // I.S. : LP dan T terdefinisi, tanggal_mulai adalah key transaksi yang dicari
    // F.S. : jika transaksi ada dan belum dikembalikan, statusnya menjadi "Sudah Kembali"
    //        dan stok unit pada penawaran terkait bertambah 1. Jika tidak, pesan ditampilkan
    adrBST N = searchBST(T.root, tanggal_mulai);
    adrPenyedia P;
    adrRelasi R;
    if (N == NULL) {
        cout << "[Gagal] Transaksi dengan tanggal mulai " << tanggal_mulai << " tidak ditemukan." << endl;
    } else if (N->info.status_pengembalian == "Sudah Kembali") {
        cout << "[Info] Mobil pada transaksi ini sudah dikembalikan." << endl;
    } else {
        N->info.status_pengembalian = "Sudah Kembali";
        P = findPenyedia(LP, N->info.id_penyedia);
        if (P != NULL) {
            R = findRelasi(P->relasi, N->info.id_mobil);
            if (R != NULL) {
                R->info.jumlah_unit_tersedia = R->info.jumlah_unit_tersedia + 1;
                R->info.status_ketersediaan = "Tersedia";
            }
        }
        cout << "[Berhasil] Booking #" << N->info.nomor_booking << " atas nama "
             << N->info.nama_penyewa << " sudah dikembalikan." << endl;
    }
}

void tampilkanStatistik(ListPenyedia LP, ListKendaraan LK, BST T) {
    // I.S. : LP, LK, dan T terdefinisi
    // F.S. : menampilkan ringkasan statistik rental (jumlah data, pendapatan,
    //        penyedia terbanyak, mobil terlaris)
    cout << "\n=== STATISTIK RENTAL.IN ===" << endl;
    cout << "Jumlah mobil di katalog : " << countKendaraan(LK) << endl;
    cout << "Jumlah penyedia         : " << countPenyedia(LP) << endl;
    cout << "Jumlah transaksi        : " << countNodesBST(T.root) << endl;
    cout << "Total pendapatan        : Rp" << hitungPendapatanTotal(T.root) << endl;
    penyediaPenawaranTerbanyak(LP);
    mobilTerlaris(LK, T);
}
