#include "TurnamenGacor.h"

// I.S. List boleh kosong.
// F.S. p menerima node pertama yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteFirstTeam(adrTeam &head, adrTeam &p) {
}

// I.S. List boleh kosong.
// F.S. p menerima node terakhir yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteLastTeam(adrTeam &head, adrTeam &p) {
}

// I.S. prev boleh nullptr atau menunjuk node dalam list.
// F.S. p menerima node setelah prev yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteAfterTeam(adrTeam prev, adrTeam &p) {
}

// I.S. List boleh kosong.
// F.S. p menerima node pertama yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteFirstPlayer(adrPlayer &head, adrPlayer &p) {
}

// I.S. List boleh kosong.
// F.S. p menerima node terakhir yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteLastPlayer(adrPlayer &head, adrPlayer &p) {
}

// I.S. prev boleh nullptr atau menunjuk node dalam list.
// F.S. p menerima node setelah prev yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteAfterPlayer(adrPlayer prev, adrPlayer &p) {
}

// I.S. Panitia memilih aksi untuk satu tim dan pemain.
// F.S. Pemain bebas pindah ke tim tujuan. Tolak jika tim tidak ada atau pemain tidak bebas.
void assignPlayer(Tournament &t) {
}

// I.S. Panitia memilih aksi untuk satu tim dan pemain.
// F.S. Jika relasi ada, pemain kembali ke freeList tanpa kehilangan poin.
void releasePlayer(Tournament &t) {
}

// I.S. Panitia memilih aksi untuk satu tim.
// F.S. Jika ada, tim dilepas, semua anggotanya masuk freeList.
void deleteTeam(Tournament &t) {
}

// I.S. Panitia memilih penghapusan pemain.
// F.S. Jika ada, pemain dilepas dari list asal.
void deletePlayer(Tournament &t) {
}

// I.S. Pengguna ingin memeriksa keanggotaan pemain.
// F.S. Periksa tim sebelum mengecek keanggotaan.
bool isRelated(Tournament &t) {
}

// I.S. Tim ditemukan.
// F.S. Menghasilkan banyak pemain di tim, termasuk nol.
int countPlayers(adrTeam team) {
}

// I.S. Daftar tim boleh kosong.
// F.S. Jumlah pemain ditampilkan jika tim ada dan hasil tersedia.
void showPlayerCount(Tournament &t) {
}

// I.S. Daftar pemain boleh kosong.
// F.S. Jumlah tim ditampilkan jika pemain ada dan hasil tersedia.
int countTeams(Tournament &t) {
}
