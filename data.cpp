#include "TurnamenGacor.h"

// I.S. Turnamen baru dibuat.
// F.S. Kedua list kosong.
void createTournament(Tournament &t) {
    t.teams = nullptr;
    t.freeList = nullptr;
}

// I.S. Panitia mendaftarkan satu tim beserta daftar pemainnya.
// F.S. Tim ditambahkan di akhir hanya jika seluruh data pemain valid.
void createTeam(Tournament &t) {
    const int maksTim = 16;
    string nama, kampus, pelatih;
    int jumlah = 0;
    bool mulai = false;
    adrTeam cek = t.teams;
    while (cek != nullptr) {
        jumlah++;
        if (cek->lastMatch > 0) {
            mulai = true;
        }
        cek = cek->next;
    }

    if (mulai) {
        cout << "Pendaftaran sudah ditutup.\n";
    } else if (jumlah >= maksTim) {
        cout << "Kapasitas tim penuh.\n";
    } else {
        cout << "Nama tim: ";
        cin >> nama;
        if (findTeam(t.teams, nama) != nullptr) {
            cout << "Nama tim sudah dipakai.\n";
        } else if (cin) {
            cout << "Asal kampus: ";
            cin >> kampus;
            cout << "Pelatih: ";
            cin >> pelatih;
            int anggota = 0;
            cout << "Jumlah pemain (4-6): ";
            cin >> anggota;

            if (!cin || anggota < 4 || anggota > 6) {
                cout << "Jumlah pemain harus 4 sampai 6.\n";
            } else {
                adrPlayer daftar = nullptr;
                if (inputPemain(t, daftar, anggota)) {
                    adrTeam tim = new Team;
                    tim->name = nama;
                    tim->kampus = kampus;
                    tim->coach = pelatih;
                    tim->lastMatch = 0;
                    tim->placementPoint = 0;
                    tim->lastPosition = 0;
                    tim->player = daftar;
                    tim->next = nullptr;
                    insertTeam(t.teams, tim);
                    cout << "Tim dan pemain berhasil didaftarkan.\n";
                } else {
                    cout << "Pendaftaran tim dibatalkan.\n";
                }
            }
        }
    }
}

// I.S. Pemain baru harus memiliki tim tujuan yang sudah terdaftar.
// F.S. Pemain langsung masuk ke daftar anggota jika tim belum penuh.
void createPlayer(Tournament &t) {
    adrTeam cek = t.teams;
    while (cek != nullptr && cek->lastMatch == 0) {
        cek = cek->next;
    }

    if (t.teams == nullptr) {
        cout << "Daftarkan tim beserta pemain lewat menu 1.\n";
    } else if (cek != nullptr) {
        cout << "Pendaftaran sudah ditutup.\n";
    } else {
        string nama;
        cout << "Nama tim: ";
        cin >> nama;
        adrTeam tim = findTeam(t.teams, nama);
        if (tim == nullptr) {
            cout << "Tim tidak ditemukan.\n";
        } else {
            int jumlah = 0;
            adrPlayer p = tim->player;
            while (p != nullptr) {
                jumlah++;
                p = p->next;
            }
            if (jumlah >= 6) {
                cout << "Tim sudah berisi 6 pemain.\n";
            } else if (inputPemain(t, tim->player, 1)) {
                cout << "Pemain ditambahkan ke tim.\n";
            }
        }
    }
}

// I.S. Jumlah pemain baru antara 1 dan 6. Daftar tujuan masih bisa menampungnya.
// F.S. Jika semua ID dan data valid, sisipkan pemain ke daftar tujuan.
//      Jika ada kesalahan, daftar tujuan tidak berubah.
bool inputPemain(Tournament &t, adrPlayer &daftar, int jumlah) {
    Player formulir[6];
    bool valid = jumlah >= 1 && jumlah <= 6;
    for (int i = 0; i < jumlah && valid; i++) {
        cout << "Pemain ke-" << i + 1 << "\n";
        cout << "ID pemain: ";
        cin >> formulir[i].id;
        if (!cin || formulir[i].id <= 0) {
            cout << "ID invalid.\n";
            valid = false;
        } else {
            valid = findPlayer(t, formulir[i].id) == nullptr;
            for (int j = 0; j < i && valid; j++) {
                if (formulir[j].id == formulir[i].id) {
                    valid = false;
                }
            }
            if (!valid) {
                cout << "ID sudah dipakai.\n";
            } else {
                cout << "Nickname: ";
                cin >> formulir[i].nickname;
                cout << "Role: ";
                cin >> formulir[i].role;
                if (!cin) {
                    valid = false;
                }
            }
        }
    }
    if (valid) {
        for (int i = 0; i < jumlah; i++) {
            adrPlayer p = new Player;
            p->id = formulir[i].id;
            p->nickname = formulir[i].nickname;
            p->role = formulir[i].role;
            p->points = 0;
            p->next = nullptr;
            insertPlayer(daftar, p);
        }
    }
    return valid;
}

// I.S. Nama unik, tim belum terhubung.
// F.S. Tim berada di akhir list.
void insertTeam(adrTeam &teams, adrTeam newTeam) {
    newTeam->next = nullptr;
    if (teams == nullptr) {
        teams = newTeam;
    } else {
        adrTeam last = teams;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = newTeam;
    }
}

// I.S. Pemain belum terhubung ke list mana pun.
// F.S. Pemain berada di awal list tujuan.
void insertPlayer(adrPlayer &head, adrPlayer newPlayer) {
    newPlayer->next = head;
    head = newPlayer;
}

