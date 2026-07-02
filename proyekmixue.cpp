#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cstdlib>

using namespace std;

// =========================================================================
// 1. GLOBAL ENUMERATIONS & DATA STRUCTURES (DATA LAYER)
// =========================================================================

enum class UserRole { ADMIN, KASIR, GUDANG, CUSTOMER };
enum class OrderMode { ONLINE, OFFLINE };

// Fitur 5, 6, 7: Struktur Data Komponen Bahan Baku Split Logic
struct BahanBaku {
    string idBahan;
    string namaBahan;
    int kategori; // 1: Bahan Inti (Es Krim), 2: Topping & Pelengkap, 3: Pendukung (Cup/Sendok)
    double stokTersedia;
    string satuan;
    double hargaBeli;
    string spesifikasiKhusus; // Suhu Ideal / Tanggal Expired / Batas Restock
};

// Fitur 8: Data Supplier & Histori Restock Bahan Baku
struct SupplierRecord {
    string idSupplier;
    string namaSupplier;
    string idBahanSuplai;
    string tanggalRestock;
    double jumlahSuplai;
};

// Fitur 3: Data Kompensasi Gaji HR Karyawan
struct GajiKaryawan {
    string username;
    double gajiPokokPerJam;
    int totalJamKerja;
    double bonusPerforma;
};

// Fitur 4: Sistem Record Shift Kerja & Arus Kas Kasir
struct ShiftKerja {
    string idShift;
    string namaStaff;
    double uangModalAwal;
    double uangFisikAkhir;
    bool isClosed;
};

// Fitur 11: Node Linked List untuk Sistem Antrean Keranjang Belanja Pelanggan
struct KeranjangNode {
    string namaMenu;
    int kuantitas;
    double subTotal;
    KeranjangNode* next;
    
    KeranjangNode(string menu, int qty, double price) 
        : namaMenu(menu), kuantitas(qty), subTotal(price), next(NULL) {}
};

// =========================================================================
// 2. ENGINE UTALITAS: UI TERMINAL & HANDLING INPUT BUFFER (Fitur 16)
// =========================================================================

class UIEngine {
public:
    static void bersihkanLayar() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    static void cetakHeader(string judul) {
        cout << "========================================================================\n";
        cout << "                 ENTERPRISE SYSTEM MIXUE GIWANGAN                      \n";
        cout << "========================================================================\n";
        cout << " WORKSPACE / FITUR: " << left << setw(51) << judul << "\n";
        cout << "========================================================================\n";
    }

    static void tampilkanPesanSistem(string pesan, bool isSuccess) {
        cout << "\n [SYSTEM LOG] " << (isSuccess ? "SUCCESS: " : "ERROR: ") << pesan << "\n";
    }

    static void amankanInputInteger(int &variabel) {
        while (!(cin >> variabel) || variabel < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " [!] Input salah. Silakan masukkan angka integer positif: ";
        }
    }

    static void amankanInputDouble(double &variabel) {
        while (!(cin >> variabel) || variabel < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " [!] Input salah. Silakan masukkan nominal angka yang valid: ";
        }
    }
};

// =========================================================================
// 3. ENGINE UTAMA: MANAJEMEN DATA INTEGRITY & CORE KERNEL (Fitur 15)
// =========================================================================

class CoreDataEngine {
public:
    vector<BahanBaku> inventorisGudang;
    vector<GajiKaryawan> databaseHR;
    vector<SupplierRecord> dataSupplier;
    vector<ShiftKerja> historiShift;

