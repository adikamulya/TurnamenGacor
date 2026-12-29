#include "TurnamenGacor.h"

// I.S. List boleh kosong.
// F.S. p menerima node pertama yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteFirstTeam(adrTeam &head, adrTeam &p) {
    if (head == nullptr) {
        p = nullptr;
    } else {
        p = head;
        head = head->next;
        p->next = nullptr;
    }
}

// I.S. List boleh kosong.
// F.S. p menerima node terakhir yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteLastTeam(adrTeam &head, adrTeam &p) {
    if (head == nullptr) {
        p = nullptr;
    } else if (head->next == nullptr) {
        p = head;
        head = nullptr;
        p->next = nullptr;
    } else {
        adrTeam prev = head;
        while (prev->next->next != nullptr) {
            prev = prev->next;
        }
        p = prev->next;
        prev->next = nullptr;
        p->next = nullptr;
    }
}

// I.S. prev boleh nullptr atau menunjuk node dalam list.
// F.S. p menerima node setelah prev yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteAfterTeam(adrTeam prev, adrTeam &p) {
    if (prev == nullptr || prev->next == nullptr) {
        p = nullptr;
    } else {
        p = prev->next;
        prev->next = p->next;
        p->next = nullptr;
    }
}

// I.S. List boleh kosong.
// F.S. p menerima node pertama yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteFirstPlayer(adrPlayer &head, adrPlayer &p) {
    if (head == nullptr) {
        p = nullptr;
    } else {
        p = head;
        head = head->next;
        p->next = nullptr;
    }
}

// I.S. List boleh kosong.
// F.S. p menerima node terakhir yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteLastPlayer(adrPlayer &head, adrPlayer &p) {
    if (head == nullptr) {
        p = nullptr;
    } else if (head->next == nullptr) {
        p = head;
        head = nullptr;
        p->next = nullptr;
    } else {
        adrPlayer prev = head;
        while (prev->next->next != nullptr) {
            prev = prev->next;
        }
        p = prev->next;
        prev->next = nullptr;
        p->next = nullptr;
    }
}

// I.S. prev boleh nullptr atau menunjuk node dalam list.
// F.S. p menerima node setelah prev yang dilepas dengan next = nullptr, atau nullptr jika tidak ada.
void deleteAfterPlayer(adrPlayer prev, adrPlayer &p) {
    if (prev == nullptr || prev->next == nullptr) {
        p = nullptr;
    } else {
        p = prev->next;
        prev->next = p->next;
        p->next = nullptr;
    }
}

// I.S. Panitia memilih aksi untuk satu tim dan pemain.
// F.S. Pemain bebas pindah ke tim tujuan. Tolak jika tim tidak ada atau pemain tidak bebas.
void assignPlayer(Tournament &t) {
    string namaTim;
    int idPemain;

    cout << "  Nama tim tujuan : ";
    getline(cin >> ws, namaTim);
    adrTeam tim = findTeam(t.firstTeam, namaTim);

    if (tim == nullptr) {
        cout << "  [!] Tim tidak ditemukan.\n";
    } else if (tim->lastMatch > 0) {
        cout << "  [!] Roster terkunci: tim " << tim->name << " sudah mengikuti pertandingan.\n";
    } else if (countPlayers(tim) >= 6) {
        cout << "  [!] Tim " << tim->name << " sudah mencapai batas maksimal 6 pemain.\n";
    } else {
        cout << "  ID pemain bebas : ";
        cin >> idPemain;

        adrPlayer curr = t.freeList;
        adrPlayer prev = nullptr;
        while (curr != nullptr && curr->id != idPemain) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) {
            cout << "  [!] Pemain tidak ditemukan di daftar pemain bebas (freeList).\n";
        } else {
            adrPlayer p = nullptr;
            if (prev == nullptr) {
                deleteFirstPlayer(t.freeList, p);
            } else {
                deleteAfterPlayer(prev, p);
            }
            insertPlayer(tim->player, p);
            cout << "  [+] Pemain " << p->nickname << " berhasil dimasukkan ke tim " << tim->name << ".\n";
        }
    }
}

