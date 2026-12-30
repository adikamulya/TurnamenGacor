#include "TurnamenGacor.h"

// I.S. Tim terdaftar. Posisi 0 menandai mode tanpa bonus.
// F.S. Periksa urutan match dan cegah hasil ganda untuk tim yang sama.
bool validResult(adrTeam teams, adrTeam tim, int match, int posisi) {
    adrTeam p;
    bool valid;
    int jumlahTim = 0;

    valid = true;
    p = teams;

    if (tim == nullptr){
        valid = false;
    } else if (match < 1){
        valid = false;
    } else if (match != tim->lastMatch + 1){
        valid = false;
    } else if (posisi < 0){
        valid = false;
    }

    while (p != nullptr && valid){
        if (p->lastMatch < match - 1){
            valid = false;
        } else if (p->lastMatch == match && p->lastPosition == posisi && posisi != 0){
            valid = false;
        } else if (p->lastMatch > 0 && p->lastPosition != 0 && posisi == 0){
            valid = false;
        } else if (p->lastMatch > 0 && p->lastPosition == 0 && posisi != 0){
            valid = false;
        }
        jumlahTim++;
        p = p->next;
    }
    if (posisi > jumlahTim){
        valid = false;
    }
    return valid;
}

// I.S. Panitia menyiapkan hasil satu tim dalam satu match.
// F.S. Jika valid, catat 1 poin per kill pada pemain dan perbarui lastMatch.
void updatePoint(Tournament &t) {
    string tim;
    adrPlayer q;
    adrTeam p;
    int match, position;
    int point, bonusPlacement, jumlahMain = 0;

    cout << "Nama Tim: ";
    cin >> tim;
    p = findTeam(t.firstTeam, tim);
    if (p != nullptr){
        cout << "Nomor Match: ";
        cin >> match;
        cout << "Placement: ";
        cin >> position;
        if (validResult(t.firstTeam, p, match, position)){
            q = p->player;
            while (q != nullptr){
                cout << q->id << endl;
                cout << q->nickname << endl;
                cout << q->role << endl;
                cout << "Masukkan Kill match ini (-1 jika tidak main): ";
                cin >> point;
                while (point < -1 || (jumlahMain >= 4 && point != -1)){
                    if (jumlahMain >= 4){
                        cout << "Maksimal 4 pemain yang bermain." << endl;
                    } else {
                        cout << "Point Invalid" << endl;
                    }
                cout << "Masukkan Kill match ini (-1 jika tidak main): ";
                cin >> point;
}
                if (point != -1){
                   q->points = q->points + point;
                   jumlahMain++;
                }
                q = q->next;
            }
            if (position == 1){
                bonusPlacement = 10;
            } else if (position == 2){
                bonusPlacement = 6;
            } else if (position == 3){
                bonusPlacement = 5;
            } else if (position == 4){
                bonusPlacement = 4;
            } else if (position == 5){
                bonusPlacement = 3;
            } else if (position == 6){
                bonusPlacement = 2;
            } else if (position == 7 || position == 8){
                bonusPlacement = 1;
            } else {
                bonusPlacement = 0;
            }
            p->placementPoint = p->placementPoint + bonusPlacement;
            p->lastMatch = match;
            p->lastPosition = position;

            cout << "Hasil pertandingan berhasil disimpan." << endl;
        } else{
            cout << "Match atau placement invalid." << endl;
        }
    } else {
        cout << "Tim tidak ditemukan.";
    }
}

// I.S. Setiap pemain berada di satu list.
// F.S. Tampilkan pemain dari total kill tertinggi tanpa mengubah link.
void leaderboard(Tournament &t) {
    adrTeam p;
    adrPlayer q, ranking[96], temp;
    int n = 0, i , j, maxIdx, peringkat;
    peringkat = 1;

    p = t.firstTeam;
    cout << "NO  Nickname  Kill" << endl;
    while (p != nullptr){
        q = p->player;
        while (q != nullptr){
            ranking[n] = q;
            n++;
            q = q->next;
        }
        p = p->next;
    }

    for (i = 0; i < n-1; i++){
        maxIdx = i;

        for (j = i + 1; j < n; j++){
            if (ranking[j]->points > ranking[maxIdx]->points){
                maxIdx = j;
            }
        }
        temp = ranking[i];
        ranking[i] = ranking[maxIdx];
        ranking[maxIdx] = temp;
    }
    for (i = 0; i < n; i++){
        if (i > 0 && ranking[i]->points != ranking[i-1]->points){
            peringkat = i + 1;
        }
        cout << peringkat << "   ";
        cout << ranking[i]->nickname << "  ";
        cout << ranking [i]->points << endl;
    }
}

// I.S. Maksimal 16 tim terdaftar. Keanggotaan tetap selama pertandingan.
// F.S. Urutkan tim berdasarkan jumlah points anggota ditambah placementPoint.
void teamStanding(adrTeam teams) {
    adrTeam p, ranking[16], temp;
    adrPlayer q;
    int total[16];
    int n = 0, i, j, maxIdx, peringkat;
    int tempPoint;
    peringkat = 1;

    p = teams;
    while(p != nullptr){
        ranking[n] = p;
        total[n] = p->placementPoint;
        q = p->player;
        while (q != nullptr){
            total[n] = total[n] + q->points;
            q = q->next;
        }
        n++;
        p = p->next;
    }

    for (i = 0; i < n-1; i++){
        maxIdx = i;

        for (j = i + 1; j < n; j++){
            if (total[j] > total[maxIdx]){
                maxIdx = j;
            }
        }
        temp = ranking[i];
        ranking[i] = ranking[maxIdx];
        ranking[maxIdx] = temp;

        tempPoint = total[i];
        total[i] = total[maxIdx];
        total[maxIdx] = tempPoint;
    }

    cout << "NO  Tim  Kampus  Placement Point  Kill  Total" << endl;
    for (i = 0; i < n; i++){
        if (i > 0 && total[i] != total[i-1]){
            peringkat = i + 1;
        }
        cout << peringkat << "  ";
        cout << ranking[i]->name << "  ";
        cout << ranking[i]->kampus << "  ";
        cout << ranking[i]->placementPoint << "  ";
        cout << total[i] - ranking[i]->placementPoint << "  ";
        cout << total[i] << endl;
    }
}

// I.S. Panitia memilih aksi untuk satu tim.
// F.S. Jika ada, tim akan dilepas.
void disqualifyTeam(Tournament &t) {
    string tim;
    adrTeam p, prev;
    prev = nullptr;

    cout << "Masukkan tim yang ingin dihapus: ";
    cin >> tim;

    p = t.firstTeam;
    while(p != nullptr && p->name != tim){
        prev = p;
        p = p->next;
    }

    if (p != nullptr){
        if (p == t.firstTeam){
            deleteFirstTeam(t.firstTeam, p);
            cout << p->name << (" Telah di diskualifikasi") << endl;
        } else if (p->next == nullptr){
            deleteLastTeam(t.firstTeam, p);
            cout << p->name << (" Telah di diskualifikasi") << endl;
        } else {
            deleteAfterTeam(prev, p);
            cout << p->name << (" Telah di diskualifikasi") << endl;
        }
    }
}
