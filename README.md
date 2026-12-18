# Tubes-STD-Rental — Sistem Manajemen Penyewaan Mobil (Topik 15)

Repositori Tugas Besar Mata Kuliah **Struktur Data** — Fakultas Informatika, Universitas Telkom.  
Aplikasi **Rental.in** berbasis C++ CLI untuk mengelola data penyedia rental mobil, katalog model kendaraan, penawaran harga sewa, serta pencatatan riwayat transaksi penyewaan.

---

## Anggota Kelompok

| Nama | NIM |
| :--- | :--- |
| Fauzan Ahmad Choiry | `103012400120` |
| A. Najwa Sabrina Nusawan | `103012400180` |

---

## Progres Pengerjaan Mingguan

| Minggu | Target Pengerjaan | Rincian Deliverable | Status |
| :--- | :--- | :--- | :--- |
| 9 | Inisialisasi Proyek & Git | Setup repositori GitHub, `.gitignore`, dan kerangka proyek Code::Blocks (`rental.cbp`). | Selesai |
| 10 | Perancangan ADT MLL & BST | Definisi struktur data dan prototipe header MLL-01 (Parent, Relasi, Child) serta BST (I.S. / F.S.). | Selesai |
| 11 | Fungsional Umum MLL-01 | Implementasi primitif SLL/DLL (`createList`, `isEmpty`, `insert`, `delete`, `find`, `printAll`, `update`, `count`), spesifikasi I.S. / F.S., dan data dummy MLL (5 penyedia, 6 mobil, 10 relasi). | Selesai |
| 12 | Fungsional Umum BST | Implementasi operasi dasar BST (`insert`, `delete`, `search`, traversal, `min`/`max`, `height`, `countNodes`) dan 10 data dummy transaksi. | Selesai |
| 13 | Fungsional Khusus, Bonus & UI | Implementasi integrasi MLL & BST (`Khusus/`), fitur statistik & pengembalian (`Bonus/`), serta menu CLI interaktif (`interface`). | Selesai |
| 14 | Finalisasi & Demo Aplikasi | Pengujian akhir menyeluruh, dealokasi memori & pembersihan repositori, penyusunan laporan akhir, dan presentasi/demo. | Selesai |

---

## Arsitektur Struktur Data

1. **Multi-Linked List Tipe 1 (`MLL-01`)**
   - **Parent (`ListPenyedia`)**: *Single Linked List* (SLL) menyimpan data penyedia jasa rental mobil (`id_penyedia`, `nama`, `alamat`, `kontak`).
   - **Relasi (`ListRelasi`)**: *Double Linked List* (DLL) menyimpan detail penawaran sewa (`harga_sewa_per_hari`, `jumlah_unit_tersedia`, `status_ketersediaan`) yang terhubung ke elemen child melalui pointer `valChild`.
   - **Child (`ListKendaraan`)**: *Double Linked List* (DLL) menyimpan katalog master model mobil (`id_mobil`, `merek`, `model`, `kapasitas_penumpang`, `jenis_transmisi`).
2. **Binary Search Tree (`BST`)**
   - Menyimpan data transaksi penyewaan mobil dengan **key `tanggal_mulai`** (`YYYY-MM-DD`) beserta `nomor_booking`, `nama_penyewa`, `id_penyedia`, `id_mobil`, `tanggal_selesai`, `total_biaya`, `status_pembayaran`, dan `status_pengembalian` untuk mendukung pencarian dan pengurutan jadwal sewa secara kronologis (*in-order traversal*).

---

## Fitur Utama Aplikasi

- **Manajemen Master & Penawaran (`MLL-01`)**: Tambah, tampil, cari, ubah, dan hapus data penyedia rental maupun penawaran unit mobil.
- **Riwayat Transaksi (`BST`)**: Tampilkan riwayat sewa secara *in-order*, *pre-order*, dan *post-order*, cari/hapus transaksi berdasarkan tanggal mulai, serta statistik tinggi dan jumlah node tree.
- **Fungsional Khusus (`Khusus/`)**:
  - Pencarian mobil berdasarkan jenis transmisi (`Manual`/`Matic`) dan kapasitas penumpang minimal.
  - Pencarian penyedia dengan tarif sewa harian termurah untuk model mobil tertentu.
  - Pemrosesan pemesanan sewa baru otomatis (mengurangi stok unit di MLL-01, menghitung total biaya, dan menyimpan transaksi ke BST).
  - Rekap riwayat transaksi per penyedia.
- **Fungsional Saran / Bonus (`Bonus/`)**:
  - Ringkasan statistik rental (total unit, total pendapatan lunas, penyedia dengan penawaran terbanyak, dan mobil terlaris).
  - Kalkulasi pendapatan per penyedia dan rata-rata harga sewa per model mobil.
  - Monitoring daftar mobil berstatus `"Belum Kembali"` serta proses pengembalian mobil otomatis yang memulihkan stok unit di MLL-01.

---

## Cara Menjalankan Program
1. Buka file proyek `rental/rental.cbp` menggunakan **Code::Blocks** (compiler MinGW GNU GCC).
2. Tekan **F9** (*Build and Run*) untuk mengompilasi dan menjalankan program.
3. Pilih menu `1`–`4` pada konsol untuk mengakses fitur MLL-01, BST, Fungsional Khusus, dan Fitur Bonus.

---

## Struktur Direktori

```text
Tubes-STD-Rental/
├── .gitignore
├── README.md
└── rental/
    ├── rental.cbp                                  # File proyek Code::Blocks
    ├── main.cpp                                    # Program utama
    ├── dummy_103012400120.h / .cpp                 # Data awal MLL-01 & BST
    ├── interface_103012400120.h                    # Deklarasi antarmuka menu CLI
    ├── interface_103012400180.cpp                  # Implementasi antarmuka menu CLI
    ├── MLL-01/
    │   ├── header/
    │   │   ├── kendaraan_103012400120.h            # ADT Child (Kendaraan)
    │   │   ├── penyewa_103012400120.h              # ADT Parent (Penyedia)
    │   │   └── transaksi_103012400120.h            # ADT Relasi (Penawaran Sewa)
    │   └── implementation/
    │       ├── kendaraan/kendaraan_103012400180.cpp
    │       ├── penyewa/penyewa_103012400180.cpp
    │       └── transaksi/transaksi_103012400180.cpp
    ├── BST/
    │   └── bst_103012400120.h / .cpp               # ADT & implementasi BST
    ├── Khusus/
    │   └── khusus_103012400120.h / .cpp            # Fungsional khusus (integrasi MLL & BST)
    └── Bonus/
        └── bonus_103012400180.h / .cpp             # Fitur tambahan, statistik & pengembalian
