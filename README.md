# Tubes-STD-Rental — Sistem Manajemen Penyewaan Mobil (Topik 15)

Repositori Tugas Besar Mata Kuliah **Struktur Data** — S1 Informatika, Fakultas Informatika, Universitas Telkom.  
Aplikasi **Rental.in** berbasis C++ CLI (*Command Line Interface*) untuk mengelola data penyedia rental mobil, katalog model kendaraan, penawaran harga sewa, serta pencatatan riwayat transaksi penyewaan secara terintegrasi menggunakan **Multi-Linked List (`MLL-01`)** dan **Binary Search Tree (`BST`)**.

---

## Anggota Kelompok & Pembagian Tugas

| Nama | NIM | Tanggung Jawab & Modul yang Dikerjakan |
| :--- | :--- | :--- |
| **Fauzan Ahmad Choiry** | `103012400120` | • Perancangan Header ADT MLL-01 (`MLL-01/header/kendaraan_103012400120.h`, `penyewa_103012400120.h`, `transaksi_103012400120.h`)<br>• Implementasi Primitif Child MLL-01 (`MLL-01/implementation/kendaraan/kendaraan_103012400120.cpp`)<br>• Perancangan & Implementasi ADT BST (`BST/bst_103012400120.h`, `BST/bst_103012400120.cpp`)<br>• Penyusunan Data Dummy Awal MLL-01 & BST (`dummy_103012400120.h`, `dummy_103012400120.cpp`)<br>• Modul Fungsional Khusus / Integrasi MLL & BST (`Khusus/khusus_103012400120.h`, `Khusus/khusus_103012400120.cpp`)<br>• Deklarasi Header Antarmuka (`interface_103012400120.h`) & Program Utama (`main.cpp`) |
| **A. Najwa Sabrina Nusawan** | `103012400180` | • Implementasi Primitif Parent & Relasi MLL-01 (`MLL-01/implementation/penyewa/penyewa_103012400180.cpp`, `transaksi/transaksi_103012400180.cpp`)<br>• Modul Fungsional Saran / Bonus (`Bonus/bonus_103012400180.h`, `Bonus/bonus_103012400180.cpp`)<br>• Implementasi Antarmuka Menu CLI Interaktif & Validasi Input (`interface_103012400180.cpp`) & Program Utama (`main.cpp`) |

---

## Progres Pengerjaan Mingguan

| Minggu | Target Pengerjaan | Rincian Deliverable | Status |
| :--- | :--- | :--- | :--- |
| 9 | Inisialisasi Proyek & Git | Setup repositori GitHub, `.gitignore`, dan kerangka proyek Code::Blocks (`rental.cbp`). | Selesai |
| 10 | Perancangan ADT MLL & BST | Definisi struktur data dan prototipe header MLL-01 (Parent, Relasi, Child) serta BST (I.S. / F.S.). | Selesai |
| 11 | Fungsional Umum MLL-01 | Implementasi primitif SLL/DLL (`createList`, `isEmpty`, `allocate`, `insertFirst/Last/After`, `deleteFirst/Last/After`, `find`, `printAll`, `update`, `count`), spesifikasi I.S. / F.S., dan data dummy MLL (5 penyedia, 6 mobil, 10 relasi). | Selesai |
| 12 | Fungsional Umum BST | Implementasi operasi dasar BST (`insert`, `delete`, `search`, traversal, `min`/`max`, `height`, `countNodes`) dan 10 data dummy transaksi. | Selesai |
| 13 | Fungsional Khusus, Bonus & UI | Implementasi integrasi MLL & BST (`Khusus/`), fitur statistik & pengembalian (`Bonus/`), serta menu CLI interaktif (`interface`). | Selesai |
| 14 | Finalisasi & Demo Aplikasi | Pengujian akhir menyeluruh, perbaikan validasi bertahap pada input ID penyedia/mobil, dealokasi memori (`delete`), pembaruan nama file `kendaraan_103012400120.cpp`, penyusunan laporan akhir, dan presentasi/demo. | Selesai |

---

## Arsitektur Struktur Data

1. **Multi-Linked List Tipe 1 (`MLL-01`)**
   - **Parent (`ListPenyedia`) — *Singly Linked List* (SLL)**: Menyimpan data penyedia jasa rental mobil (`id_penyedia`, `nama`, `alamat`, `kontak`) beserta sub-list penawaran `ListRelasi relasi`.
   - **Relasi (`ListRelasi`) — *Doubly Linked List* (DLL)**: Menyimpan detail penawaran sewa (`harga_sewa_per_hari`, `jumlah_unit_tersedia`, `status_ketersediaan`) yang terhubung langsung ke elemen *Child* melalui pointer **`valChild`** (menghindari duplikasi data master mobil).
   - **Child (`ListKendaraan`) — *Doubly Linked List* (DLL)**: Menyimpan katalog master model mobil (`id_mobil`, `merek`, `model`, `kapasitas_penumpang`, `jenis_transmisi`).
