#include "MLL.h"

// IS : List L1 belum terdefinisi.
// FS : List L1 terdefinisi kosong (first = last = nullptr).
void createListKaryawan(ListKaryawan &L1) {
    L1.first = nullptr;
    L1.last = nullptr;
}

// IS : List L2 belum terdefinisi.
// FS : List L2 terdefinisi kosong (first = nullptr).
void createListProyek(ListProyek &L2) {
    L2.first = nullptr;
}

// IS : Data karyawan x terdefinisi.
// FS : Mengembalikan alamat elemen karyawan baru berisi x, dengan next, prev, dan list relasi bernilai nullptr.
adrKaryawan allocateKaryawan(Karyawan x) {
    adrKaryawan P = new elmKaryawan;
    P->info = x;
    P->relasi.first = nullptr;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

// IS : Data proyek x terdefinisi.
// FS : Mengembalikan alamat elemen proyek baru berisi x, dengan next bernilai nullptr.
adrProyek allocateProyek(Proyek x) {
    adrProyek Q = new elmProyek;
    Q->info = x;
    Q->next = nullptr;
    return Q;
}

// IS : Alamat proyek Q terdefinisi.
// FS : Mengembalikan alamat elemen relasi baru yang menunjuk ke proyek Q, dengan next bernilai nullptr.
adrRelasi allocateRelasi(adrProyek x) {
    adrRelasi R = new elmRelasi;
    R->proyek = x;
    R->next = nullptr;
    return R;
}

// IS : List L1 terdefinisi.
// FS : Mengembalikan true jika L1 kosong, false jika tidak.
bool isEmptyKaryawan(ListKaryawan L1) {
    return L1.first == nullptr;
}

// IS : List L2 terdefinisi.
// FS : Mengembalikan true jika L2 kosong, false jika tidak.
bool isEmptyProyek(ListProyek L2) {
    return L2.first == nullptr;
}

// IS : List relasi LR terdefinisi.
// FS : Mengembalikan true jika LR kosong, false jika tidak.
bool isEmptyRelasi(ListRelasi LR) {
    return LR.first == nullptr;
}

// IS : List L1 terdefinisi (mungkin kosong), P adalah elemen karyawan baru.
// FS : P menjadi elemen pertama L1; jika L1 sebelumnya kosong, P juga menjadi elemen terakhir.
void insertFirstKaryawan(ListKaryawan &L1, adrKaryawan P) {
    if (isEmptyKaryawan(L1)) {
        L1.first = P;
        L1.last = P;
    } else {
        P->next = L1.first;
        L1.first->prev = P;
        L1.first = P;
    }
}

// IS : List L1 terdefinisi (mungkin kosong), idKaryawan terdefinisi.
// FS : Mengembalikan alamat karyawan dengan id = idKaryawan, atau nullptr jika tidak ditemukan.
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

// IS : List L1 terdefinisi (mungkin kosong), idKaryawan terdefinisi.
// FS : Karyawan dengan id = idKaryawan beserta seluruh relasinya terlepas dari L1;
//      jika tidak ditemukan, L1 tetap dan tampil pesan "Karyawan tidak ditemukan".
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
        cout << "Karyawan beserta seluruh relasinya berhasil dihapus.\n";
    }
}

// IS : List L1 terdefinisi (mungkin kosong).
// FS : Seluruh data karyawan beserta jumlah proyeknya tampil di layar; jika kosong tampil pesan data kosong.
void showAllKaryawan(ListKaryawan L1) {
    if (isEmptyKaryawan(L1)) {
        cout << "Data karyawan kosong.\n";
    } else {
        cout << "\n=== DAFTAR KARYAWAN ===\n";
        adrKaryawan P = L1.first;
        int no = 1;
        while (P != nullptr) {
            cout << no++ << ". [" << P->info.id << "] " << P->info.nama << " | Divisi: " << P->info.divisi << " | Proyek: " << countProyekOfKaryawan(P) << "\n";
            P = P->next;
        }
    }
}

// IS : List L2 terdefinisi (mungkin kosong), Q adalah elemen proyek baru.
// FS : Q menjadi elemen terakhir L2.
void insertLastProyek(ListProyek &L2, adrProyek Q) {
    if (isEmptyProyek(L2)) {
        L2.first = Q;
    } else {
        adrProyek prec = L2.first;
        while (prec->next != nullptr) {
            prec = prec->next;
        }
        prec->next = Q;
    }
}