    // Fitur 15: Engine Sinkronisasi Multi-File.txt (Data Integrity)
    void sinkronisasiMultiFile() {
        // 1. Muat / Tulis Data Stok Gudang
        ifstream fileStokIn("stok_bahan.txt");
        if (fileStokIn.is_open()) {
            inventorisGudang.clear();
            BahanBaku temp;
            while (fileStokIn >> temp.kategori >> temp.idBahan >> temp.namaBahan >> temp.stokTersedia >> temp.satuan >> temp.hargaBeli >> temp.spesifikasiKhusus) {
                inventorisGudang.push_back(temp);
            }
            fileStokIn.close();
        } else {
            // Jika file tidak ada, buat dummy data awal agar program langsung bisa dicoba
            ofstream fileStokOut("stok_bahan.txt");
            fileStokOut << "1 B01 Susu_Liquid_Es_Krim 150000.00 ml 50.00 Temp_4_C\n"
                        << "2 T01 Oreo_Crumbs 25000.00 gram 120.00 Exp_31-12-2026\n"
                        << "3 P01 Cup_Plastik_Mixue 500.00 pcs 300.00 Min_Limit_100\n"
                        << "3 P02 Sendok_Plastik 600.00 pcs 150.00 Min_Limit_100\n";
            fileStokOut.close();
            sinkronisasiMultiFile();
        }

        // 2. Muat / Tulis Data Database Kepegawaian & Gaji HR
        ifstream fileGajiIn("gaji_hr.txt");
        if (fileGajiIn.is_open()) {
            databaseHR.clear();
            GajiKaryawan tempGaji;
            while (fileGajiIn >> tempGaji.username >> tempGaji.gajiPokokPerJam >> tempGaji.totalJamKerja >> tempGaji.bonusPerforma) {
                databaseHR.push_back(tempGaji);
            }
            fileGajiIn.close();
        } else {
            ofstream fileGajiOut("gaji_hr.txt");
            fileGajiOut << "admin_dian 50000.00 160 5000000.00\n"
                        << "kasir_budi 25000.00 172 2000000.00\n";
            fileGajiOut.close();
            sinkronisasiMultiFile();
        }
    }

    void simpanStokKeFile() {
        ofstream fileStokOut("stok_bahan.txt", ios::trunc);
        for (size_t i = 0; i < inventorisGudang.size(); ++i) {
            fileStokOut << inventorisGudang[i].kategori << " "
                        << inventorisGudang[i].idBahan << " "
                        << inventorisGudang[i].namaBahan << " "
                        << inventorisGudang[i].stokTersedia << " "
                        << inventorisGudang[i].satuan << " "
                        << inventorisGudang[i].hargaBeli << " "
                        << inventorisGudang[i].spesifikasiKhusus << "\n";
        }
        fileStokOut.close();
    }

    void simpanGajiKeFile() {
        ofstream fileGajiOut("gaji_hr.txt", ios::trunc);
        for (size_t i = 0; i < databaseHR.size(); ++i) {
            fileGajiOut << databaseHR[i].username << " "
                        << databaseHR[i].gajiPokokPerJam << " "
                        << databaseHR[i].totalJamKerja << " "
                        << databaseHR[i].bonusPerforma << "\n";
        }
        fileGajiOut.close();
    }
};

// =========================================================================
// 4. INTERFACE WORKSPACE ROLE BERBASIS OOP MULTI-LEVEL SECURITY (Fitur 1)
// =========================================================================

class WorkspaceInterface {
protected:
    string loggedInUser;
    UserRole userRole;
public:
    WorkspaceInterface(string username, UserRole role) : loggedInUser(username), userRole(role) {}
    virtual ~WorkspaceInterface() {}
    virtual void tampilkanMenuUtama(CoreDataEngine& engine) = 0;
};

