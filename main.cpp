#include "TurnamenGacor.h"

// I.S. Turnamen belum dibuat.
// F.S. Program selesai ketika pengguna memilih 0 atau input berakhir.
int main() {
    Tournament t;
    int pilihan = -1;
    createTournament(t);
    while (pilihan != 0 && cin) {
        cout << "\n";
        cout << "========================================\n";
        cout << "             TURNAMEN GACOR\n";
        cout << "               MENU UTAMA\n";
        cout << "========================================\n";
        cout << "  DATA TIM DAN PEMAIN\n";
        cout << "   1. Daftar tim beserta pemain\n";
        cout << "   2. Tambah pemain ke tim terdaftar\n";
        cout << "   3. Cari tim\n";
        cout << "   4. Cari pemain\n";
        cout << "   5. Daftar tim dan anggota\n";
        cout << "   6. Daftar pemain dan tim\n";
        cout << "----------------------------------------\n";
        cout << "  KEANGGOTAAN DAN PENGHAPUSAN\n";
        cout << "   7. Pasang kembali pemain ke tim\n";
        cout << "   8. Lepas sementara untuk koreksi\n";
        cout << "   9. Hapus tim\n";
        cout << "  10. Hapus pemain\n";
        cout << "  11. Cek keanggotaan\n";
        cout << "  12. Hitung pemain dalam tim\n";
        cout << "  13. Jumlah tim per pemain\n";
        cout << "----------------------------------------\n";
        cout << "  PERTANDINGAN\n";
        cout << "  14. Input hasil pertandingan\n";
        cout << "  15. Peringkat pemain\n";
        cout << "  16. Klasemen tim\n";
        cout << "  17. Diskualifikasi tim\n";
        cout << "----------------------------------------\n";
        cout << "  EDIT DATA\n";
        cout << "  18. Edit tim\n";
        cout << "  19. Edit pemain\n";
        cout << "----------------------------------------\n";
        cout << "   0. Keluar\n";
        cout << "  Pilih menu [0-19] : ";

        if (!(cin >> pilihan)) {
            pilihan = 0;
        } else if (pilihan < 0 || pilihan > 19) {
            cout << "  [!] Pilih angka 0 sampai 19.\n";
        }


        if (pilihan == 1) {
            createTeam(t);
        } else if (pilihan == 2) {
            createPlayer(t);
        } else if (pilihan == 3) {
            searchTeam(t);
        } else if (pilihan == 4) {
            searchPlayer(t);
        } else if (pilihan == 5) {
            showAllTeams(t.firstTeam);
        } else if (pilihan == 6) {
            showAllPlayers(t);
        } else if (pilihan == 7) {
            assignPlayer(t);
        } else if (pilihan == 8) {
            releasePlayer(t);
        } else if (pilihan == 9) {
            deleteTeam(t);
        } else if (pilihan == 10) {
            deletePlayer(t);
        } else if (pilihan == 11) {
            isRelated(t);
        } else if (pilihan == 12) {
            showPlayerCount(t);
        } else if (pilihan == 13) {
            countTeams(t);
        } else if (pilihan == 14) {
            updatePoint(t);
        } else if (pilihan == 15) {
            leaderboard(t);
        } else if (pilihan == 16) {
            teamStanding(t.firstTeam);
        } else if (pilihan == 17) {
            disqualifyTeam(t);
        } else if (pilihan == 18) {
            editTeam(t);
        } else if (pilihan == 19) {
            editPlayer(t);
        }
    }
}