// IS : List L2 terdefinisi (mungkin kosong), idProyek terdefinisi.
// FS : Mengembalikan alamat proyek dengan id = idProyek, atau nullptr jika tidak ditemukan.
adrProyek searchProyek(ListProyek L2, string idProyek) {
    adrProyek hasil = nullptr;
    if (!isEmptyProyek(L2)) {
        adrProyek Q = L2.first;
        while (Q != nullptr && hasil == nullptr) {
            if (Q->info.id == idProyek) {
                hasil = Q;
            } else {
                Q = Q->next;
            }
        }
    }
    return hasil;
}

// IS : List L1 dan L2 terdefinisi (mungkin kosong), idProyek terdefinisi.
// FS : Proyek dengan id = idProyek terlepas dari L2 dan seluruh relasi ke proyek tersebut terhapus dari
//      setiap karyawan di L1; jika tidak ditemukan, L1 dan L2 tetap dan tampil pesan "Proyek tidak ditemukan".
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
        cout << "Proyek beserta seluruh penugasannya berhasil dihapus.\n";
    }
}

// IS : List L2 terdefinisi (mungkin kosong).
// FS : Seluruh data proyek tampil di layar; jika kosong tampil pesan data kosong.
void showAllProyek(ListProyek L2) {
    if (isEmptyProyek(L2)) {
        cout << "Data proyek kosong.\n";
    } else {
        cout << "\n=== DAFTAR PROYEK ===\n";
        adrProyek Q = L2.first;
        int no = 1;
        while (Q != nullptr) {
            cout << no++ << ". [" << Q->info.id << "] " << Q->info.nama << " | Deadline: " << Q->info.deadline << "\n";
            Q = Q->next;
        }
    }
}

// IS : List relasi LR terdefinisi (mungkin kosong), alamat proyek Q terdefinisi.
// FS : Mengembalikan alamat relasi yang menunjuk ke Q, atau nullptr jika tidak ditemukan.
adrRelasi searchRelasi(ListRelasi LR, adrProyek Q) {
    adrRelasi hasil = nullptr;
    if (!isEmptyRelasi(LR)) {
        adrRelasi R = LR.first;
        while (R != nullptr && hasil == nullptr) {
            if (R->proyek == Q) {
                hasil = R;
            } else {
                R = R->next;
            }
        }
    }
    return hasil;
}

// IS : List L1 dan L2 terdefinisi, idKaryawan dan idProyek terdefinisi.
// FS : Relasi ke proyek idProyek ditambahkan di akhir list relasi karyawan idKaryawan; jika karyawan/proyek
//      tidak ditemukan atau relasi sudah ada, L1 tetap dan tampil pesan yang sesuai.
void addProyekToKaryawan(ListKaryawan &L1, ListProyek L2, string idKaryawan, string idProyek) {
    adrKaryawan P = searchKaryawan(L1, idKaryawan);
    adrProyek Q = searchProyek(L2, idProyek);

    if (P == nullptr || Q == nullptr) {
        cout << "ID Karyawan atau ID Proyek tidak ditemukan.\n";
    } else if (searchRelasi(P->relasi, Q) != nullptr) {
        cout << "Relasi sudah ada.\n";
    } else {
        adrRelasi R = allocateRelasi(Q);
        if (isEmptyRelasi(P->relasi)) {
            P->relasi.first = R;
        } else {
            adrRelasi prec = P->relasi.first;
            while (prec->next != nullptr) {
                prec = prec->next;
            }
            prec->next = R;
        }
        cout << "Berhasil menugaskan " << P->info.nama << " ke proyek " << Q->info.nama << ".\n";
    }
}

// IS : List relasi LR terdefinisi (mungkin kosong), idProyek terdefinisi.
// FS : Relasi ke proyek idProyek terhapus dari LR dan mengembalikan true; jika tidak ditemukan,
//      LR tetap dan mengembalikan false.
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
        berhasil = true;
    }
    return berhasil;
}

// IS : List L1 terdefinisi, idKaryawan dan idProyek terdefinisi.
// FS : Relasi proyek idProyek terhapus dari list relasi karyawan idKaryawan; jika karyawan atau relasi
//      tidak ditemukan, L1 tetap dan tampil pesan yang sesuai.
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

// IS : List relasi LR terdefinisi (mungkin kosong).
// FS : Seluruh elemen relasi terlepas dari LR sehingga LR kosong.
void emptyListRelasi(ListRelasi &LR) {
    while (!isEmptyRelasi(LR)) {
        adrRelasi R = LR.first;
        LR.first = R->next;
        R->next = nullptr;
    }
}


