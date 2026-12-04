
#include "fakultas.h"
#include <iostream>
#include <iomanip>
#include <new>
using namespace std;

// ==============================
// INISIALISASI
// ==============================

void createList(ListParent &L) {
    L.first = nullptr;
}

bool isEmpty(ListParent L) {
    return L.first == nullptr;
}

// ==============================
// OPERASI PARENT
// ==============================

void insertJurusan(ListParent &L, string jurusan) {
    adrParent P = nullptr;
    findJurusan(L, jurusan, P);

    if (jurusan == "") {
        cout << "Nama jurusan tidak boleh kosong!" << endl;
    } else if (P != nullptr) {
        cout << "Jurusan sudah ada!" << endl;
    } else {
        P = new (nothrow) Parent;

        if (P == nullptr) {
            cout << "Memori tidak mencukupi!" << endl;
        } else {
            P->namaJurusan = jurusan;
            P->next = nullptr;
            P->firstChild = nullptr;

            if (isEmpty(L)) {
                L.first = P;
            } else {
                adrParent Q = L.first;

                while (Q->next != nullptr) {
                    Q = Q->next;
                }

                Q->next = P;
            }

            cout << "Jurusan berhasil ditambahkan!" << endl;
        }
    }
}

void deleteJurusan(ListParent &L, string jurusan) {
    adrParent P = nullptr;
    findJurusan(L, jurusan, P);

    if (P == nullptr) {
        cout << "Jurusan tidak ditemukan!" << endl;
    } else {
        if (P == L.first) {
            L.first = P->next;
        } else {
            adrParent Q = L.first;

            while (Q->next != P) {
                Q = Q->next;
            }

            Q->next = P->next;
        }

        // Hapus seluruh Child milik Parent
        adrChild C = P->firstChild;

        while (C != nullptr) {
            adrChild tempChild = C;
            C = C->next;
            delete tempChild;
        }

        adrParent tempParent = P;
        delete tempParent;

        cout << "Jurusan berhasil dihapus!" << endl;
    }
}

void findJurusan(ListParent L, string jurusan, adrParent &P) {
    P = L.first;

    while (P != nullptr && P->namaJurusan != jurusan) {
        P = P->next;
    }
}

void showJurusan(ListParent L) {
    if (isEmpty(L)) {
        cout << "Belum ada data jurusan." << endl;
    } else {
        adrParent P = L.first;
        int i = 1;

        cout << "\n=== DAFTAR JURUSAN ===" << endl;

        while (P != nullptr) {
            cout << i << ". " << P->namaJurusan << endl;
            P = P->next;
            i++;
        }
    }
}

// ==============================
// OPERASI CHILD
// ==============================

void insertMatkul(ListParent &L, string jurusan, string matkul) {
    adrParent P = nullptr;
    findJurusan(L, jurusan, P);

    if (P == nullptr) {
        cout << "Jurusan tidak ditemukan!" << endl;
    } else if (matkul == "") {
        cout << "Nama mata kuliah tidak boleh kosong!" << endl;
    } else {
        adrChild C = nullptr;
        findMatkul(P, matkul, C);

        if (C != nullptr) {
            cout << "Mata kuliah sudah terdaftar di jurusan tersebut!" << endl;
        } else {
            C = new (nothrow) Child;

            if (C == nullptr) {
                cout << "Memori tidak mencukupi!" << endl;
            } else {
                C->namaMatkul = matkul;
                C->next = nullptr;

                if (P->firstChild == nullptr) {
                    P->firstChild = C;
                } else {
                    adrChild Q = P->firstChild;

                    while (Q->next != nullptr) {
                        Q = Q->next;
                    }

                    Q->next = C;
                }

                cout << "Mata kuliah berhasil ditambahkan!" << endl;
            }
        }
    }
}

void deleteMatkul(ListParent &L, string jurusan, string matkul) {
    adrParent P = nullptr;
    findJurusan(L, jurusan, P);

    if (P == nullptr) {
        cout << "Jurusan tidak ditemukan!" << endl;
    } else {
        adrChild C = nullptr;
        findMatkul(P, matkul, C);

        if (C == nullptr) {
            cout << "Mata kuliah tidak ditemukan!" << endl;
        } else {
            if (C == P->firstChild) {
                P->firstChild = C->next;
            } else {
                adrChild Q = P->firstChild;

                while (Q->next != C) {
                    Q = Q->next;
                }

                Q->next = C->next;
            }

            adrChild tempChild = C;
            delete tempChild;

            cout << "Mata kuliah berhasil dihapus!" << endl;
        }
    }
}

