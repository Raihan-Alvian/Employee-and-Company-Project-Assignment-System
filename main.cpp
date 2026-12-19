/*      CILOX CORPORATION       */

#include "MLL.h"

int main() {
    ListKaryawan L1;
    ListProyek L2;
    createListKaryawan(L1);
    createListProyek(L2);
    string idK, idP;

    Karyawan k1 = {"EMP01", "Asep_Tapioca", "CEO"};
    Karyawan k2 = {"EMP02", "Budi_Berbudi", "CFO"};
    Karyawan k3 = {"EMP03", "Rusdi_Racik", "CTO"};
    Karyawan k4 = {"EMP04", "Siti_Seledri", "COO"};

    insertFirstKaryawan(L1, allocateKaryawan(k1));
    insertFirstKaryawan(L1, allocateKaryawan(k2));
    insertFirstKaryawan(L1, allocateKaryawan(k3));
    insertFirstKaryawan(L1, allocateKaryawan(k4));

    Proyek p1 = {"PRJ01", "Ekspor_Bumbu_Kacang", "2026-12-20"};
    Proyek p2 = {"PRJ02", "Riset_Aci_Anti_Alot", "2027-01-15"};
    Proyek p3 = {"PRJ03", "IPO_Bursa_CILOX-CORPORATION", "2027-02-10"};
    Proyek p4 = {"PRJ04", "KTT_Bumbu_Kacang_G20", "2027-03-01"};
    Proyek p5 = {"PRJ05", "Database_Kasbon", "2027-04-05"};

    insertLastProyek(L2, allocateProyek(p1));
    insertLastProyek(L2, allocateProyek(p2));
    insertLastProyek(L2, allocateProyek(p3));
    insertLastProyek(L2, allocateProyek(p4));
    insertLastProyek(L2, allocateProyek(p5));

    addProyekToKaryawan(L1, L2, "EMP01", "PRJ01");
    addProyekToKaryawan(L1, L2, "EMP01", "PRJ02");
    addProyekToKaryawan(L1, L2, "EMP01", "PRJ03");
    addProyekToKaryawan(L1, L2, "EMP02", "PRJ02");
    addProyekToKaryawan(L1, L2, "EMP04", "PRJ04");
    addProyekToKaryawan(L1, L2, "EMP04", "PRJ05");


    int pilihan = -1;
    while (pilihan != 0) {

        cout << "\n=========================================\n";
        cout << "   SISTEM PENUGASAN KARYAWAN & PROYEK    \n";
        cout << "=========================================\n";
        cout << " 1. Tambah Karyawan\n";
        cout << " 2. Tambah Proyek\n";
        cout << " 3. Tugaskan Karyawan ke Proyek\n";
        cout << " 4. Hapus Relasi (Proyek dari Karyawan)\n";
        cout << " 5. Hapus Karyawan\n";
        cout << " 6. Hapus Proyek\n";
        cout << " 7. Tampilkan Semua Penugasan\n";
        cout << " 8. Tampilkan Daftar Karyawan\n";
        cout << " 9. Tampilkan Daftar Proyek\n";
        cout << "10. Cari Proyek dari 1 Karyawan\n";
        cout << "11. Cari Karyawan dari 1 Proyek\n";
        cout << "12. Update Karyawan\n";
        cout << "13. Update Proyek\n";
        cout << "14. Tampilkan Statistik\n";
        cout << " 0. Keluar\n";
        cout << "=========================================\n";
        cout << "Pilih menu: ";

        cin >> pilihan;

        if (pilihan == 1) {
            Karyawan k;
            cout << "ID Karyawan : ";
            cin >> k.id;
            if (searchKaryawan(L1, k.id) != nullptr) {
                cout << "ID Karyawan sudah terdaftar.\n";
            } else {
                cout << "Nama (tanpa spasi, gunakan _) : ";
                cin >> k.nama;
                cout << "Divisi                        : ";
                cin >> k.divisi;
                insertFirstKaryawan(L1, allocateKaryawan(k));
                cout << "Karyawan berhasil ditambahkan.\n";
            }
        } else if (pilihan == 2) {
            Proyek p;
            cout << "ID Proyek : "; cin >> p.id;
            if (searchProyek(L2, p.id) != nullptr) {
                cout << "ID Proyek sudah terdaftar.\n";
            } else {
                cout << "Nama Proyek (tanpa spasi, gunakan _) : ";
                cin >> p.nama;
                cout << "Deadline (YYYY-MM-DD)                : ";
                cin >> p.deadline;
                insertLastProyek(L2, allocateProyek(p));
                cout << "Proyek berhasil ditambahkan.\n";
            }
        } else if (pilihan == 3) {
            cout << "ID Karyawan : ";
            cin >> idK;
            cout << "ID Proyek   : ";
            cin >> idP;
            addProyekToKaryawan(L1, L2, idK, idP);
        } else if (pilihan == 4) {
            cout << "ID Karyawan : ";
            cin >> idK;
            cout << "ID Proyek   : ";
            cin >> idP;
            deleteProyekFromKaryawan(L1, idK, idP);
        } else if (pilihan == 5) {
            cout << "ID Karyawan : ";
            cin >> idK;
            deleteKaryawan(L1, idK);
        } else if (pilihan == 6) {
            cout << "ID Proyek : ";
            cin >> idP;
            deleteProyek(L1, L2, idP);
        } else if (pilihan == 7) {
            showAllData(L1);
        } else if (pilihan == 8) {
            showAllKaryawan(L1);
        } else if (pilihan == 9) {
            showAllProyek(L2);
        } else if (pilihan == 10) {
            cout << "ID Karyawan : ";
            cin >> idK;
            showProyekOfKaryawan(L1, idK);
        } else if (pilihan == 11) {
            cout << "ID Proyek : ";
            cin >> idP;
            showKaryawanOfProyek(L1, L2, idP);
        } else if (pilihan == 12) {
            cout << "ID Karyawan : ";
            cin >> idK;
            updateKaryawan(L1, idK);
        } else if (pilihan == 13) {
            cout << "ID Proyek : ";
            cin >> idP;
            updateProyek(L2, idP);
        } else if (pilihan == 14) {
            showStats(L1, L2);
        }else if (pilihan == 0) {
            cout << "\nProgram selesai.\n   Terimakasih     :) \n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
    return 0;
}
