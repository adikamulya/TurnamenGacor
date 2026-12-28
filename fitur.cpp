#include "TurnamenGacor.h"

// I.S. Tim terdaftar. Posisi 0 menandai mode tanpa bonus.
// F.S. Periksa urutan match dan cegah hasil ganda untuk tim yang sama.
bool validResult(adrTeam teams, adrTeam tim, int match, int posisi) {
}

// I.S. Panitia menyiapkan hasil satu tim dalam satu match.
// F.S. Jika valid, catat 1 poin per kill pada pemain dan perbarui lastMatch.
//      Jika bonus aktif, hitung poin posisi 1-16 di sini, tambahkan ke
void updatePoint(Tournament &t) {
}

// I.S. Setiap pemain berada di satu list.
// F.S. Tampilkan pemain dari total kill tertinggi tanpa mengubah link.
void leaderboard(Tournament &t) {
}

// I.S. Maksimal 16 tim terdaftar. Keanggotaan tetap selama pertandingan.
// F.S. Urutkan tim berdasarkan jumlah points anggota ditambah placementPoint.
void teamStanding(adrTeam teams) {
}

// I.S. Panitia memilih aksi untuk satu tim.
// F.S. Jika ada, tim dan anggotanya dilepas.
void disqualifyTeam(Tournament &t) {
}