void findMatkul(adrParent P, string matkul, adrChild &C) {
    C = nullptr;

    if (P != nullptr) {
        C = P->firstChild;

        while (C != nullptr && C->namaMatkul != matkul) {
            C = C->next;
        }
    }
}

void showMatkul(ListParent L, string jurusan) {
    adrParent P = nullptr;
    findJurusan(L, jurusan, P);

    if (P == nullptr) {
        cout << "Jurusan tidak ditemukan!" << endl;
    } else if (P->firstChild == nullptr) {
        cout << "Jurusan belum memiliki mata kuliah." << endl;
    } else {
        adrChild C = P->firstChild;

        cout << "\nMata kuliah jurusan "
             << P->namaJurusan << ":" << endl;

        while (C != nullptr) {
            cout << "- " << C->namaMatkul << endl;
            C = C->next;
        }
    }
}

// ==============================
// OPERASI RELASI
// ==============================

bool findRelasi(ListParent L, string jurusan, string matkul) {
    adrParent P = nullptr;
    adrChild C = nullptr;
    bool found = false;

    findJurusan(L, jurusan, P);

    if (P != nullptr) {
        findMatkul(P, matkul, C);

        if (C != nullptr) {
            found = true;
        }
    }

    return found;
}

void showMatkulFromJurusan(ListParent L, string jurusan) {
    showMatkul(L, jurusan);
}

void showJurusanFromMatkul(ListParent L, string matkul) {
    if (isEmpty(L)) {
        cout << "Belum ada data jurusan." << endl;
    } else {
        adrParent P = L.first;
        bool found = false;

        cout << "\nJurusan yang memiliki mata kuliah "
             << matkul << ":" << endl;

        while (P != nullptr) {
            adrChild C = nullptr;
            findMatkul(P, matkul, C);

            if (C != nullptr) {
                cout << "- " << P->namaJurusan << endl;
                found = true;
            }

            P = P->next;
        }

        if (found == false) {
            cout << "Mata kuliah tidak ditemukan." << endl;
        }
    }
}

void showAllJurusanMatkul(ListParent L) {
    showAll(L);
}

void showAllMatkulJurusan(ListParent L) {
    if (isEmpty(L)) {
        cout << "Belum ada data jurusan." << endl;
    } else {
        adrParent P = L.first;

        cout << "\n=== SELURUH MATA KULIAH DAN JURUSAN ===" << endl;

        while (P != nullptr) {
            adrChild C = P->firstChild;

            while (C != nullptr) {
                cout << C->namaMatkul
                     << " - " << P->namaJurusan << endl;

                C = C->next;
            }

            P = P->next;
        }
    }
}

void showAll(ListParent L) {
    if (isEmpty(L)) {
        cout << "Data jurusan masih kosong." << endl;
    } else {
        adrParent P = L.first;
        int i = 1;

        cout << "\n=== DATA SELURUH JURUSAN DAN MATA KULIAH ===" << endl;

        while (P != nullptr) {
            cout << "\n" << i << ". Jurusan: "
                 << P->namaJurusan << endl;

            if (P->firstChild == nullptr) {
                cout << "   Belum memiliki mata kuliah." << endl;
            } else {
                adrChild C = P->firstChild;

                while (C != nullptr) {
                    cout << "   - " << C->namaMatkul << endl;
                    C = C->next;
                }
            }

            P = P->next;
            i++;
        }
    }
}

// ==============================
// PERHITUNGAN
// ==============================

int countChildFromParent(ListParent L, string jurusan) {
    int total = 0;
    adrParent P = nullptr;

    findJurusan(L, jurusan, P);

    if (P == nullptr) {
        total = -1;
    } else {
        adrChild C = P->firstChild;

        while (C != nullptr) {
            total++;
            C = C->next;
        }
    }

    return total;
}

int countParentFromChild(ListParent L, string matkul) {
    int total = 0;
    adrParent P = L.first;

    while (P != nullptr) {
        adrChild C = nullptr;
        findMatkul(P, matkul, C);

        if (C != nullptr) {
            total++;
        }

        P = P->next;
    }

    return total;
}

int countMatkulNoParent(ListParent L) {
    // Dalam model List-to-List,
    // Child selalu berada di dalam Parent.
    return 0;
}

int countJurusanNoChild(ListParent L) {
    int total = 0;
    adrParent P = L.first;

    while (P != nullptr) {
        if (P->firstChild == nullptr) {
            total++;
        }

        P = P->next;
    }

    return total;
}

// ==============================
// STATISTIK
// ==============================