// IS : List L1 terdefinisi (mungkin kosong).
// FS : Setiap karyawan beserta daftar proyeknya tampil di layar; jika kosong tampil pesan data kosong.
void showAllData(ListKaryawan L1) {
    if (isEmptyKaryawan(L1)) {
        cout << "Data penugasan kosong.\n";
    } else {
        cout << "\n=== DATA PENUGASAN KARYAWAN <-> PROYEK ===\n";
        adrKaryawan P = L1.first;
        while (P != nullptr) {
            cout << "[" << P->info.id << "] " << P->info.nama << " (" << P->info.divisi << ")\n";
            adrRelasi R = P->relasi.first;
            if (isEmptyRelasi(P->relasi)) {
                cout << "   -> Belum ada proyek\n";
            } else {
                while (R != nullptr) {
                    cout << "   -> [" << R->proyek->info.id << "] " << R->proyek->info.nama << " (Deadline: " << R->proyek->info.deadline << ")\n";
                    R = R->next;
                }
            }
            P = P->next;
        }
    }
}

// IS : List L1 terdefinisi, idKaryawan terdefinisi.
// FS : Daftar proyek milik karyawan idKaryawan tampil di layar; jika tidak ditemukan tampil pesan.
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
                cout << "- [" << R->proyek->info.id << "] " << R->proyek->info.nama << "\n";
                R = R->next;
            }
        }
    }
}

// IS : List L1 dan L2 terdefinisi, idProyek terdefinisi.
// FS : Daftar karyawan yang ditugaskan pada proyek idProyek tampil di layar; jika tidak ditemukan tampil pesan.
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

// IS : List L1 terdefinisi, idKaryawan terdefinisi.
// FS : Nama dan/atau divisi karyawan idKaryawan diperbarui sesuai input (input 'X' membatalkan field itu);
//      jika L1 kosong atau karyawan tidak ditemukan, L1 tetap dan tampil pesan.
void updateKaryawan(ListKaryawan &L1, string idKaryawan) {
    if (isEmptyKaryawan(L1)) {
        cout << "Data karyawan kosong.\n";
    } else {
        adrKaryawan P = searchKaryawan(L1, idKaryawan);
        string nama, divisi;
        int batal = 0;
        if (P == nullptr) {
            cout << "Karyawan tidak ditemukan.\n";
        } else {
            cout << "Nama baru ('X' untuk batalkan)     : ";
            cin >> nama;
            if (nama == "X" || nama == "x") {
                cout << "Update nama dibatalkan\n";
                batal++;
            } else {
                P->info.nama = nama;
            }
            cout << "Divisi baru ('X' untuk batalkan)   : ";
            cin >> divisi;
            if (divisi == "X" || divisi == "x") {
                cout << "Update divisi dibatalkan\n";
                batal++;
            } else {
                P->info.divisi = divisi;
            }
            if (batal == 2) {
                cout << "\nData Karyawan BATAL diperbarui.\n";
            } else {
                cout << "\nData Karyawan BERHASIL diperbarui.\n";
            }
        }
    }
}

// IS : List L2 terdefinisi, idProyek terdefinisi.
// FS : Nama dan/atau deadline proyek idProyek diperbarui sesuai input (input 'X' membatalkan field itu);
//      jika L2 kosong atau proyek tidak ditemukan, L2 tetap dan tampil pesan.
void updateProyek(ListProyek &L2, string idProyek) {
    if (isEmptyProyek(L2)) {
        cout << "Data proyek kosong.\n";
    } else {
        adrProyek Q = searchProyek(L2, idProyek);
        string nama, deadline;
        int batal = 0;
        if (Q == nullptr) {
            cout << "Proyek tidak ditemukan.\n";
        } else {
            cout << "Nama baru ('X' untuk batalkan)     : ";
            cin >> nama;
            if (nama == "X" || nama == "x") {
                cout << "Update nama dibatalkan\n";
                batal++;
            } else {
                Q->info.nama = nama;
            }
            cout << "Deadline baru (YYYY-MM-DD)         : ";
            cin >> deadline;
            if (deadline == "X" || deadline == "x") {
                cout << "Update deadline dibatalkan\n";
                batal++;
            } else {
                Q->info.deadline = deadline;
            }
            if (batal == 2) {
                cout << "\nData Proyek BATAL diperbarui.\n";
            } else {
                cout << "\nData Proyek BERHASIL diperbarui.\n";
            }
        }
    }
}

