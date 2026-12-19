# Employee and Company Project Assignment System

Tugas Besar mata kuliah Struktur Data (BS1IF-49-REG04). Program konsol C++ untuk mengelola penugasan karyawan ke proyek perusahaan (studi kasus: *CILOX Corporation*).

## Struktur Data

Program memakai **Multi Linked List (MLL)** dengan relasi many-to-many, ditambah **Binary Search Tree (BST)** untuk statistik deadline.

| Struktur | Jenis | Isi |
|---|---|---|
| `ListKaryawan` | Double linked list (`first`, `last`) | `Karyawan` { id, nama, divisi } |
| `ListProyek` | Single linked list | `Proyek` { id, nama, deadline } |
| `ListRelasi` | Single linked list, ada di tiap karyawan | pointer ke elemen proyek |
| `nodeBST` | Binary Search Tree | pointer ke proyek, diurutkan berdasarkan deadline |

```
ListKaryawan                         ListProyek
[EMP04] <-> [EMP03] <-> ...          [PRJ01] -> [PRJ02] -> ...
   |                                    ^          ^
   relasi -> [*] -> [*] ----------------+----------+
```

BST dibangun ulang dari `ListProyek` setiap kali menu statistik dibuka, sehingga selalu sinkron, lalu dikosongkan lagi setelah dipakai.

## Fitur (Menu)

| No | Menu |
|---|---|
| 1 | Tambah Karyawan |
| 2 | Tambah Proyek |
| 3 | Tugaskan Karyawan ke Proyek |
| 4 | Hapus Relasi (Proyek dari Karyawan) |
| 5 | Hapus Karyawan |
| 6 | Hapus Proyek (relasinya ikut terhapus) |
| 7 | Tampilkan Semua Penugasan |
| 8 | Tampilkan Daftar Karyawan |
| 9 | Tampilkan Daftar Proyek |
| 10 | Cari Proyek dari 1 Karyawan |
| 11 | Cari Karyawan dari 1 Proyek |
| 12 | Update Karyawan |
| 13 | Update Proyek |
| 14 | Tampilkan Statistik (total data, deadline terdekat via BST, karyawan tersibuk & tergabut) |
| 0 | Keluar |

Program sudah berisi data awal 4 karyawan dan 5 proyek beserta beberapa penugasan.

## Struktur File

| File | Keterangan |
|---|---|
| `MLL.h` | Definisi struct dan deklarasi fungsi |
| `MLL.cpp` | Implementasi fungsi MLL dan BST |
| `main.cpp` | Data awal dan menu utama |
| `TubesSTD.cbp` | Project file Code::Blocks |

## Cara Menjalankan

**Code::Blocks:** buka `TubesSTD.cbp`, lalu *Build and Run* (F9).

**Terminal (g++):**

```bash
g++ main.cpp MLL.cpp -o tubes
./tubes
```

## Catatan Input

- Nama dan nama proyek **tidak boleh mengandung spasi**, gunakan `_` (contoh: `Asep_Tapioca`).
- Deadline ditulis dengan format `YYYY-MM-DD` agar urutan di BST benar (dibandingkan sebagai string).
- ID karyawan dan ID proyek harus unik.
