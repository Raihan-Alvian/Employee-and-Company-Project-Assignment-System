#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
using namespace std;

struct Karyawan {
    string id;
    string nama;
    string divisi;
};

struct Proyek {
    string id;
    string nama;
    string deadline;
};

typedef struct elmKaryawan *adrKaryawan;
typedef struct elmProyek *adrProyek;
typedef struct elmRelasi *adrRelasi;

struct elmProyek {
    Proyek info;
    adrProyek next;
};

struct ListProyek {
    adrProyek first;
};

struct elmRelasi {
    adrProyek proyek;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

struct elmKaryawan {
    Karyawan info;
    ListRelasi relasi;
    adrKaryawan next;
    adrKaryawan prev;
};

struct ListKaryawan {
    adrKaryawan first;
    adrKaryawan last;
};

// BST proyek berdasarkan deadline
typedef struct nodeBST *adrBST;

struct nodeBST {
    adrProyek proyek;
    adrBST left;
    adrBST right;
};

void createListKaryawan(ListKaryawan &L1);
void createListProyek(ListProyek &L2);
adrKaryawan allocateKaryawan(Karyawan x);
adrProyek allocateProyek(Proyek x);
adrRelasi allocateRelasi(adrProyek Q);

void insertFirstKaryawan(ListKaryawan &L1, adrKaryawan P);
adrKaryawan searchKaryawan(ListKaryawan L1, string idKaryawan);
void deleteKaryawan(ListKaryawan &L1, string idKaryawan);
void showAllKaryawan(ListKaryawan L1);

void insertLastProyek(ListProyek &L2, adrProyek Q);
adrProyek searchProyek(ListProyek L2, string idProyek);
void deleteProyek(ListKaryawan &L1, ListProyek &L2, string idProyek);
void showAllProyek(ListProyek L2);

adrRelasi searchRelasi(ListRelasi LR, adrProyek Q);
void addProyekToKaryawan(ListKaryawan &L1, ListProyek L2, string idKaryawan, string idProyek);
void deleteProyekFromKaryawan(ListKaryawan &L1, string idKaryawan, string idProyek);
bool deleteRelasiByProyek(ListRelasi &LR, string idProyek);
void emptyListRelasi(ListRelasi &LR);

void showAllData(ListKaryawan L1);
void showProyekOfKaryawan(ListKaryawan L1, string idKaryawan);
void showKaryawanOfProyek(ListKaryawan L1, ListProyek L2, string idProyek);

void updateKaryawan(ListKaryawan &L1, string idKaryawan);
void updateProyek(ListProyek &L2, string idProyek);

bool isEmptyKaryawan(ListKaryawan L1);
bool isEmptyProyek(ListProyek L2);
bool isEmptyRelasi(ListRelasi LR);
int countProyekOfKaryawan(adrKaryawan P);
void showStats(ListKaryawan L1, ListProyek L2);

adrBST allocateBST(adrProyek Q);
void insertBST(adrBST &root, adrBST N);
adrBST bstDeadline(ListProyek L2);
adrBST minBST(adrBST root);
void deleteBST(adrBST &root);

#endif // MLL_H_INCLUDED
