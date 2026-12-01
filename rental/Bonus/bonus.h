#ifndef BONUS_H
#define BONUS_H

#include "../MLL-01/header/penyewa_103012400120.h"
#include "../BST/bst_103012400120.h"

int hitungPendapatanPenyedia(adrBST root, string id_penyedia);
void prosesPengembalianMobil(ListPenyedia &LP, BST &T, string tanggal_mulai, int hariTerlambat);
void filterTransaksiRentangTanggal(adrBST root, string tglAwal, string tglAkhir, int &count);

#endif
