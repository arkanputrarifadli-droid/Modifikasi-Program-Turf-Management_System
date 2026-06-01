// Turf Management System - Refactored
// Perbaikan:
//   1. Method tambahan yang memiliki logika proses (bukan hanya getter)
//   2. Logika main dipindahkan ke class TurfApp
//   3. Semua deklarasi method dipisahkan dari definisinya

#include <bits/stdc++.h>
using namespace std;

class Turf;
class FootballTurf;
class CricketTurf;
class Division;
class TurfApp;

class Turf {
protected:
    string name;
    string status;
    string bookingBits;   

public:
    Turf(string n, string s, string bits);
    virtual ~Turf() {}

    string getName()   const;
    string getStatus() const;
    string getBits()   const;

    void setStatus(const string &s);

    bool   isAvailable(int from, int to)    const;  
    void   bookHours(int from, int to);              
    void   cancelHours(int from, int to);            
    int    countBookedHours()               const;  
    bool   isFullyBooked()                  const;  
    string buildAvailabilityReport()        const;  
    bool   validateHourRange(int from, int to) const; 

    virtual string getType()   const = 0;
    virtual void   showTurf()  const;
    virtual void   save(ofstream &fout, const string &division) const;
};

class FootballTurf : public Turf {
public:
    FootballTurf(string n, string s, string bits);
    string getType()  const override;
    void   showTurf() const override;
};


class CricketTurf : public Turf {
public:
    CricketTurf(string n, string s, string bits);
    string getType()  const override;
    void   showTurf() const override;
};


class Division {
private:
    string        name;
    vector<Turf*> turfs;

public:
    explicit Division(string n);
    ~Division();

   
    string getName() const;


    void   addTurf(Turf* t);
    void   removeTurf(int index);                       
    int    countTurfs()          const;                 
    int    countAvailableTurfs(int from, int to) const; 
    Turf*  findTurfByName(const string &turfName) const;
    void   showTurfs()           const;
    void   showAvailableTurfs(int from, int to) const;  
    void   bookTurf();
    void   cancelBooking();                             
    void   updateStatus();
    void   saveDivision(ofstream &fout) const;
};

class TurfApp {
private:
    vector<string>   divNames;
    vector<Division> divisions;

 
    void   initDivisions();
    void   printMainMenu()      const;
    void   printDivisionMenu()  const;
    int    chooseDivision();
    bool   hasAlphabet(const string &s) const;
    string normalizeStatus(const string &raw) const;
    Turf*  createTurf(int type, const string &turfName,
                      const string &status) const;
    void   handleAddTurf(int divIndex);
    void   handleViewTurfs(int divIndex);
    void   handleBookTurf(int divIndex);
    void   handleCancelBooking(int divIndex);
    void   handleUpdateStatus(int divIndex);
    void   handleViewStats(int divIndex);  

public:
    TurfApp();

    void saveAll();
    void loadAll();
    void run();         
};


Turf::Turf(string n, string s, string bits)
    : name(n), status(s), bookingBits(bits) {}

string Turf::getName()   const { return name; }
string Turf::getStatus() const { return status; }
string Turf::getBits()   const { return bookingBits; }

void Turf::setStatus(const string &s) { status = s; }

bool Turf::validateHourRange(int from, int to) const {
    return (from >= 0 && to <= 24 && from < to);
}

bool Turf::isAvailable(int from, int to) const {
    if (!validateHourRange(from, to)) return false;
    if (status != "Open") return false;
    for (int i = from; i < to; i++)
        if (bookingBits[i] == '1') return false;
    return true;
}

void Turf::bookHours(int from, int to) {
    if (!validateHourRange(from, to)) return;
    for (int i = from; i < to; i++)
        bookingBits[i] = '1';
}

void Turf::cancelHours(int from, int to) {
    if (!validateHourRange(from, to)) return;
    for (int i = from; i < to; i++)
        bookingBits[i] = '0';
}