// -------------------------------------------------------------------------
// Sub-Class 1: ADMINISTRATOR WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class AdminInterface : public WorkspaceInterface {
public:
    AdminInterface(string username) : WorkspaceInterface(username, UserRole::ADMIN) {}

    void tampilkanMenuUtama(CoreDataEngine& engine) override {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("WORKSPACE UTAMA - ADMINISTRATOR");
            cout << " [1] Registrasi & Verifikasi Akun Staff Baru \n"
                 << " [2] Manajemen & Kalkulasi Gaji Karyawan\n"
                 << " [3] Audit Histori Shift & Sinkronisasi Kas\n"
                 << " [4] Manajemen Supplier & Histori Pengiriman Restock\n"
                 << " [5] Lihat Log Laporan Keuangan Toko Global\n"
                 << " [6] Tambah / Entry Ragam Varian Barang Baru\n"
                 << " [7] Keluar Logged In Workspace (Logout)\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-7): ";
            UIEngine::amankanInputInteger(pilihan);
            
            if (pilihan == 1) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 2 - REGISTRASI & VERIFIKASI AKUN");
                GajiKaryawan staffBaru;
                cout << " Masukkan Username Staff Baru: "; cin >> staffBaru.username;
                cout << " Tentukan Gaji Pokok per Jam : Rp "; UIEngine::amankanInputDouble(staffBaru.gajiPokokPerJam);
                staffBaru.totalJamKerja = 0;
                staffBaru.bonusPerforma = 0.0;
                engine.databaseHR.push_back(staffBaru);
                engine.simpanGajiKeFile();
                UIEngine::tampilkanPesanSistem("Akun Staff Berhasil Diverifikasi Ke Sistem & Database!", true);
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 2) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 3 - MANAGEMENT GAJI (BULANAN & TAHUNAN)");
                cout << " Daftar slip remunerasi internal:\n\n";
                for (size_t i = 0; i < engine.databaseHR.size(); ++i) {
                    double bulanan = engine.databaseHR[i].gajiPokokPerJam * engine.databaseHR[i].totalJamKerja;
                    double tahunan = (bulanan * 12) + engine.databaseHR[i].bonusPerforma;
                    cout << " -> Karyawan: " << left << setw(15) << engine.databaseHR[i].username
                         << " | Gaji Sebulan: Rp " << fixed << setprecision(2) << setw(10) << bulanan
                         << " | Income Tahunan + Bonus: Rp " << tahunan << "\n";
                }
                cout << "\n Tekan ENTER untuk kembali...";
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 3) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 4 - AUDIT SISTEM SHIFT KERJA KASIR");
                if (engine.historiShift.empty()) {
                    cout << " [!] Belum ada riwayat aktivitas penutupan shift untuk hari ini.\n";
                } else {
                    for (size_t i = 0; i < engine.historiShift.size(); ++i) {
                        cout << " Shift ID: " << engine.historiShift[i].idShift 
                             << " | Operator: " << engine.historiShift[i].namaStaff
                             << " | Modal: Rp " << engine.historiShift[i].uangModalAwal
                             << " | Saldo Akhir Cash: Rp " << engine.historiShift[i].uangFisikAkhir
                             << " | Status: Closed\n";
                    }
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 4) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 8 - MANAGEMENT SUPPLIER & LOGISTIK");
                if (engine.dataSupplier.empty()) {
                    cout << " [!] Belum ada record histori pengiriman logistik supplier.\n";
                } else {
                    for (size_t i = 0; i < engine.dataSupplier.size(); ++i) {
                        cout << " Supplier ID: " << engine.dataSupplier[i].idSupplier
                             << " | Vendor: " << engine.dataSupplier[i].namaSupplier
                             << " | Item: " << engine.dataSupplier[i].idBahanSuplai
                             << " | Vol: " << engine.dataSupplier[i].jumlahSuplai
                             << " | Tgl: " << engine.dataSupplier[i].tanggalRestock << "\n";
                    }
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 5) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 13 - AUDIT LAPORAN KEUANGAN TEKS (.TXT)");
                ifstream logFile("laporan_keuangan.txt");
                if (logFile.is_open()) {
                    string line;
                    while (getline(logFile, line)) cout << line << "\n";
                    logFile.close();
                } else {
                    cout << " [!] Berkas catatan jurnal laporan keuangan kosong / belum terbentuk.\n";
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 6) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 14 - ENTRY RAGAM VARIAN BARANG BARU");
                BahanBaku baru;
                cout << " Kategori [1:Inti, 2:Topping, 3:Pendukung]: "; UIEngine::amankanInputInteger(baru.kategori);
                cout << " Masukkan ID Unik Komponen Baru      : "; cin >> baru.idBahan;
                cout << " Masukkan Nama Komponen (Underscore_): "; cin >> baru.namaBahan;
                cout << " Masukkan Kapasitas Kuantitas Stok   : "; UIEngine::amankanInputDouble(baru.stokTersedia);
                cout << " Masukkan Satuan Ukur (ml/gram/pcs)  : "; cin >> baru.satuan;
                cout << " Masukkan Estimasi Harga Beli Satuan : Rp "; UIEngine::amankanInputDouble(baru.hargaBeli);
                cout << " Atribut Spesifikasi Kondisi Bahan   : "; cin >> baru.spesifikasiKhusus;
                
                engine.inventorisGudang.push_back(baru);
                engine.simpanStokKeFile();
                UIEngine::tampilkanPesanSistem("Varian Komponen Bahan Gudang Berhasil Didaftarkan!", true);
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 7);
    }
};

