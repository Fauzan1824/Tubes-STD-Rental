# Tubes-STD-Rental — Sistem Manajemen Penyewaan Mobil (Topik 15)

Repositori Tugas Besar Mata Kuliah **Struktur Data** — Fakultas Informatika, Universitas Telkom.  
Aplikasi berbasis C++ CLI untuk mengelola data penyedia rental mobil, katalog model kendaraan, penawaran harga sewa, serta pencatatan riwayat transaksi penyewaan.

---

## Anggota Kelompok

| Nama | NIM |
| :--- | :--- |
| Fauzan Ahmad Choiry | `103012400120` |
| A.Najwa Sabrina Nusawan | `103012400180` |

---
## Progres Pengerjaan Mingguan
| Minggu | Target Pengerjaan | Rincian Deliverable | Status |
| :--- | :--- | :--- | :--- |
| 9 | Inisialisasi Proyek & Git | Setup repositori GitHub, .gitignore, dan kerangka proyek Code::Blocks (rental.cbp). | Selesai |
| 10 | Perancangan ADT MLL & BST | Definisi struktur data dan prototipe header MLL-01 (Parent, Relasi, Child) serta BST (I.S. / F.S.). | Selesai |
| 11 | Fungsional Umum MLL-01 | Implementasi primitif SLL/DLL (createList, isEmpty, insert, delete, find, printAll), spesifikasi I.S. / F.S., dan data dummy MLL (5 penyedia, 6 mobil, 10 relasi). | Selesai |
| 12 | Fungsional Umum BST | Implementasi operasi dasar BST (insert, delete, search, traversal, min/max, height, countNodes) dan 10 data dummy transaksi. | proses |
| 13 | Fungsional Khusus, Bonus & UI | Implementasi integrasi MLL & BST (Khusus/), fitur tambahan (Bonus/), dan menu CLI interaktif (interface.h/.cpp). | Proses |
| 14 | Finalisasi & Demo Aplikasi | Pengujian akhir menyeluruh, perbaikan bug, penyusunan laporan akhir, dan presentasi/demo. | Belum |

---
## Arsitektur Struktur Data

1. **Multi-Linked List Tipe 1 (`MLL-01`)**
   * **Parent (`ListPenyedia`)**: *Single Linked List* (SLL) menyimpan data penyedia jasa rental mobil.
   * **Relasi (`ListRelasi`)**: *Double Linked List* (DLL) menyimpan detail penawaran sewa (harga per hari, jumlah unit tersedia, status ketersediaan) yang terhubung ke elemen child melalui pointer `valChild`.
   * **Child (`ListKendaraan`)**: *Double Linked List* (DLL) menyimpan katalog master model mobil (merek, model, kapasitas penumpang, transmisi).
2. **Binary Search Tree (`BST`)**
   * Menyimpan data transaksi penyewaan mobil dengan **key `tanggal_mulai`** (`YYYY-MM-DD`) untuk mendukung pencarian dan pengurutan jadwal sewa secara kronologis (*in-order traversal*).

---

## Struktur Direktori

```text
Tubes-STD-Rental/
├── .gitignore
├── README.md
└── rental/
    ├── rental.cbp                          # File proyek Code::Blocks
    ├── main.cpp                            # Program utama & pengujian
    ├── dummy_103012400120.h / .cpp         # Data awal MLL-01 & BST
    ├── interface.h / .cpp                  # Antarmuka menu CLI
    ├── MLL-01/
    │   ├── header/                         # ADT Parent, Relasi, & Child
    │   └── implementation/                 # Implementasi primitif MLL-01
    ├── BST/
    │   └── bst_103012400120.h / .cpp       # ADT & implementasi BST
    ├── Khusus/
    │   └── khusus.h / .cpp                 # Fungsional khusus (integrasi MLL & BST)
    └── Bonus/
        └── bonus.h / .cpp                  # Fitur tambahan / statistik