// I.S. Panitia memilih aksi untuk satu tim dan pemain.
// F.S. Jika relasi ada, pemain kembali ke freeList tanpa kehilangan poin.
void releasePlayer(Tournament &t) {
    string namaTim;
    int idPemain;

    cout << "  Nama tim asal   : ";
    getline(cin >> ws, namaTim);
    adrTeam tim = findTeam(t.firstTeam, namaTim);

    if (tim == nullptr) {
        cout << "  [!] Tim tidak ditemukan.\n";
    } else if (tim->lastMatch > 0) {
        cout << "  [!] Roster terkunci: tim " << tim->name << " sudah mengikuti pertandingan.\n";
    } else {
        cout << "  ID pemain       : ";
        cin >> idPemain;

        adrPlayer curr = tim->player;
        adrPlayer prev = nullptr;
        while (curr != nullptr && curr->id != idPemain) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) {
            cout << "  [!] Pemain tidak tergabung dalam tim " << tim->name << ".\n";
        } else {
            adrPlayer p = nullptr;
            if (prev == nullptr) {
                deleteFirstPlayer(tim->player, p);
            } else {
                deleteAfterPlayer(prev, p);
            }
            insertPlayer(t.freeList, p);
            cout << "  [+] Pemain " << p->nickname << " dilepas ke freeList dengan poin tetap (" << p->points << ").\n";
        }
    }
}

// I.S. Panitia memilih aksi untuk satu tim.
// F.S. Jika ada, tim dilepas, semua anggotanya masuk freeList.
void deleteTeam(Tournament &t) {
    string namaTim;
    cout << "  Nama tim yang akan dihapus : ";
    getline(cin >> ws, namaTim);

    adrTeam curr = t.firstTeam;
    adrTeam prev = nullptr;

    while (curr != nullptr && curr->name != namaTim) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "  [!] Tim tidak ditemukan.\n";
    } else if (curr->lastMatch > 0) {
        cout << "  [!] Roster terkunci: tim " << curr->name << " sudah mengikuti pertandingan.\n";
    } else {
        adrPlayer p;
        while (curr->player != nullptr) {
            deleteFirstPlayer(curr->player, p);
            insertPlayer(t.freeList, p);
        }

        adrTeam deletedTeam;
        if (prev == nullptr) {
            deleteFirstTeam(t.firstTeam, deletedTeam);
        } else {
            deleteAfterTeam(prev, deletedTeam);
        }

        cout << "  [+] Tim " << deletedTeam->name << " berhasil dihapus. Semua anggota dipindahkan ke freeList.\n";
        delete deletedTeam;
    }
}


// I.S. Panitia memilih penghapusan pemain.
// F.S. Jika ada, pemain dilepas dari list asal.
void deletePlayer(Tournament &t) {
    int idPemain;
    cout << "  ID pemain yang akan dihapus : ";
    cin >> idPemain;

    adrPlayer deleted = nullptr;
    bool locked = false;

    adrPlayer curr = t.freeList;
    adrPlayer prev = nullptr;
    while (curr != nullptr && curr->id != idPemain) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != nullptr) {
        if (prev == nullptr) {
            deleteFirstPlayer(t.freeList, deleted);
        } else {
            deleteAfterPlayer(prev, deleted);
        }
    } else {
        adrTeam currTeam = t.firstTeam;
        while (currTeam != nullptr && deleted == nullptr && !locked) {
            curr = currTeam->player;
            prev = nullptr;
            while (curr != nullptr && curr->id != idPemain) {
                prev = curr;
                curr = curr->next;
            }

            if (curr != nullptr) {
                if (currTeam->lastMatch > 0) {
                    locked = true;
                    cout << "  [!] Roster terkunci: pemain tergabung di tim " << currTeam->name << " yang sudah bertanding.\n";
                } else {
                    if (prev == nullptr) {
                        deleteFirstPlayer(currTeam->player, deleted);
                    } else {
                        deleteAfterPlayer(prev, deleted);
                    }
                }
            }
            currTeam = currTeam->next;
        }
    }

    if (!locked) {
        if (deleted == nullptr) {
            cout << "  [!] Pemain dengan ID " << idPemain << " tidak ditemukan.\n";
        } else {
            cout << "  [+] Pemain " << deleted->nickname << " (ID: " << deleted->id << ") berhasil dihapus.\n";
            delete deleted;
        }
    }
}