// IS : Alamat karyawan P terdefinisi (tidak nullptr).
// FS : Mengembalikan jumlah proyek (elemen relasi) milik karyawan P.
int countProyekOfKaryawan(adrKaryawan P) {
    int total = 0;
    adrRelasi R = P->relasi.first;
    while (R != nullptr) {
        total++;
        R = R->next;
    }
    return total;
}

// IS : List L1 dan L2 terdefinisi (mungkin kosong).
// FS : Statistik (total karyawan, proyek, penugasan, deadline terdekat, karyawan tersibuk dan tergabut)
//      tampil di layar; BST sementara yang dibangun sudah dikosongkan kembali.
void showStats(ListKaryawan L1, ListProyek L2) {
    int totalKaryawan = 0, totalProyek = 0, totalPenugasan = 0;
    adrKaryawan sibuk = nullptr, gabut = nullptr;
    int maks = 0, mini = 0;

    adrKaryawan P = L1.first;
    while (P != nullptr) {
        int n = countProyekOfKaryawan(P);
        totalKaryawan++;
        totalPenugasan = totalPenugasan + n;
        if (sibuk == nullptr || n > maks) {
            sibuk = P;
            maks = n;
        }
        if (gabut == nullptr || n < mini) {
            gabut = P;
            mini = n;
        }
        P = P->next;
    }

    adrProyek Q = L2.first;
    while (Q != nullptr) {
        totalProyek++;
        Q = Q->next;
    }

    // BST dibangun ulang tiap kali agar selalu sinkron dengan ListProyek
    adrBST root = bstDeadline(L2);
    adrBST terdekat = minBST(root);

    cout << "\n=== STATISTIK ===\n";
    cout << "Total karyawan    : " << totalKaryawan << "\n";
    cout << "Total proyek      : " << totalProyek << "\n";
    cout << "Total penugasan   : " << totalPenugasan << "\n";

    if (terdekat == nullptr) {
        cout << "Deadline terdekat : -\n";
    } else {
        cout << "Deadline terdekat : [" << terdekat->proyek->info.id << "] " << terdekat->proyek->info.nama << " (" << terdekat->proyek->info.deadline << ")\n";
    }

    if (sibuk == nullptr) {
        cout << "Karyawan tersibuk : -\n";
        cout << "Karyawan tergabut : -\n";
    } else {
        cout << "Karyawan tersibuk : [" << sibuk->info.id << "] " << sibuk->info.nama << " (" << maks << " proyek)\n";
        cout << "Karyawan tergabut : [" << gabut->info.id << "] " << gabut->info.nama << " (" << mini << " proyek)\n";
    }

    deleteBST(root);
}

// BST

// IS : Alamat proyek Q terdefinisi.
// FS : Mengembalikan alamat node BST baru yang menunjuk ke Q, dengan left dan right bernilai nullptr.
adrBST allocateBST(adrProyek Q) {
    adrBST N = new nodeBST;
    N->proyek = Q;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}

// IS : BST root terdefinisi (mungkin kosong), N adalah node BST baru.
// FS : N tersisip pada posisi yang sesuai berdasarkan deadline (lebih kecil ke kiri, selainnya ke kanan).
void insertBST(adrBST &root, adrBST N) {
    if (root == nullptr) {
        root = N;
    } else if (N->proyek->info.deadline < root->proyek->info.deadline) {
        insertBST(root->left, N);
    } else {
        insertBST(root->right, N);
    }
}

// IS : List L2 terdefinisi (mungkin kosong).
// FS : Mengembalikan root BST berisi seluruh proyek L2 yang terurut berdasarkan deadline, atau nullptr jika L2 kosong.
adrBST bstDeadline(ListProyek L2) {
    adrBST root = nullptr;
    adrProyek Q = L2.first;
    while (Q != nullptr) {
        insertBST(root, allocateBST(Q));
        Q = Q->next;
    }
    return root;
}

// IS : BST root terdefinisi (mungkin kosong).
// FS : Mengembalikan node dengan deadline terkecil (paling kiri), atau nullptr jika BST kosong.
adrBST minBST(adrBST root) {
    if (root != nullptr) {
        while (root->left != nullptr) {
            root = root->left;
        }
    }
    return root;
}

// IS : BST root terdefinisi (mungkin kosong).
// FS : Seluruh node BST terlepas dan root bernilai nullptr.
void deleteBST(adrBST &root) {
    if (root != nullptr) {
        deleteBST(root->left);
        deleteBST(root->right);
        root = nullptr;
    }
}