// I.S. Nama tim tersedia.
// F.S. Menghasilkan alamat tim atau nullptr.
adrTeam findTeam(adrTeam teams, string name) {
    while (teams != nullptr && teams->name != name) {
        teams = teams->next;
    }
    return teams;
}

// I.S. ID pemain tersedia.
// F.S. Menghasilkan alamat pemain di freeList atau tim mana pun, atau nullptr jika tidak ada.
adrPlayer findPlayer(Tournament &t, int id) {
    adrPlayer head = t.freeList;
    while (head != nullptr && head->id != id) {
        head = head->next;
    }
    adrTeam tim = t.teams;
    while (head == nullptr && tim != nullptr) {
        head = tim->player;
        while (head != nullptr && head->id != id) {
            head = head->next;
        }
        tim = tim->next;
    }
    return head;
}

// I.S. List tim boleh kosong.
// F.S. Data tim atau pesan tidak ditemukan ditampilkan.
void searchTeam(Tournament &t) {
    string nama;
    cout << "Nama tim: ";
    cin >> nama;
    adrTeam tim = findTeam(t.teams, nama);
    if (tim == nullptr) {
        cout << "Tim tidak ditemukan.\n";
    } else {
        cout << tim->name << " | " << tim->kampus << " | " << tim->coach << '\n';
    }
}

// I.S. List pemain boleh kosong.
// F.S. Data pemain atau pesan tidak ditemukan ditampilkan.
void searchPlayer(Tournament &t) {
    int id = 0;
    cout << "ID pemain: ";
    cin >> id;
    adrPlayer p = findPlayer(t, id);
    if (p == nullptr) {
        cout << "Pemain tidak ditemukan.\n";
    } else {
        cout << p->id << " | " << p->nickname << " | " << p->role << " | " << p->points << " kill\n";
    }
}

// I.S. Daftar tim boleh kosong.
// F.S. Semua tim dan anggotanya tampil, termasuk tim kosong.
void showAllTeams(adrTeam teams) {
    if (teams == nullptr) {
        cout << "Belum ada tim.\n";
    } else {
        cout << "Nama tim | Kampus | Pelatih\n";
        while (teams != nullptr) {
            cout << teams->name << " | " << teams->kampus << " | " << teams->coach << '\n';
            adrPlayer p = teams->player;
            if (p == nullptr) {
                cout << "  Belum ada anggota.\n";
            }
            while (p != nullptr) {
                cout << "  " << p->id << " | " << p->nickname << " | " << p->role << '\n';
                p = p->next;
            }
            teams = teams->next;
        }
    }
}

// I.S. Daftar pemain boleh kosong.
// F.S. Tiap pemain tampil sekali dengan nama tim atau keterangan tanpa tim.
void showAllPlayers(Tournament &t) {
    adrTeam tim = t.teams;
    bool ada = false;
    while (tim != nullptr) {
        adrPlayer p = tim->player;
        while (p != nullptr) {
            if (!ada) {
                cout << "ID | Nickname | Role | Poin | Tim\n";
                ada = true;
            }
            cout << p->id << " | " << p->nickname << " | " << p->role << " | " << p->points << " | " << tim->name << '\n';
            p = p->next;
        }
        tim = tim->next;
    }
    adrPlayer p = t.freeList;
    if (!ada && p != nullptr) {
        cout << "ID | Nickname | Role | Poin | Tim\n";
    }
    while (p != nullptr) {
        cout << p->id << " | " << p->nickname << " | " << p->role << " | " << p->points << " | Menunggu koreksi\n";
        ada = true;
        p = p->next;
    }
    if (!ada) {
        cout << "Belum ada pemain.\n";
    }
}

// I.S. Data tim tersedia.
// F.S. Identitas tim diperbarui tanpa mengubah anggota dan poin.
void editTeam(Tournament &t) {
    string nama, namaBaru, kampus, pelatih;
    cout << "Nama tim: ";
    cin >> nama;
    adrTeam tim = findTeam(t.teams, nama);
    if (tim == nullptr){
        cout << "Tim tidak ditemukan.\n";
    }else{
        cout << "Nama tim baru: ";
        cin >> namaBaru;
        adrTeam lain = findTeam(t.teams, namaBaru);
        if (lain != nullptr && lain != tim){
            cout << "Nama tim sudah dipakai.\n";
        }else if(cin){
            cout << "Asal kampus baru: ";
            cin >> kampus;
            cout << "Pelatih baru: ";
            cin >> pelatih;
            if (cin){
                tim->name = namaBaru;
                tim->kampus = kampus;
                tim->coach = pelatih;
                cout << "Data tim diperbarui.\n";
            }
        }
    }
}

// I.S. Data pemain tersedia.
// F.S. Nickname dan role diperbarui tanpa mengubah ID, poin, dan keanggotaan.
void editPlayer(Tournament &t){
    int id = 0;
    cout << "ID Pemain: ";
    cin >> id;
    adrPlayer p = findPlayer(t, id);
    if (p == nullptr){
        cout << "Pemain tidak ditemukan.\n";
    }else{
        string nick, role;
        cout << "Nickname baru: ";
        cin >> nick;
        cout << "Role baru: ";
        cin >> role;
        if (cin){
            p->nickname = nick;
            p->role = role;
            cout << "Data pemain diperbarui.\n";
        }
    }
}