// I.S. Pengguna ingin memeriksa keanggotaan pemain.
// F.S. Periksa tim sebelum mengecek keanggotaan.
bool isRelated(Tournament &t) {
    string namaTim;
    int idPemain;
    bool found = false;

    cout << "  Nama tim  : ";
    getline(cin >> ws, namaTim);
    adrTeam tim = findTeam(t.firstTeam, namaTim);

    if (tim == nullptr) {
        cout << "  [!] Tim tidak ditemukan.\n";
    } else {
        cout << "  ID pemain : ";
        cin >> idPemain;

        adrPlayer curr = tim->player;
        while (curr != nullptr && !found) {
            if (curr->id == idPemain) {
                found = true;
                cout << "  [v] Pemain " << curr->nickname << " merupakan anggota tim " << tim->name << ".\n";
            } else {
                curr = curr->next;
            }
        }

        if (!found) {
            cout << "  [x] Pemain dengan ID " << idPemain << " BUKAN anggota tim " << tim->name << ".\n";
        }
    }

    return found;
}

// I.S. Tim ditemukan.
// F.S. Menghasilkan banyak pemain di tim, termasuk nol.
int countPlayers(adrTeam team) {
    int count = 0;
    if (team != nullptr) {
        adrPlayer curr = team->player;
        while (curr != nullptr) {
            count++;
            curr = curr->next;
        }
    }
    return count;
}

// I.S. Daftar tim boleh kosong.
// F.S. Jumlah pemain ditampilkan jika tim ada dan hasil tersedia.
void showPlayerCount(Tournament &t) {
    if (t.firstTeam == nullptr) {
        cout << "  [!] Daftar tim masih kosong.\n";
    } else {
        string namaTim;
        cout << "  Nama tim : ";
        getline(cin >> ws, namaTim);

        adrTeam tim = findTeam(t.firstTeam, namaTim);
        if (tim == nullptr) {
            cout << "  [!] Tim tidak ditemukan.\n";
        } else {
            cout << "  [+] Jumlah pemain di tim " << tim->name << " : " << countPlayers(tim) << " pemain.\n";
        }
    }
}

// I.S. Panitia akan memeriksa keanggotaan pemain berdasarkan ID.
// F.S. Tampilkan status pemain dan kembalikan jumlah tim (0 atau 1). Jika ID tidak ditemukan, tampilkan pesan dan kembalikan 0.
int countTeams(Tournament &t) {
    int idPemain;
    cout << "  ID pemain : ";
    cin >> idPemain;

    int jumlahTim = 0;
    adrTeam currTeam = t.firstTeam;
    string namaTimPemain = "";

    while (currTeam != nullptr) {
        adrPlayer currPlayer = currTeam->player;
        while (currPlayer != nullptr) {
            if (currPlayer->id == idPemain) {
                jumlahTim++;
                namaTimPemain = currTeam->name;
            }
            currPlayer = currPlayer->next;
        }
        currTeam = currTeam->next;
    }
    if (jumlahTim > 0) {
        cout << "  [+] Pemain tergabung dalam " << jumlahTim << " tim (" << namaTimPemain << ").\n";
    } else {
        adrPlayer freeP = t.freeList;
        bool foundInFree = false;
        while (freeP != nullptr && !foundInFree) {
            if (freeP->id == idPemain) {
                foundInFree = true;
                cout << "  [+] Pemain " << freeP->nickname << " terdaftar di freeList (0 tim).\n";
            } else {
                freeP = freeP->next;
            }
        }

        if (!foundInFree) {
            cout << "  [!] Pemain dengan ID " << idPemain << " tidak ditemukan.\n";
        }
    }

    return jumlahTim;
}
