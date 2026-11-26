# Tubes-STD-Rental

# Tubes-STD-Rental — Sistem Manajemen Penyewaan Mobil (Topik 15)

Repositori Tugas Besar Mata Kuliah **Struktur Data** — Fakultas Informatika, Universitas Telkom.  
Aplikasi berbasis C++ CLI untuk mengelola data penyedia rental mobil, katalog model kendaraan, penawaran harga sewa, serta pencatatan riwayat transaksi penyewaan.

---

## Anggota Kelompok

| Nama | NIM | Penanda File Kontribusi |
| :--- | :--- | :--- |
| Fauzan Ahmad Choiry | `103012400120` | `*_103012400120.h` / `*_103012400120.cpp` |
| Anggota 2 | `103012400180` | `*_103012400180.cpp` |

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