2. **Binary Search Tree (`BST`)**
   - Menyimpan riwayat transaksi penyewaan mobil dengan **key `tanggal_mulai` (`YYYY-MM-DD`)** beserta `nomor_booking`, `nama_penyewa`, `id_penyedia`, `id_mobil`, `tanggal_selesai`, `total_biaya`, `status_pembayaran`, dan `status_pengembalian`.
   - Format tanggal ISO (`YYYY-MM-DD`) memungkinkan perbandingan leksikografis langsung sehingga *in-order traversal* otomatis menampilkan jadwal sewa secara kronologis.

---

## Rincian Fungsionalitas & Primitif

### 1. Primitif Wajib `MLL-01`
Tersedia lengkap pada ketiga komponen (`ListPenyedia`, `ListKendaraan`, dan `ListRelasi`):
- `createList*`, `isEmpty*`, `allocate*`
- `insertFirst*`, `insertLast*`, `insertAfter*`
- `deleteFirst*`, `deleteLast*`, `deleteAfter*`
- `find*`, `printAll*`, `count*`, serta `updatePenyedia`, `updateRelasi`, `deletePenyedia`, dan `deleteRelasi`.

### 2. Operasi `BST`
- `createBST`, `isEmptyBST`, `allocateBST`
- `insertBST`, `searchBST`, `deleteBST` (menangani kasus 0 anak, 1 anak, dan 2 anak menggunakan *in-order successor* `findMinBST(root->right)`)
- Traversal: `inOrder`, `preOrder`, `postOrder`
- Informasi pohon: `findMinBST`, `findMaxBST`, `heightBST`, `countNodesBST`.

### 3. Fungsional Khusus (`Khusus/`) — Integrasi `MLL-01` & `BST`
- `cariPenawaranKriteria`: Mencari penawaran mobil tersedia berdasarkan jenis transmisi (`Manual`/`Matic`) dan kapasitas penumpang minimal.
- `cariTermurahByMobil`: Mencari penyedia dengan tarif sewa harian termurah untuk model mobil tertentu.
- `prosesSewaBaru`: Validasi penyedia, relasi mobil, dan stok unit; mengurangi stok di MLL-01 secara otomatis (mengubah status menjadi `"Habis"` jika stok mencapai 0); menghitung `total_biaya`; dan menyisipkan transaksi baru ke BST.
- `tampilkanTransaksiPenyedia`: Menampilkan seluruh riwayat transaksi milik satu penyedia secara *in-order*.

### 4. Fungsional Saran / Bonus (`Bonus/`)
- `tampilkanStatistik`: Menampilkan ringkasan operasional (jumlah katalog mobil, penyedia, transaksi, total pendapatan lunas, penyedia dengan penawaran terbanyak, dan mobil terlaris).
- `hitungPendapatanPenyedia` & `rataRataHargaMobil`: Kalkulasi pendapatan transaksi `"Lunas"` per penyedia dan rata-rata tarif sewa harian per model mobil.
- `tampilkanBelumKembali` & `prosesPengembalian`: Menampilkan daftar mobil berstatus `"Belum Kembali"` serta memproses pengembalian yang mengubah status transaksi menjadi `"Sudah Kembali"` dan memulihkan stok unit di MLL-01.

---

## Data Dummy Awal

Saat program dijalankan, sistem otomatis memuat data awal melalui `loadDummyMLL` dan `loadDummyBST`:
- **6 Model Mobil (`ListKendaraan`)**: `M01` (Toyota Avanza), `M02` (Honda Brio), `M03` (Toyota Innova Reborn), `M04` (Mitsubishi Xpander), `M05` (Daihatsu Sigra), `M06` (Toyota Hiace).
- **5 Penyedia Rental (`ListPenyedia`)**: `P01` (Bandung Jaya Trans), `P02` (Dago Rent Car), `P03` (Bojongsoang Auto), `P04` (Pasteur Prima Mobil), `P05` (Buah Batu Garage).
- **10 Relasi Penawaran (`ListRelasi`)**: Tersebar pada kelima penyedia dengan tarif harian mulai Rp280.000 hingga Rp950.000.
- **10 Transaksi Awal (`BST`)**: Booking `#1001`–`#1010` dengan rentang tanggal mulai `2026-11-02` hingga `2026-11-26` (termasuk Booking `#1007` atas nama Dimas Anggara dengan status `"Belum Kembali"`).

---

## Cara Menjalankan Program

1. Buka file proyek `rental/rental.cbp` menggunakan **Code::Blocks** (compiler MinGW GNU GCC).
2. Tekan **F9** (*Build and Run*) untuk mengompilasi dan menjalankan program.
3. Pilih menu utama `1`–`4` untuk mengakses fitur MLL-01, BST, Fungsional Khusus, dan Fitur Bonus, atau `0` untuk keluar.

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
    │       ├── kendaraan/kendaraan_103012400120.cpp
    │       ├── penyewa/penyewa_103012400180.cpp
    │       └── transaksi/transaksi_103012400180.cpp
    ├── BST/
    │   └── bst_103012400120.h / .cpp               # ADT & implementasi BST
    ├── Khusus/
    │   └── khusus_103012400120.h / .cpp            # Fungsional khusus (integrasi MLL & BST)
    └── Bonus/
        └── bonus_103012400180.h / .cpp             # Fitur tambahan, statistik & pengembalian
