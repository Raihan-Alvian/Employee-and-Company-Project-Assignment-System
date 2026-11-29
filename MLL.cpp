#include "MLL.h"

void createListKaryawan(ListKaryawan &L1) {
    L1.first = nullptr;
    L1.last = nullptr;
}

void createListProyek(ListProyek &L2) {
    L2.first = nullptr;
}

adrKaryawan allocateKaryawan(Karyawan x) {
    adrKaryawan P = new elmKaryawan;
    P->info = x;
    P->relasi.first = nullptr;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

adrProyek allocateProyek(Proyek x) {
    adrProyek Q = new elmProyek;
    Q->info = x;
    Q->next = nullptr;
    return Q;
}

adrRelasi allocateRelasi(adrProyek x) {
    adrRelasi R = new elmRelasi;
    R->proyek = x;
    R->next = nullptr;
    return R;
}

bool isEmptyKaryawan(ListKaryawan L1) {
    return L1.first == nullptr;
}

bool isEmptyProyek(ListProyek L2) {
    return L2.first == nullptr;
}

bool isEmptyRelasi(ListRelasi R) {
    return R.first == nullptr;
}

void insertFirstKaryawan(ListKaryawan &L1, adrKaryawan P) {
    if (L1.first == nullptr) {
        L1.first = P;
        L1.last = P;
    } else {
        P->next = L1.first;
        L1.first->prev = P;
        L1.first = P;
    }
}

adrKaryawan searchKaryawan(ListKaryawan L1, string idKaryawan) {
    adrKaryawan hasil = nullptr;
    if (!isEmptyKaryawan(L1)) {
        adrKaryawan P = L1.first;
        while (P != nullptr && hasil == nullptr) {
            if (P->info.id == idKaryawan) {
                hasil = P;
            } else {
                P = P->next;
            }
        }
    }
    return hasil;
}

void deleteKaryawan(ListKaryawan &L1, string idKaryawan) {
    adrKaryawan P = searchKaryawan(L1, idKaryawan);

    if (P == nullptr) {
        cout << "Karyawan tidak ditemukan.\n";
    } else {
        emptyListRelasi(P->relasi);

        if (P == L1.first && P == L1.last) {
            L1.first = nullptr;
            L1.last = nullptr;
        } else if (P == L1.first) {
            L1.first = P->next;
            L1.first->prev = nullptr;
        } else if (P == L1.last) {
            L1.last = P->prev;
            L1.last->next = nullptr;
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
        }

        P->next = nullptr;
        P->prev = nullptr;
        delete P;
        cout << "Karyawan beserta seluruh relasinya berhasil dihapus.\n";
    }
}

void showAllKaryawan(ListKaryawan L1) {
    if (L1.first == nullptr) {
        cout << "Data karyawan kosong.\n";
    } else {
        cout << "\n=== DAFTAR KARYAWAN ===\n";
        adrKaryawan P = L1.first;
        int no = 1;
        while (P != nullptr) {
            cout << no++ << ". [" << P->info.id << "] " << P->info.nama
                 << " | Divisi: " << P->info.divisi
                 << " | Proyek: " << countProyekOfKaryawan(P) << "\n";
            P = P->next;
        }
    }
}

void insertLastProyek(ListProyek &L2, adrProyek Q) {
    if (L2.first == nullptr) {
        L2.first = Q;
    } else {
        adrProyek curr = L2.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = Q;
    }
}

adrProyek searchProyek(ListProyek L2, string idProyek) {
    adrProyek hasil = nullptr;
    adrProyek Q = L2.first;
    while (Q != nullptr && hasil == nullptr) {
        if (Q->info.id == idProyek) {
            hasil = Q;
        } else {
            Q = Q->next;
        }
    }
    return hasil;
}

void deleteProyek(ListKaryawan &L1, ListProyek &L2, string idProyek) {
    adrProyek Q = L2.first;
    adrProyek prec = nullptr;

    while (Q != nullptr && Q->info.id != idProyek) {
        prec = Q;
        Q = Q->next;
    }

    if (Q == nullptr) {
        cout << "Proyek tidak ditemukan.\n";
    } else {
        adrKaryawan P = L1.first;
        while (P != nullptr) {
            deleteRelasiByProyek(P->relasi, idProyek);
            P = P->next;
        }

        if (Q == L2.first) {
            L2.first = Q->next;
        } else {
            prec->next = Q->next;
        }

        Q->next = nullptr;
        delete Q;
        cout << "Proyek beserta seluruh penugasannya berhasil dihapus.\n";
    }
}

void showAllProyek(ListProyek L2) {
    if (L2.first == nullptr) {
        cout << "Data proyek kosong.\n";
    } else {
        cout << "\n=== DAFTAR PROYEK ===\n";
        adrProyek Q = L2.first;
        int no = 1;
        while (Q != nullptr) {
            cout << no++ << ". [" << Q->info.id << "] " << Q->info.nama
                 << " | Deadline: " << Q->info.deadline << "\n";
            Q = Q->next;
        }
    }
}

adrRelasi searchRelasi(ListRelasi LR, adrProyek Q) {
    adrRelasi hasil = nullptr;
    adrRelasi R = LR.first;
    while (R != nullptr && hasil == nullptr) {
        if (R->proyek == Q) {
            hasil = R;
        } else {
            R = R->next;
        }
    }
    return hasil;
}

void addProyekToKaryawan(ListKaryawan &L1, ListProyek L2, string idKaryawan, string idProyek) {
    adrKaryawan P = searchKaryawan(L1, idKaryawan);
    adrProyek Q = searchProyek(L2, idProyek);

    if (P == nullptr || Q == nullptr) {
        cout << "ID Karyawan atau ID Proyek tidak ditemukan.\n";
    } else if (searchRelasi(P->relasi, Q) != nullptr) {
        cout << "Relasi sudah ada.\n";
    } else {
        adrRelasi R = allocateRelasi(Q);
        if (P->relasi.first == nullptr) {
            P->relasi.first = R;
        } else {
            adrRelasi curr = P->relasi.first;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = R;
        }
        cout << "Berhasil menugaskan " << P->info.nama << " ke proyek "
             << Q->info.nama << ".\n";
    }
}

bool deleteRelasiByProyek(ListRelasi &LR, string idProyek) {
    adrRelasi R = LR.first;
    adrRelasi prec = nullptr;

    while (R != nullptr && R->proyek->info.id != idProyek) {
        prec = R;
        R = R->next;
    }

    bool berhasil = false;
    if (R != nullptr) {
        if (R == LR.first) {
            LR.first = R->next;
        } else {
            prec->next = R->next;
        }
        R->next = nullptr;
        delete R;
        berhasil = true;
    }
    return berhasil;
}

void deleteProyekFromKaryawan(ListKaryawan &L1, string idKaryawan, string idProyek) {
    adrKaryawan P = searchKaryawan(L1, idKaryawan);
    if (P == nullptr) {
        cout << "Karyawan tidak ditemukan.\n";
    } else if (deleteRelasiByProyek(P->relasi, idProyek)) {
        cout << "Penugasan berhasil dihapus.\n";
    } else {
        cout << "Karyawan tidak terdaftar pada proyek tersebut.\n";
    }
}

void emptyListRelasi(ListRelasi &LR) {
    while (LR.first != nullptr) {
        adrRelasi R = LR.first;
        LR.first = R->next;
        R->next = nullptr;
        delete R;
    }
}

void showAllData(ListKaryawan L1) {
    if (L1.first == nullptr) {
        cout << "Data penugasan kosong.\n";
    } else {
        cout << "\n=== DATA PENUGASAN KARYAWAN <-> PROYEK ===\n";
        adrKaryawan P = L1.first;
        while (P != nullptr) {
            cout << "[" << P->info.id << "] " << P->info.nama
                 << " (" << P->info.divisi << ")\n";

            adrRelasi R = P->relasi.first;
            if (R == nullptr) {
                cout << "   -> Belum ada proyek\n";
            } else {
                while (R != nullptr) {
                    cout << "   -> [" << R->proyek->info.id << "] "
                         << R->proyek->info.nama
                         << " (Deadline: " << R->proyek->info.deadline << ")\n";
                    R = R->next;
                }
            }
            P = P->next;
        }
    }
}

void showProyekOfKaryawan(ListKaryawan L1, string idKaryawan) {
    adrKaryawan P = searchKaryawan(L1, idKaryawan);
    if (P == nullptr) {
        cout << "Karyawan tidak ditemukan.\n";
    } else {
        cout << "\nProyek milik " << P->info.nama << ":\n";
        adrRelasi R = P->relasi.first;
        if (R == nullptr) {
            cout << "- Tidak ada proyek.\n";
        } else {
            while (R != nullptr) {
                cout << "- [" << R->proyek->info.id << "] "
                     << R->proyek->info.nama << "\n";
                R = R->next;
            }
        }
    }
}

void showKaryawanOfProyek(ListKaryawan L1, ListProyek L2, string idProyek) {
    adrProyek Q = searchProyek(L2, idProyek);
    if (Q == nullptr) {
        cout << "Proyek tidak ditemukan.\n";
    } else {
        cout << "\nKaryawan pada proyek " << Q->info.nama << ":\n";
        adrKaryawan P = L1.first;
        bool ada = false;

        while (P != nullptr) {
            if (searchRelasi(P->relasi, Q) != nullptr) {
                cout << "- [" << P->info.id << "] " << P->info.nama << "\n";
                ada = true;
            }
            P = P->next;
        }

        if (!ada) {
            cout << "- Belum ada karyawan.\n";
        }
    }
}

int countProyekOfKaryawan(adrKaryawan P) {
    int total = 0;
    adrRelasi R = P->relasi.first;
    while (R != nullptr) {
        total++;
        R = R->next;
    }
    return total;
}

void updateKaryawan(ListKaryawan &L1, string idKaryawan) {
    adrKaryawan p = nullptr;
    if (!isEmptyKaryawan(L1)){
        p = searchKaryawan(L1, idKaryawan);
        if (p != nullptr) {
            cout << "update nama: ";
            cin >> p->info.nama;
            cout << "update divisi: ";
            cin >> p->info.divisi;
        }else {
            cout << "tidak ditemukan\n";
        }
    }else{
        cout << "kosong\n";
    }
}

void updateProyek(ListProyek &L2, string idProyek) {
    adrProyek p = nullptr;
}