// -------------------------------------------------------------------------
// Sub-Class 2: STAF KASIR WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class KasirInterface : public WorkspaceInterface {
private:
    ShiftKerja shiftAktif;
public:
    KasirInterface(string username) : WorkspaceInterface(username, UserRole::KASIR) {
        shiftAktif.isClosed = true;
    }

    void tampilkanMenuUtama(CoreDataEngine& engine) override {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("WORKSPACE OPERASIONAL - WORKSTATION KASIR");
            cout << " [1] Buka Sesi Shift Kerja / Open Shift\n"
                 << " [2] Validasi Pembayaran, Pajak, & Kembalian Transaksi\n"
                 << " [3] Cetak Struk Belanja Nota Transaksi Toko (.txt)\n"
                 << " [4] Tutup Sesi Shift Kerja / Close Shift\n"
                 << " [5] Logout dari Meja Kasir\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-5): ";
            UIEngine::amankanInputInteger(pilihan);

            if (pilihan == 1) {
                if (!shiftAktif.isClosed) {
                    UIEngine::tampilkanPesanSistem("Sesi shift Anda sebelumnya masih berjalan!", false);
                } else {
                    shiftAktif.idShift = "SHF-" + to_string(rand() % 900 + 100);
                    shiftAktif.namaStaff = loggedInUser;
                    cout << " Masukkan Nominal Saldo Kas Laci Modal Awal: Rp ";
                    UIEngine::amankanInputDouble(shiftAktif.uangModalAwal);
                    shiftAktif.uangFisikAkhir = shiftAktif.uangModalAwal;
                    shiftAktif.isClosed = false;
                    UIEngine::tampilkanPesanSistem("Sesi Shift " + shiftAktif.idShift + " Berhasil Dibuka!", true);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 2 || pilihan == 3) {
                if (shiftAktif.isClosed) {
                    UIEngine::tampilkanPesanSistem("Peringatan! Anda harus membuka shift kerja terlebih dahulu.", false);
                    cin.ignore(10000, '\n'); cin.get();
                    continue;
                }
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 12 & 13 - ENGINE KASIR NOTA KEUANGAN");
                double totalBelanja;
                cout << " Masukkan Nominal Total Belanja Konsumen: Rp ";
                UIEngine::amankanInputDouble(totalBelanja);
                
                double pajak = totalBelanja * 0.10; // Pajak PB1 Mixue 10%
                double grandTotal = totalBelanja + pajak;
                cout << " Total Tagihan Netto (+ Pajak 10%)     : Rp " << grandTotal << "\n";
                
                double uangBayar;
                cout << " Masukkan Jumlah Uang Tunai Diterima   : Rp ";
                UIEngine::amankanInputDouble(uangBayar);
                
                if (uangBayar >= grandTotal) {
                    double kembalian = uangBayar - grandTotal;
                    cout << " Jumlah Uang Kembalian Pelanggan       : Rp " << kembalian << "\n";
                    shiftAktif.uangFisikAkhir += grandTotal;
                    
                    // Fitur 13: Cetak Struk dan Jurnal Pengeluaran otomatis ke berkas teks
                    ofstream struk("laporan_keuangan.txt", ios::app);
                    struk << "[TRANSAKSI] Shift:" << shiftAktif.idShift << " | Cash In: Rp " << grandTotal << "\n";
                    struk.close();
                    
                    // Update jam kerja kasir otomatis
                    for (size_t i = 0; i < engine.databaseHR.size(); ++i) {
                        if (engine.databaseHR[i].username == loggedInUser) {
                            engine.databaseHR[i].totalJamKerja += 2; // Menambah akumulasi jam kerja shift
                            engine.simpanGajiKeFile();
                            break;
                        }
                    }
                    UIEngine::tampilkanPesanSistem("Struk Dicetak! File log keuangan disinkronisasikan.", true);
                } else {
                    UIEngine::tampilkanPesanSistem("Transaksi Ditolak! Nominal pembayaran uang kurang.", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 4) {
                if (shiftAktif.isClosed) {
                    UIEngine::tampilkanPesanSistem("Sesi shift memang belum dibuka.", false);
                } else {
                    shiftAktif.isClosed = true;
                    engine.historiShift.push_back(shiftAktif);
                    UIEngine::tampilkanPesanSistem("Shift " + shiftAktif.idShift + " Ditutup. Rekap saldo diserahkan ke Admin.", true);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 5);
    }
};

// -------------------------------------------------------------------------
// Sub-Class 3: STAF GUDANG WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class GudangInterface : public WorkspaceInterface {
public:
    GudangInterface(string username) : WorkspaceInterface(username, UserRole::GUDANG) {}

    void tampilkanMenuUtama(CoreDataEngine& engine) override {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("WORKSPACE LOGISTIK - MANAJEMEN GUDANG");
            cout << " [1] Monitor Detail Stok Es Krim & Komponen Pendukung\n"
                 << " [2] Input Penerimaan Barang Masuk & Restock Supplier\n"
                 << " [3] Searching & Sorting Data Stok Bahan Multilevel\n"
                 << " [4] Logout / Selesai Tugas\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-4): ";
            UIEngine::amankanInputInteger(pilihan);

            if (pilihan == 1) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 5, 6, 7 - DETAIL MONITORING REKAP STOK SPLIT LOGIC");
                cout << " Kategori     ID     Nama Komponen           Stok Di Gudang   Atribut Kondisi\n";
                cout << "------------------------------------------------------------------------\n";
                for (size_t i = 0; i < engine.inventorisGudang.size(); ++i) {
                    string tagKategori = (engine.inventorisGudang[i].kategori == 1) ? "[INTI]" : 
                                         (engine.inventorisGudang[i].kategori == 2) ? "[TOPPING]" : "[PENDUKUNG]";
                    cout << " " << left << setw(12) << tagKategori
                         << setw(6) << engine.inventorisGudang[i].idBahan
                         << setw(24) << engine.inventorisGudang[i].namaBahan
                         << right << setw(10) << engine.inventorisGudang[i].stokTersedia << " "
                         << left << setw(6) << engine.inventorisGudang[i].satuan
                         << " " << engine.inventorisGudang[i].spesifikasiKhusus << "\n";
                }
                cout << "\n Tekan ENTER untuk kembali...";
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 2) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 8 - SURAT PENERIMAAN BARANG LOGISTIK SUPPLIER");
                SupplierRecord suplai;
                cout << " Masukkan ID Dokumen Penerimaan: SPL-"; cin >> suplai.idSupplier;
                cout << " Masukkan Nama Vendor Supplier : "; cin >> suplai.namaSupplier;
                cout << " Masukkan ID Bahan Baku Suplai : "; cin >> suplai.idBahanSuplai;
                cout << " Masukkan Kuantitas Masuk      : "; UIEngine::amankanInputDouble(suplai.jumlahSuplai);
                cout << " Masukkan Tanggal Kirim        : "; cin >> suplai.tanggalRestock;

                // Proses penambahan stok real-time di sistem gudang
                bool found = false;
                for (size_t i = 0; i < engine.inventorisGudang.size(); ++i) {
                    if (engine.inventorisGudang[i].idBahan == suplai.idBahanSuplai) {
                        engine.inventorisGudang[i].stokTersedia += suplai.jumlahSuplai;
                        found = true;
                        break;
                    }
                }
                if (found) {
                    engine.dataSupplier.push_back(suplai);
                    engine.simpanStokKeFile();
                    UIEngine::tampilkanPesanSistem("Stok komponen berhasil ditambah berdasarkan dokumen suplai vendor!", true);
                } else {
                    UIEngine::tampilkanPesanSistem("Gagal! Kode ID komponen bahan baku tidak dikenali sistem.", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 3) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 14 - ADVANCE SEARCHING & MULTILEVEL SORTING");
                cout << " [1] Urutkan (Sorting) Komponen Berdasarkan Sisa Stok Terendah\n"
                     << " [2] Cari (Searching) Detail Komponen Berdasarkan ID Bahan\n"
                     << " Pilih Langkah Operasi (1-2): ";
                int subPil; UIEngine::amankanInputInteger(subPil);
                
                if (subPil == 1) {
                    // Bubble Sort Multilevel
                    for (size_t i = 0; i < engine.inventorisGudang.size() - 1; ++i) {
                        for (size_t j = 0; j < engine.inventorisGudang.size() - i - 1; ++j) {
                            if (engine.inventorisGudang[j].stokTersedia > engine.inventorisGudang[j+1].stokTersedia) {
                                swap(engine.inventorisGudang[j], engine.inventorisGudang[j+1]);
                            }
                        }
                    }
                    UIEngine::tampilkanPesanSistem("Data Terurut! Silakan cek kembali di Menu Monitor Detail Stok.", true);
                } else if (subPil == 2) {
                    string query; cout << " Masukkan ID Bahan Baku yang dicari: "; cin >> query;
                    bool found = false;
                    for (size_t i = 0; i < engine.inventorisGudang.size(); ++i) {
                        if (engine.inventorisGudang[i].idBahan == query) {
                            cout << " [KETEMU] Bahan: " << engine.inventorisGudang[i].namaBahan 
                                 << " | Sisa Stok: " << engine.inventorisGudang[i].stokTersedia << "\n";
                            found = true; break;
                        }
                    }
                    if(!found) UIEngine::tampilkanPesanSistem("Data Komponen Tidak Ditemukan!", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 4);
    }
};

// -------------------------------------------------------------------------
// Sub-Class 4: PORTAL CUSTOMER WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class CustomerInterface : public WorkspaceInterface {
private:
    KeranjangNode* headKeranjang;
    OrderMode modeLayanan;
public:
    CustomerInterface(string username) : WorkspaceInterface(username, UserRole::CUSTOMER), headKeranjang(NULL) {
        modeLayanan = OrderMode::OFFLINE;
    }

    ~CustomerInterface() {
        while (headKeranjang != NULL) {
            KeranjangNode* temp = headKeranjang;
            headKeranjang = headKeranjang->next;
            delete temp;
        }
    }

    void tambahKeKeranjangManual(string menu, int qty, double harga) {
        KeranjangNode* nodeBaru = new KeranjangNode(menu, qty, qty * harga);
        if (headKeranjang == NULL) {
            headKeranjang = nodeBaru;
        } else {
            KeranjangNode* temp = headKeranjang;
            while (temp->next != NULL) temp = temp->next;
            temp->next = nodeBaru;
        }
    }

    void tampilkanMenuUtama(CoreDataEngine& engine) override {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("PORTAL BELANJA MANDIRI KONSUMEN - MIXUE GIWANGAN");
            cout << " [1] Pilih Penyesuaian Mode Order Layanan (Online / Offline)\n"
                 << " [2] Jelajahi Katalog Menu Dinamis & Masukkan Order\n"
                 << " [3] Buka Sesi Keranjang Belanja Pelanggan (Linked List)\n"
                 << " [4] Kirim Queue Orderan Ke Kasir & Keluar Portal\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-4): ";
            UIEngine::amankanInputInteger(pilihan);

            if (pilihan == 1) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 9 - PILIHAN MODE ORDER LAYANAN LOGIC");
                cout << " [1] Dine-In / Antrean Offline Take-Away\n"
                     << " [2] Online Delivery Servicing (+ Biaya Pengantaran Paket)\n"
                     << " Pilih Opsi Konfigurasi (1-2): ";
                int sub; UIEngine::amankanInputInteger(sub);
                modeLayanan = (sub == 2) ? OrderMode::ONLINE : OrderMode::OFFLINE;
                UIEngine::tampilkanPesanSistem("Konfigurasi Mode Pengiriman Berhasil Diperbarui!", true);
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 2) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 10 - KATALOG MENU DINAMIS INTEGRASI STOK OTOMATIS");
                cout << " -> DAFTAR PRODUK YANG TERSEDIA DI SISTEM GUDANG:\n";
                cout << " [1] Mixue_Oreo_Sundae  - Rp 16.000,00\n"
                     << " [2] Ice_Cream_Cone     - Rp  8.000,00\n"
                     << " Pilih Item Menu (1-2): ";
                int item; UIEngine::amankanInputInteger(item);
                cout << " Masukkan Kuantitas Porsi: ";
                int qty; UIEngine::amankanInputInteger(qty);

                // Validasi dan Fitur 10: Integrasi Pengurangan Stok Bahan Otomatis dari file resep
                bool stokAman = false;
                if (item == 1) {
                    // Cari Susu Cair (B01) dan Oreo (T01) di gudang
                    if (engine.inventorisGudang.size() >= 2) {
                        if (engine.inventorisGudang[0].stokTersedia >= (200 * qty) && engine.inventorisGudang[1].stokTersedia >= (30 * qty)) {
                            engine.inventorisGudang[0].stokTersedia -= (200 * qty); // Kurangi stok es krim
                            engine.inventorisGudang[1].stokTersedia -= (30 * qty);  // Kurangi topping oreo
                            tambahKeKeranjangManual("Mixue_Oreo_Sundae", qty, 16000.0);
                            stokAman = true;
                        }
                    }
                } else if (item == 2) {
                    if (engine.inventorisGudang.size() >= 1) {
                        if (engine.inventorisGudang[0].stokTersedia >= (150 * qty)) {
                            engine.inventorisGudang[0].stokTersedia -= (150 * qty);
                            tambahKeKeranjangManual("Ice_Cream_Cone", qty, 8000.0);
                            stokAman = true;
                        }
                    }
                }

                if (stokAman) {
                    engine.simpanStokKeFile();
                    UIEngine::tampilkanPesanSistem("Item berhasil masuk ke dalam daftar keranjang belanja Anda!", true);
                } else {
                    UIEngine::tampilkanPesanSistem("Transaksi Gagal! Komponen sediaan bahan baku di gudang menipis.", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 3) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 11 - DAFTAR ANTREAN KERANJANG BELANJA LINKED LIST");
                if (headKeranjang == NULL) {
                    cout << " [!] Keranjang belanja Anda masih kosong.\n";
                } else {
                    KeranjangNode* temp = headKeranjang;
                    double akumulasi = 0.0;
                    while (temp != NULL) {
                        cout << " -> " << left << setw(22) << temp->namaMenu 
                             << " x " << setw(5) << temp->kuantitas 
                             << " Subtotal: Rp " << temp->subTotal << "\n";
                        akumulasi += temp->subTotal;
                        temp = temp->next;
                    }
                    if (modeLayanan == OrderMode::ONLINE) {
                        double delivery = 5000.0; // Tambahan Flat Service Charge Kurir Online
                        cout << " -> Biaya Ekspedisi Pengiriman Online: Rp " << delivery << "\n";
                        akumulasi += delivery;
                    }
                    cout << "------------------------------------------------------------------------\n";
                    cout << " TOTAL ESTIMASI TAGIHAN ANDA           : Rp " << akumulasi << "\n";
                }
                cout << "\n Tekan ENTER untuk melanjutkan...";
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 4);
    }
};

// =========================================================================
// 5. SYSTEM CORE RUNTIME DRIVER (MAIN RUNTIME ENGINE)
// =========================================================================

int main() {
    CoreDataEngine coreEngine;
    
    // Inisialisasi awal database relasional terintegrasi multi-file
    coreEngine.sinkronisasiMultiFile();

    int menuUtamaAkses;
    do {
        UIEngine::bersihkanLayar();
        UIEngine::cetakHeader("SISTEM PORTAL AKUN UTAMA TERMINAL OPERASIONAL");
        cout << " Silakan tentukan hak akses penugasan Anda hari ini:\n"
             << " [1] Masuk Sebagai Administrator Utama (Admin - Dian Setioni)\n"
             << " [2] Masuk Kredensial Meja Operasional Staf Kasir\n"
             << " [3] Masuk Penugasan Manajemen Logistik Staf Gudang\n"
             << " [4] Buka Akses Portal Layanan Mandiri Pelanggan (Customer)\n"
             << " [5] Shut Down / Matikan Daya Terminal Sistem Enterprise\n"
             << "------------------------------------------------------------------------\n"
             << " Pilih Akses Autentikasi (1-5): ";
        UIEngine::amankanInputInteger(menuUtamaAkses);

        WorkspaceInterface* ruangKerjaAktif = NULL;
        string userVerification;

        switch (menuUtamaAkses) {
            case 1:
                cout << " -> Masukkan Kode Autentikasi Kunci Admin: "; cin >> userVerification;
                if (userVerification == "admin_dian") {
                    ruangKerjaAktif = new AdminInterface(userVerification);
                } else {
                    UIEngine::tampilkanPesanSistem("Akses Ditolak! Kunci enkripsi kredensial salah.", false);
                    cin.ignore(10000, '\n'); cin.get();
                }
                break;
            case 2:
                cout << " -> Masukkan ID Identitas Staf Kasir   : "; cin >> userVerification;
                ruangKerjaAktif = new KasirInterface(userVerification);
                break;
            case 3:
                cout << " -> Masukkan ID Identitas Staf Gudang  : "; cin >> userVerification;
                ruangKerjaAktif = new GudangInterface(userVerification);
                break;
            case 4:
                ruangKerjaAktif = new CustomerInterface("Pelanggan_Mixue");
                break;
            case 5:
                UIEngine::bersihkanLayar();
                cout << "\n [*] Menutup interaksi berkas database .txt... Sukses.";
                cout << "\n [*] Seluruh status data aman. Sistem mati.\n\n";
                break;
            default:
                UIEngine::tampilkanPesanSistem("Pilihan tidak terdaftar di sistem security operasional.", false);
                cin.ignore(10000, '\n'); cin.get();
                break;
        }

        // Eksekusi Polimorfisme Workspace Kerja Aktif
        if (ruangKerjaAktif != NULL) {
            ruangKerjaAktif->tampilkanMenuUtama(coreEngine);
            delete ruangKerjaAktif; // Bersihkan memori pointer dari memori RAM heap
            ruangKerjaAktif = NULL;
        }

    } while (menuUtamaAkses != 5);

    return 0;
}