int Turf::countBookedHours() const {
    return (int)count(bookingBits.begin(), bookingBits.end(), '1');
}

bool Turf::isFullyBooked() const {
    return countBookedHours() == 24;
}

string Turf::buildAvailabilityReport() const {
    string report = "Jam tersedia: ";
    bool   any    = false;
    int    i      = 0;
    while (i < 24) {
        if (bookingBits[i] == '0') {
            int start = i;
            while (i < 24 && bookingBits[i] == '0') i++;
            if (any) report += ", ";
            report += to_string(start) + "-" + to_string(i);
            any = true;
        } else {
            i++;
        }
    }
    if (!any) report += "Tidak ada (penuh)";
    return report;
}

void Turf::showTurf() const {
    cout << "  Tipe   : " << getType()   << "\n";
    cout << "  Nama   : " << name        << "\n";
    cout << "  Status : " << status      << "\n";
    cout << "  Booking: " << bookingBits << "\n";
    cout << "  " << buildAvailabilityReport() << "\n";
    cout << "  Jam terbooking: " << countBookedHours() << "/24\n";
}

void Turf::save(ofstream &fout, const string &division) const {
    fout << getType()  << "|" << division << "|"
         << name       << "|" << status   << "|"
         << bookingBits << "\n";
}


FootballTurf::FootballTurf(string n, string s, string bits)
    : Turf(n, s, bits) {}

string FootballTurf::getType() const { return "Football"; }

void FootballTurf::showTurf() const {
    cout << "[Football Turf]\n";
    Turf::showTurf();
}


CricketTurf::CricketTurf(string n, string s, string bits)
    : Turf(n, s, bits) {}

string CricketTurf::getType() const { return "Cricket"; }

void CricketTurf::showTurf() const {
    cout << "[Cricket Turf]\n";
    Turf::showTurf();
}


Division::Division(string n) : name(n) {}

Division::~Division() {
    for (auto t : turfs) delete t;
}

string Division::getName() const { return name; }

void Division::addTurf(Turf* t) {
    turfs.push_back(t);
}

void Division::removeTurf(int index) {
    if (index < 0 || index >= (int)turfs.size()) {
        cout << "Indeks tidak valid!\n";
        return;
    }
    delete turfs[index];
    turfs.erase(turfs.begin() + index);
    cout << "Turf berhasil dihapus.\n";
}

int Division::countTurfs() const {
    return (int)turfs.size();
}

int Division::countAvailableTurfs(int from, int to) const {
    int count = 0;
    for (auto t : turfs)
        if (t->isAvailable(from, to)) count++;
    return count;
}

Turf* Division::findTurfByName(const string &turfName) const {
    for (auto t : turfs)
        if (t->getName() == turfName) return t;
    return nullptr;
}

void Division::showTurfs() const {
    if (turfs.empty()) {
        cout << "Belum ada turf di divisi " << name << ".\n";
        return;
    }
    for (size_t i = 0; i < turfs.size(); i++) {
        cout << "\nTurf " << i + 1 << ":\n";
        turfs[i]->showTurf();
    }
}

void Division::showAvailableTurfs(int from, int to) const {
    bool found = false;
    for (size_t i = 0; i < turfs.size(); i++) {
        if (turfs[i]->isAvailable(from, to)) {
            cout << "\nTurf " << i + 1 << " (TERSEDIA):\n";
            turfs[i]->showTurf();
            found = true;
        }
    }
    if (!found) cout << "Tidak ada turf yang tersedia pada jam tersebut.\n";
}

