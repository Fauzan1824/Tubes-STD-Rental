#ifndef BONUS_H
#define BONUS_H

#include "../MLL-01/header/penyewa_103012400120.h"
#include "../MLL-01/header/kendaraan_103012400120.h"
#include "../MLL-01/header/transaksi_103012400120.h"
#include "../BST/bst_103012400120.h"

int hitungPendapatanPenyedia(adrBST root, string id_penyedia);
int hitungPendapatanTotal(adrBST root);
int hitungSewaMobil(adrBST root, string id_mobil);
void tampilkanBelumKembali(adrBST root, int &jumlah);
int rataRataHargaMobil(ListPenyedia LP, string id_mobil);
void penyediaPenawaranTerbanyak(ListPenyedia LP);
void mobilTerlaris(ListKendaraan LK, BST T);
void prosesPengembalian(ListPenyedia &LP, BST &T, string tanggal_mulai);
void tampilkanStatistik(ListPenyedia LP, ListKendaraan LK, BST T);

#endif
