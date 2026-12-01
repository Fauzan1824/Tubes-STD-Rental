#ifndef KHUSUS_H
#define KHUSUS_H

#include "../MLL-01/header/penyewa_103012400120.h"
#include "../MLL-01/header/kendaraan_103012400120.h"
#include "../MLL-01/header/transaksi_103012400120.h"
#include "../BST/bst_103012400120.h"

void cariPenawaranKriteria(ListPenyedia LP, string transmisi, int minKapasitas);
void cariTermurahByMobil(ListPenyedia LP, ListKendaraan LK, string id_mobil);
void prosesSewaBaru(ListPenyedia &LP, BST &T, infotypeBST dataSewa, int durasiHari);
void tampilkanTransaksiPenyedia(adrBST root, string id_penyedia, int &jumlahKetemu);

#endif