void Division::bookTurf() {
    if (turfs.empty()) { cout << "Tidak ada turf di divisi ini.\n"; return; }

    int from, to;
    cout << "Dari jam (0-23): ";  cin >> from;
    cout << "Sampai jam (1-24): "; cin >> to;

    if (from < 0 || to > 24 || from >= to) {
        cout << "Rentang jam tidak valid!\n"; return;
    }

    cout << "\nTurf yang tersedia:\n";
    showAvailableTurfs(from, to);

    if (countAvailableTurfs(from, to) == 0) return;

    cout << "Pilih nomor turf: ";
    int ch; cin >> ch;
    if (ch < 1 || ch > (int)turfs.size()) { cout << "Pilihan tidak valid!\n"; return; }

    if (!turfs[ch - 1]->isAvailable(from, to)) {
        cout << "Turf tidak tersedia pada jam tersebut!\n"; return;
    }
    turfs[ch - 1]->bookHours(from, to);
    cout << "Booking berhasil! ("
         << turfs[ch-1]->getName() << ", jam " << from << "-" << to << ")\n";
}

void Division::cancelBooking() {
    if (turfs.empty()) { cout << "Tidak ada turf di divisi ini.\n"; return; }

    showTurfs();
    cout << "Pilih nomor turf yang ingin dibatalkan: ";
    int ch; cin >> ch;
    if (ch < 1 || ch > (int)turfs.size()) { cout << "Pilihan tidak valid!\n"; return; }

    int from, to;
    cout << "Batalkan dari jam (0-23): ";  cin >> from;
    cout << "Batalkan sampai jam (1-24): "; cin >> to;

    if (from < 0 || to > 24 || from >= to) {
        cout << "Rentang jam tidak valid!\n"; return;
    }
    turfs[ch - 1]->cancelHours(from, to);
    cout << "Pembatalan booking berhasil.\n";
}

void Division::updateStatus() {
    if (turfs.empty()) { cout << "Tidak ada turf di divisi ini.\n"; return; }

    showTurfs();
    cout << "Pilih nomor turf: ";
    int ch; cin >> ch;
    if (ch < 1 || ch > (int)turfs.size()) { cout << "Pilihan tidak valid!\n"; return; }

    string s;
    cout << "Status baru (Open/Closed): "; cin >> s;
    for (char &c : s) c = tolower(c);

    if      (s == "open")                    s = "Open";
    else if (s == "closed" || s == "close")  s = "Closed";
    else { cout << "Status tidak valid!\n"; return; }

    turfs[ch - 1]->setStatus(s);
    cout << "Status berhasil diperbarui.\n";
}

void Division::saveDivision(ofstream &fout) const {
    for (auto t : turfs) t->save(fout, name);
}

TurfApp::TurfApp()
    : divNames({"Dhaka","Chattogram","Rajshahi","Khulna",
                "Barishal","Sylhet","Rangpur","Mymensingh"})
{
    initDivisions();
}

void TurfApp::initDivisions() {
    divisions.clear();
    for (auto &n : divNames)
        divisions.emplace_back(n);
}

void TurfApp::printMainMenu() const {
    cout << "\n===== Turf Management System =====\n";
    cout << "1. Tambah Turf\n";
    cout << "2. Lihat Semua Turf\n";
    cout << "3. Booking Turf\n";
    cout << "4. Batalkan Booking\n";
    cout << "5. Update Status Turf\n";
    cout << "6. Statistik Divisi\n";
    cout << "7. Simpan & Keluar\n";
    cout << "Pilihan: ";
}

void TurfApp::printDivisionMenu() const {
    cout << "\nPilih Divisi:\n";
    for (int i = 0; i < (int)divNames.size(); i++)
        cout << i + 1 << ". " << divNames[i] << "\n";
    cout << "Pilihan: ";
}

int TurfApp::chooseDivision() {
    printDivisionMenu();
    int d; cin >> d; d--;
    if (d < 0 || d >= (int)divNames.size()) {
        cout << "Divisi tidak valid!\n";
        return -1;
    }
    return d;
}

bool TurfApp::hasAlphabet(const string &s) const {
    for (char c : s) if (isalpha(c)) return true;
    return false;
}

