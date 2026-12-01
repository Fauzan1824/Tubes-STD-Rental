#include "khusus_103012400120.h"

void cariPenawaranKriteria(ListPenyedia LP, string transmisi, int minKapasitas) {
    // I.S. : ListPenyedia LP terdefinisi, transmisi dan minKapasitas terisi
    // F.S. : menampilkan seluruh penawaran mobil yang sesuai kriteria transmisi dan kapasitas minimal
    adrPenyedia P = LP.first;
    bool ditemukan = false;

    cout << "\n=== HASIL PENCARIAN MOBIL (" << transmisi << ", Min " << minKapasitas << " Orang) ===" << endl;
    while (P != NULL) {
        adrRelasi R = P->relasi.first;
        while (R != NULL) {
            if (R->valChild != NULL) {
                if (R->valChild->info.jenis_transmisi == transmisi &&
                    R->valChild->info.kapasitas_penumpang >= minKapasitas &&
                    R->info.jumlah_unit_tersedia > 0) {
                    cout << "- Penyedia : " << P->info.nama << " (" << P->info.id_penyedia << ")" << endl;
                    cout << "  Mobil    : [" << R->valChild->info.id_mobil << "] "
                         << R->valChild->info.merek << " " << R->valChild->info.model
                         << " (" << R->valChild->info.kapasitas_penumpang << " orang)" << endl;
                    cout << "  Harga    : Rp" << R->info.harga_sewa_per_hari << "/hari | Unit: "
                         << R->info.jumlah_unit_tersedia << endl;
                    ditemukan = true;
                }
            }
            R = R->next;
        }
        P = P->next;
    }

    if (!ditemukan) {
        cout << "Tidak ada penawaran mobil yang sesuai kriteria atau unit habis." << endl;
    }
}

void cariTermurahByMobil(ListPenyedia LP, ListKendaraan LK, string id_mobil) {
    // I.S. : ListPenyedia LP dan ListKendaraan LK terdefinisi, id_mobil terisi
    // F.S. : menampilkan penyedia dengan tarif sewa harian termurah untuk id_mobil tersebut
    adrKendaraan M = findKendaraan(LK, id_mobil);
    if (M == NULL) {
        cout << "ID Mobil '" << id_mobil << "' tidak ditemukan di katalog." << endl;
    } else {
        adrPenyedia P = LP.first;
        adrPenyedia bestPenyedia = NULL;
        adrRelasi bestRelasi = NULL;

        while (P != NULL) {
            adrRelasi R = findRelasi(P->relasi, id_mobil);
            if (R != NULL && R->info.jumlah_unit_tersedia > 0) {
                if (bestRelasi == NULL || R->info.harga_sewa_per_hari < bestRelasi->info.harga_sewa_per_hari) {
                    bestPenyedia = P;
                    bestRelasi = R;
                }
            }
            P = P->next;
        }

        if (bestPenyedia != NULL && bestRelasi != NULL) {
            cout << "\n=== PENAWARAN TERMURAH UNTUK " << M->info.merek << " " << M->info.model << " ===" << endl;
            cout << "Penyedia : " << bestPenyedia->info.nama << " (" << bestPenyedia->info.alamat << ")" << endl;
            cout << "Kontak   : " << bestPenyedia->info.kontak << endl;
            cout << "Harga    : Rp" << bestRelasi->info.harga_sewa_per_hari << "/hari" << endl;
            cout << "Sisa Unit: " << bestRelasi->info.jumlah_unit_tersedia << " unit" << endl;
        } else {
            cout << "Belum ada penyedia dengan stok tersedia untuk mobil " << M->info.model << "." << endl;
        }
    }
}

void prosesSewaBaru(ListPenyedia &LP, BST &T, infotypeBST dataSewa, int durasiHari) {
    // I.S. : LP, T, dataSewa, dan durasiHari terdefinisi
    // F.S. : jika penyedia, mobil, dan stok tersedia, stok pada relasi berkurang 1, total_biaya dihitung otomatis,
    //        dan node transaksi baru disisipkan ke BST T
    adrPenyedia P = findPenyedia(LP, dataSewa.id_penyedia);
    if (P == NULL) {
        cout << "[Gagal] ID Penyedia '" << dataSewa.id_penyedia << "' tidak ditemukan." << endl;
    } else {
        adrRelasi R = findRelasi(P->relasi, dataSewa.id_mobil);
        if (R == NULL) {
            cout << "[Gagal] Penyedia " << P->info.nama << " tidak menawarkan mobil '" << dataSewa.id_mobil << "'." << endl;
        } else if (R->info.jumlah_unit_tersedia <= 0) {
            cout << "[Gagal] Stok unit mobil " << R->valChild->info.model << " di " << P->info.nama << " sedang habis." << endl;
        } else {
            R->info.jumlah_unit_tersedia = R->info.jumlah_unit_tersedia - 1;
            if (R->info.jumlah_unit_tersedia == 0) {
                R->info.status_ketersediaan = "Habis";
            }

            dataSewa.total_biaya = R->info.harga_sewa_per_hari * durasiHari;
            dataSewa.status_pembayaran = "Lunas";
            dataSewa.status_pengembalian = "Belum Kembali";

            insertBST(T.root, allocateBST(dataSewa));

            cout << "\n[Berhasil] Transaksi Booking #" << dataSewa.nomor_booking << " berhasil dicatat!" << endl;
            cout << "Penyewa      : " << dataSewa.nama_penyewa << endl;
            cout << "Unit         : " << R->valChild->info.merek << " " << R->valChild->info.model
                 << " (" << P->info.nama << ")" << endl;
            cout << "Periode      : " << dataSewa.tanggal_mulai << " s/d " << dataSewa.tanggal_selesai
                 << " (" << durasiHari << " hari)" << endl;
            cout << "Total Biaya  : Rp" << dataSewa.total_biaya << endl;
            cout << "Sisa Unit    : " << R->info.jumlah_unit_tersedia << endl;
        }
    }
}

void tampilkanTransaksiPenyedia(adrBST root, string id_penyedia, int &jumlahKetemu) {
    // I.S. : root BST terdefinisi, id_penyedia terisi, jumlahKetemu terinisialisasi
    // F.S. : menampilkan seluruh transaksi di BST yang memiliki id_penyedia sesuai dan memperbarui jumlahKetemu
    if (root != NULL) {
        tampilkanTransaksiPenyedia(root->left, id_penyedia, jumlahKetemu);
        if (root->info.id_penyedia == id_penyedia) {
            cout << "- [" << root->info.tanggal_mulai << "] Booking #" << root->info.nomor_booking
                 << " | Penyewa: " << root->info.nama_penyewa
                 << " | Mobil: " << root->info.id_mobil
                 << " | Rp" << root->info.total_biaya
                 << " (" << root->info.status_pengembalian << ")" << endl;
            jumlahKetemu = jumlahKetemu + 1;
        }
        tampilkanTransaksiPenyedia(root->right, id_penyedia, jumlahKetemu);
    }
}