void showStatistik(ListParent L) {
    if (isEmpty(L)) {
        cout << "\nData masih kosong. Statistik belum tersedia." << endl;
    } else {
        adrParent P = L.first;
        adrParent PMax = L.first;
        adrParent PMin = L.first;

        int totalJurusan = 0;
        int totalMatkul = 0;
        int jumlahMatkul = 0;
        int maxMatkul = -1;
        int minMatkul = -1;

        // Menghitung total Parent dan Child
        while (P != nullptr) {
            totalJurusan++;

            jumlahMatkul = countChildFromParent(L, P->namaJurusan);
            totalMatkul = totalMatkul + jumlahMatkul;

            if (jumlahMatkul > maxMatkul) {
                maxMatkul = jumlahMatkul;
                PMax = P;
            }

            if (minMatkul == -1 || jumlahMatkul < minMatkul) {
                minMatkul = jumlahMatkul;
                PMin = P;
            }

            P = P->next;
        }

        // Menghitung rata-rata
        double rataRata = (double) totalMatkul / totalJurusan;

        // Mencari mata kuliah yang dimiliki paling banyak jurusan
        P = L.first;

        string matkulTerbanyak = "";
        int maxPemilik = 0;

        while (P != nullptr) {
            adrChild C = P->firstChild;

            while (C != nullptr) {
                int jumlahPemilik =
                    countParentFromChild(L, C->namaMatkul);

                if (jumlahPemilik > maxPemilik) {
                    maxPemilik = jumlahPemilik;
                    matkulTerbanyak = C->namaMatkul;
                }

                C = C->next;
            }

            P = P->next;
        }

        // Menampilkan statistik
        cout << "\n============================================" << endl;
        cout << "             STATISTIK SISTEM" << endl;
        cout << "============================================" << endl;

        cout << "Total Jurusan              : "
             << totalJurusan << endl;

        cout << "Total Mata Kuliah          : "
             << totalMatkul << endl;

        cout << fixed << setprecision(2);

        cout << "Rata-rata Mata Kuliah      : "
             << rataRata << endl;

        cout << "Jurusan Terbanyak          : "
             << PMax->namaJurusan
             << " (" << maxMatkul << " mata kuliah)" << endl;

        cout << "Jurusan Tersedikit         : "
             << PMin->namaJurusan
             << " (" << minMatkul << " mata kuliah)" << endl;

        cout << "Jurusan Tanpa Mata Kuliah  : "
             << countJurusanNoChild(L) << endl;

        if (maxPemilik > 0) {
            cout << "Mata Kuliah Paling Banyak Dimiliki : "
                 << matkulTerbanyak
                 << " (" << maxPemilik << " jurusan)" << endl;
        } else {
            cout << "Mata Kuliah Paling Banyak Dimiliki : "
                 << "Belum ada mata kuliah" << endl;
        }

        cout << "Mata Kuliah Tanpa Jurusan  : "
             << countMatkulNoParent(L) << endl;

        cout << "============================================" << endl;
    }
}

// ==============================
// EDIT RELASI
// ==============================

void editRelasi(ListParent &L,
                string oldJurusan,
                string oldMatkul,
                string newJurusan,
                string newMatkul) {

    DataJurusan P;
    DataMatkul Matkul;

    P.Old = nullptr;
    P.New = nullptr;

    Matkul.Old = oldMatkul;
    Matkul.New = newMatkul;

    adrChild C = nullptr;
    adrChild CNew = nullptr;

    findJurusan(L, oldJurusan, P.Old);
    findJurusan(L, newJurusan, P.New);

    if (P.Old == nullptr) {
        cout << "Jurusan asal tidak ditemukan!" << endl;
    } else if (P.New == nullptr) {
        cout << "Jurusan tujuan tidak ditemukan!" << endl;
    } else {
        findMatkul(P.Old, Matkul.Old, C);

        if (C == nullptr) {
            cout << "Mata kuliah asal tidak ditemukan!" << endl;
        } else {
            findMatkul(P.New, Matkul.New, CNew);

            if (CNew != nullptr) {
                cout << "Mata kuliah sudah ada di jurusan tujuan!" << endl;
            } else {
                // Lepaskan Child dari Parent lama
                if (C == P.Old->firstChild) {
                    P.Old->firstChild = C->next;
                } else {
                    adrChild Q = P.Old->firstChild;

                    while (Q->next != C) {
                        Q = Q->next;
                    }

                    Q->next = C->next;
                }

                // Ubah nama mata kuliah
                C->namaMatkul = Matkul.New;
                C->next = nullptr;

                // Masukkan Child ke Parent baru
                if (P.New->firstChild == nullptr) {
                    P.New->firstChild = C;
                } else {
                    adrChild Q = P.New->firstChild;

                    while (Q->next != nullptr) {
                        Q = Q->next;
                    }

                    Q->next = C;
                }

                cout << "Relasi berhasil diedit!" << endl;
            }
        }
    }
}