string TurfApp::normalizeStatus(const string &raw) const {
    string s = raw;
    for (char &c : s) c = tolower(c);
    if      (s == "open")                   return "Open";
    else if (s == "closed" || s == "close") return "Closed";
    return "";
}

Turf* TurfApp::createTurf(int type, const string &turfName,
                           const string &status) const {
    string bits(24, '0');
    if (type == 1) return new FootballTurf(turfName, status, bits);
    if (type == 2) return new CricketTurf (turfName, status, bits);
    return nullptr;
}

void TurfApp::handleAddTurf(int d) {
    int type;
    cout << "1. Football Turf\n2. Cricket Turf\nTipe: ";
    cin >> type;
    if (type != 1 && type != 2) { cout << "Tipe tidak valid!\n"; return; }

    cin.ignore();
    string turfName;
    cout << "Nama Turf: ";
    getline(cin, turfName);
    if (!hasAlphabet(turfName)) { cout << "Nama tidak valid!\n"; return; }

    string rawStatus;
    cout << "Status (Open/Closed): "; cin >> rawStatus;
    string status = normalizeStatus(rawStatus);
    if (status.empty()) { cout << "Status tidak valid!\n"; return; }

    Turf* t = createTurf(type, turfName, status);
    divisions[d].addTurf(t);
    cout << "Turf berhasil ditambahkan!\n";
}

void TurfApp::handleViewTurfs(int d) {
    divisions[d].showTurfs();
}

void TurfApp::handleBookTurf(int d) {
    divisions[d].bookTurf();
}

void TurfApp::handleCancelBooking(int d) {
    divisions[d].cancelBooking();
}

void TurfApp::handleUpdateStatus(int d) {
    divisions[d].updateStatus();
}

void TurfApp::handleViewStats(int d) {
    Division &div = divisions[d];
    cout << "\n--- Statistik Divisi " << div.getName() << " ---\n";
    cout << "Total turf       : " << div.countTurfs() << "\n";

    int from, to;
    cout << "Cek ketersediaan – Dari jam (0-23): "; cin >> from;
    cout << "Cek ketersediaan – Sampai jam (1-24): "; cin >> to;
    cout << "Turf tersedia    : " << div.countAvailableTurfs(from, to) << "\n";
}

void TurfApp::saveAll() {
    ofstream fout("turfs.txt");
    for (auto &d : divisions) d.saveDivision(fout);
    fout.close();
}

void TurfApp::loadAll() {
    ifstream fin("turfs.txt");
    if (!fin) return;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string type, division, turfName, status, bits;
        getline(ss, type,     '|');
        getline(ss, division, '|');
        getline(ss, turfName, '|');
        getline(ss, status,   '|');
        getline(ss, bits,     '|');

        Turf* t = nullptr;
        if      (type == "Football") t = new FootballTurf(turfName, status, bits);
        else if (type == "Cricket")  t = new CricketTurf (turfName, status, bits);
        if (!t) continue;

        for (auto &d : divisions)
            if (d.getName() == division) { d.addTurf(t); break; }
    }
    fin.close();
}

void TurfApp::run() {
    loadAll();

    while (true) {
        printMainMenu();
        int choice; cin >> choice;

        if (choice == 7) {
            saveAll();
            cout << "Data disimpan. Sampai jumpa!\n";
            break;
        }

        if (choice < 1 || choice > 7) { cout << "Pilihan tidak valid!\n"; continue; }

        int d = chooseDivision();
        if (d == -1) continue;

        switch (choice) {
            case 1: handleAddTurf(d);      break;
            case 2: handleViewTurfs(d);    break;
            case 3: handleBookTurf(d);     break;
            case 4: handleCancelBooking(d); break;
            case 5: handleUpdateStatus(d); break;
            case 6: handleViewStats(d);    break;
        }
    }
}

int main() {
    TurfApp app;
    app.run();
    return 0;
}
