#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <map>
#include <stack>
#include <queue>
#include <algorithm>
#include <stdexcept>
using namespace std;

string rulesFile = "rules.txt";
string customerFile = "customers.txt";
string rewardFile = "rewards.txt";
string purchaseFile = "purchases.txt";
string redemptionFile = "redemptions.txt";
string ledgerFile = "ledger.dat";        
string testFile = "sample_test.dat";      

string tierNames[3] = {"BRONZE", "SILVER", "GOLD"};

struct Rules {
    double spendUnit;       
    int pointsPerUnit;
    double bronzeMult;      
    double silverMult;
    double goldMult;
    double pointValue;      
    int expiryDays;         
    double silverLimit;
    double goldLimit;       
};

struct Purchase {
    string id;
    string custId;
    double bill;
    double eligible;
    string date;
    int points;
    double refunded;
    int pointsBack;         
    string status;          
};

struct Reward {
    string id;
    string name;
    int cost;
    int stock;
    string minTier;
};

struct Redemption {
    string id;
    string custId;
    string rewardId;
    int points;
    string date;
    string status;         
};

struct Ledger {
    int no;
    string custId;
    string refId;
    string type;            
    int points;
    int left;
    string date;
    string expiry;
    string reason;
};

struct LedgerBin {
    int no;
    char custId[12];
    char refId[12];
    char type[12];
    int points;
    int left;
    char date[12];
    char expiry[12];
    char reason[60];
};

class Customer{
private:
    string id;
    string name;
    string contact;
    string joinDate;
    string tier;
    bool active;
    double totalSpent;
    int points;
    static int count;          

public:
    
    Customer() {
        id = "";
        name = "";
        contact = "";
        joinDate = "";
        tier = "BRONZE";
        active = true;
        totalSpent = 0;
        points = 0;
    }
    Customer(string i, string n, string c, string d, string t)
        : id(i), name(n), contact(c), joinDate(d), tier(t), active(true), totalSpent(0), points(0) {
        count++;
    }

    // copy constructor
    Customer(const Customer &other)
        : id(other.id), name(other.name), contact(other.contact), joinDate(other.joinDate),
          tier(other.tier), active(other.active), totalSpent(other.totalSpent), points(other.points) {
    }
    ~Customer() {
    }

    static int getCount() { return count; }

    string getId() { return id; }
    string getName() { return name; }
    string getContact() { return contact; }
    string getJoinDate() { return joinDate; }
    string getTier() { return tier; }
    bool isActive() { return active; }
    double getTotalSpent() { return totalSpent; }
    int getPoints() { return points; }

    void setName(string n) { this->name = n; }
    void setContact(string c) { this->contact = c; }
    void setTier(string t) { this->tier = t; }
    void setActive(bool a) { this->active = a; }
    void setTotalSpent(double s) { this->totalSpent = s; }
    void setPoints(int p) { this->points = p; }
    bool operator<(Customer other) {
        return totalSpent < other.totalSpent;
    }
    void operator+=(double amount) {
        this->totalSpent = this->totalSpent + amount;
        if (this->totalSpent < 0) {
            this->totalSpent = 0;
        }
    }
    friend void printCustomer(Customer c);
};

int Customer::count = 0;

void printCustomer(Customer c) {
    cout << left << setw(8) << c.id << setw(16) << c.name << setw(12) << c.contact
         << setw(12) << c.joinDate << setw(8) << c.tier;
    if (c.active) {
        cout << setw(10) << "ACTIVE";
    } else {
        cout << setw(10) << "INACTIVE";
    }
    cout << right << setw(10) << c.totalSpent << setw(8) << c.points << endl;
}

class Tier {
public:
    double multiplier;
    virtual string getName() = 0;       
    virtual string getPerk() = 0;
    virtual ~Tier() {}
};

class BronzeTier : public Tier {
public:
    BronzeTier(double m) { multiplier = m; }
    string getName() { return "BRONZE"; }
    string getPerk() { return "Basic points on every purchase"; }
};

class SilverTier : public Tier {
public:
    SilverTier(double m) { multiplier = m; }
    string getName() { return "SILVER"; }
    string getPerk() { return "Extra points and more rewards"; }
};

class GoldTier : public Tier {
public:
    GoldTier(double m) { multiplier = m; }
    string getName() { return "GOLD"; }
    string getPerk() { return "Highest points and all rewards"; }
};

template <class T>
T bigger(T a, T b) {
    if (a < b) {
        return b;
    }
    return a;
}

template <class T>
bool between(T value, T low, T high) {
    return value >= low && value <= high;
}

template <class T>
class Total {
private:
    T sum;
    int times;
public:
    Total() {
        sum = 0;
        times = 0;
    }
    void add(T x) {
        sum = sum + x;
        times++;
    }
    T getSum() { return sum; }
    int getTimes() { return times; }
};
template <class T>
void show(T x) {
    cout << x;
}
template <>
void show<double>(double x) {
    cout << fixed << setprecision(2) << x;
}


Rules rules;
vector<Customer> customers;
vector<Purchase> purchases;
vector<Reward> rewards;
vector<Redemption> redemptions;
vector<Ledger> ledger;
queue<string> waitingList;      
stack<string> history;          



// default argument: prints a line
void line(char c = '-', int n = 70) {
    for (int i = 0; i < n; i++) {
        cout << c;
    }
    cout << endl;
}

void title(string text) {
    line('=');
    cout << "  " << text << endl;
    line('=');
}
void title(string text, int width) {
    line('=', width);
    cout << "  " << text << endl;
    line('=', width);
}

inline bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int month, int year) {
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

string trim(string s) {
    int start = 0;
    int end = s.size();
    while (start < end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) {
        start++;
    }
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r')) {
        end--;
    }
    return s.substr(start, end - start);
}

string toUpper(string s) {
    for (int i = 0; i < s.size(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 32;
        }
    }
    return s;
}

bool allDigits(string s) {
    if (s.size() == 0) {
        return false;
    }
    for (int i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

vector<string> splitLine(string text) {
    vector<string> parts;
    string current = "";
    for (int i = 0; i < text.size(); i++) {
        if (text[i] == '|') {
            parts.push_back(current);
            current = "";
        } else {
            current = current + text[i];
        }
    }
    parts.push_back(current);
    return parts;
}

// date format must be YYYY-MM-DD
bool isValidDate(string s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') {
        return false;
    }
    string ys = s.substr(0, 4);
    string ms = s.substr(5, 2);
    string ds = s.substr(8, 2);
    if (!allDigits(ys) || !allDigits(ms) || !allDigits(ds)) {
        return false;
    }
    int y = stoi(ys);
    int m = stoi(ms);
    int d = stoi(ds);
    if (y < 2000 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1 || d > daysInMonth(m, y)) return false;
    return true;
}

string addDays(string date, int n) {
    int y = stoi(date.substr(0, 4));
    int m = stoi(date.substr(5, 2));
    int d = stoi(date.substr(8, 2));
    for (int i = 0; i < n; i++) {
        d++;
        if (d > daysInMonth(m, y)) {
            d = 1;
            m++;
            if (m > 12) {
                m = 1;
                y++;
            }
        }
    }
    string result = to_string(y) + "-";
    if (m < 10) result = result + "0";
    result = result + to_string(m) + "-";
    if (d < 10) result = result + "0";
    result = result + to_string(d);
    return result;
}

string getText(string message) {
    cout << message;
    string s;
    if (!getline(cin, s)) {
        throw 0;               
    }
    return trim(s);
}
string getRequired(string message, string field) {
    string s = getText(message);
    if (s == "") {
        throw runtime_error(field + " cannot be empty.");
    }
    if (s.find('|') != string::npos) {
        throw runtime_error(field + " cannot contain the | symbol.");
    }
    return s;
}

int getInt(string message) {
    string s = getText(message);
    int number = 0;
    try {
        size_t used = 0;
        number = stoi(s, &used);
        if (used != s.size()) {
            throw runtime_error("extra characters");
        }
    } catch (exception &e) {
        throw runtime_error("'" + s + "' is not a valid whole number.");
    }
    return number;
}

double getDouble(string message) {
    string s = getText(message);
    double number = 0;
    try {
        size_t used = 0;
        number = stod(s, &used);
        if (used != s.size() || number != number) {
            throw runtime_error("bad number");
        }
    } catch (exception &e) {
        throw runtime_error("'" + s + "' is not a valid number.");
    }
    return number;
}

string getDate(string message) {
    string s = getText(message);
    if (!isValidDate(s)) {
        throw runtime_error("Invalid date '" + s + "'. Use YYYY-MM-DD (year 2000 to 2100).");
    }
    return s;
}

void setDefaultRules() {
    rules.spendUnit = 100;
    rules.pointsPerUnit = 1;
    rules.bronzeMult = 1.0;
    rules.silverMult = 1.25;
    rules.goldMult = 1.5;
    rules.pointValue = 0.50;
    rules.expiryDays = 365;
    rules.silverLimit = 10000;
    rules.goldLimit = 50000;
}

// throws an error if rules are negative or contradict each other
void checkRules(Rules r) {
    if (r.spendUnit <= 0) 
        throw runtime_error("Spend amount must be more than 0.");
    if (r.pointsPerUnit <= 0) 
        throw runtime_error("Points per spend amount must be more than 0.");
    if (r.bronzeMult <= 0 || r.silverMult <= 0 || r.goldMult <= 0) {
        throw runtime_error("Multipliers must be more than 0.");
    }
    if (r.bronzeMult > r.silverMult || r.silverMult > r.goldMult) {
        throw runtime_error("Multipliers are contradictory. Need BRONZE <= SILVER <= GOLD.");
    }
    if (r.pointValue <= 0) 
        throw runtime_error("Point value must be more than 0.");
    if (!between(r.expiryDays, 1, 3650))
        throw runtime_error("Expiry days must be from 1 to 3650.");
    if (r.silverLimit <= 0) 
        throw runtime_error("SILVER limit must be more than 0.");
    if (r.goldLimit <= r.silverLimit) 
        throw runtime_error("GOLD limit must be more than SILVER limit.");
}

Tier* makeTier(string name) {
    if (name == "BRONZE") return new BronzeTier(rules.bronzeMult);
    if (name == "SILVER") return new SilverTier(rules.silverMult);
    if (name == "GOLD") return new GoldTier(rules.goldMult);
    throw runtime_error("Unknown tier " + name);
}

int normalPoints(double eligible, double multiplier) {
    int units = (int)(eligible / rules.spendUnit);       
    double result = units * rules.pointsPerUnit * multiplier;
    return (int)(result + 0.5);                          
}
int doublePoints(double eligible, double multiplier) {
    return 2 * normalPoints(eligible, multiplier);
}


int findCustomer(string id) {
    for (int i = 0; i < customers.size(); i++) {
        if (customers[i].getId() == id) return i;
    }
    return -1;
}
int findPurchase(string id) {
    for (int i = 0; i < purchases.size(); i++) {
        if (purchases[i].id == id) return i;
    }
    return -1;
}
int findReward(string id) {
    for (int i = 0; i < rewards.size(); i++) {
        if (rewards[i].id == id) return i;
    }
    return -1;
}
int findRedemption(string id) {
    for (int i = 0; i < redemptions.size(); i++) {
        if (redemptions[i].id == id) return i;
    }
    return -1;
}

bool validTier(string t) {
    vector<string> all(tierNames, tierNames + 3);
    return find(all.begin(), all.end(), t) != all.end();      
}

int tierRank(string t) {
    for (int i = 0; i < 3; i++) {
        if (tierNames[i] == t) return i;
    }
    return -1;
}

string tierForSpending(double spent) {
    if (spent >= rules.goldLimit) return "GOLD";
    if (spent >= rules.silverLimit) return "SILVER";
    return "BRONZE";
}

void updateTier(Customer &c) {
    c.setTier(tierForSpending(c.getTotalSpent()));
}

void addLedger(string custId, string refId, string type, int points, int left,
               string date, string expiry, string reason) {
    Ledger e;
    e.no = ledger.size() + 1;
    e.custId = custId;
    e.refId = refId;
    e.type = type;
    e.points = points;
    e.left = left;
    e.date = date;
    e.expiry = expiry;
    e.reason = reason;
    ledger.push_back(e);
}

int ledgerTotal(int index, string custId) {
    if (index < 0) {
        return 0;                                  
    }
    int here = 0;
    if (ledger[index].custId == custId) {
        here = ledger[index].points;
    }
    return here + ledgerTotal(index - 1, custId);   
}

void refreshPoints(string custId) {
    int i = findCustomer(custId);
    if (i != -1) {
        customers[i].setPoints(ledgerTotal(ledger.size() - 1, custId));
    }
}

void refreshAllPoints() {
    for (int i = 0; i < customers.size(); i++) {
        refreshPoints(customers[i].getId());
    }
}


int validPoints(string custId, string date) {
    int total = 0;
    for (int i = 0; i < ledger.size(); i++) {
        if (ledger[i].custId == custId && ledger[i].left > 0 && ledger[i].expiry >= date) {
            total = total + ledger[i].left;
        }
    }
    return total;
}

void usePoints(string custId, int needed, string date) {
    for (int i = 0; i < ledger.size() && needed > 0; i++) {
        if (ledger[i].custId == custId && ledger[i].left > 0 && ledger[i].expiry >= date) {
            int use = ledger[i].left;
            if (needed < use) {
                use = needed;
            }
            ledger[i].left = ledger[i].left - use;
            needed = needed - use;
        }
    }
}

void remember(string text) {
    history.push(text);
}

void copyText(char dest[], string source, int size) {
    int i = 0;
    while (i < size - 1 && i < source.size()) {
        dest[i] = source[i];
        i++;
    }
    dest[i] = '\0';
}

void saveRules() {
    ofstream fout(rulesFile.c_str());
    if (!fout) throw runtime_error("Cannot open " + rulesFile + " for writing.");
    fout << fixed << setprecision(4);
    fout << rules.spendUnit << "|" << rules.pointsPerUnit << "|" << rules.bronzeMult << "|"
         << rules.silverMult << "|" << rules.goldMult << "|" << rules.pointValue << "|"
         << rules.expiryDays << "|" << rules.silverLimit << "|" << rules.goldLimit << endl;
}

void saveCustomers() {
    ofstream fout(customerFile.c_str());
    if (!fout) throw runtime_error("Cannot open " + customerFile + " for writing.");
    fout << fixed << setprecision(2);
    for (int i = 0; i < customers.size(); i++) {
        fout << customers[i].getId() << "|" << customers[i].getName() << "|"
             << customers[i].getContact() << "|" << customers[i].getJoinDate() << "|"
             << customers[i].getTier() << "|" << customers[i].isActive() << "|"
             << customers[i].getTotalSpent() << endl;
    }
}

void saveRewards() {
    ofstream fout(rewardFile.c_str());
    if (!fout) throw runtime_error("Cannot open " + rewardFile + " for writing.");
    for (int i = 0; i < rewards.size(); i++) {
        fout << rewards[i].id << "|" << rewards[i].name << "|" << rewards[i].cost << "|"
             << rewards[i].stock << "|" << rewards[i].minTier << endl;
    }
}

void savePurchases() {
    ofstream fout(purchaseFile.c_str());
    if (!fout) throw runtime_error("Cannot open " + purchaseFile + " for writing.");
    fout << fixed << setprecision(2);
    for (int i = 0; i < purchases.size(); i++) {
        fout << purchases[i].id << "|" << purchases[i].custId << "|" << purchases[i].bill << "|"
             << purchases[i].eligible << "|" << purchases[i].date << "|" << purchases[i].points << "|"
             << purchases[i].refunded << "|" << purchases[i].pointsBack << "|"
             << purchases[i].status << endl;
    }
}

void saveRedemptions() {
    ofstream fout(redemptionFile.c_str());
    if (!fout) throw runtime_error("Cannot open " + redemptionFile + " for writing.");
    for (int i = 0; i < redemptions.size(); i++) {
        fout << redemptions[i].id << "|" << redemptions[i].custId << "|" << redemptions[i].rewardId << "|"
             << redemptions[i].points << "|" << redemptions[i].date << "|"
             << redemptions[i].status << endl;
    }
}

// the ledger is saved in a BINARY file
void saveLedger() {
    ofstream fout(ledgerFile.c_str(), ios::binary);
    if (!fout) throw runtime_error("Cannot open " + ledgerFile + " for writing.");
    for (int i = 0; i < ledger.size(); i++) {
        LedgerBin b = LedgerBin();               
        b.no = ledger[i].no;
        copyText(b.custId, ledger[i].custId, 12);
        copyText(b.refId, ledger[i].refId, 12);
        copyText(b.type, ledger[i].type, 12);
        b.points = ledger[i].points;
        b.left = ledger[i].left;
        copyText(b.date, ledger[i].date, 12);
        copyText(b.expiry, ledger[i].expiry, 12);
        copyText(b.reason, ledger[i].reason, 60);
        fout.write((char*)&b, sizeof(b));
    }
}

void saveAll() {
    try {
        saveRules();
        saveCustomers();
        saveRewards();
        savePurchases();
        saveRedemptions();
        saveLedger();
        cout << "All data saved." << endl;
    } catch (exception &e) {
        cout << "Save error: " << e.what() << endl;
    }
}

void loadRules() {
    ifstream fin(rulesFile.c_str());
    if (!fin) throw runtime_error("File " + rulesFile + " not found. Default rules are used.");
    string text;
    getline(fin, text);
    try {
        vector<string> f = splitLine(trim(text));
        if (f.size() != 9) throw runtime_error("wrong number of fields");
        Rules r;
        r.spendUnit = stod(f[0]);
        r.pointsPerUnit = stoi(f[1]);
        r.bronzeMult = stod(f[2]);
        r.silverMult = stod(f[3]);
        r.goldMult = stod(f[4]);
        r.pointValue = stod(f[5]);
        r.expiryDays = stoi(f[6]);
        r.silverLimit = stod(f[7]);
        r.goldLimit = stod(f[8]);
        checkRules(r);
        rules = r;
    } catch (exception &e) {
        cout << "Problem in " << rulesFile << ": " << e.what() << endl;
        throw;                                 
    }
}

void loadCustomers() {
    ifstream fin(customerFile.c_str());
    if (!fin) throw runtime_error("File " + customerFile + " not found. Starting with no customers.");
    vector<Customer> temp;
    string text;
    try {
        while (getline(fin, text)) {
            text = trim(text);
            if (text == "") continue;
            vector<string> f = splitLine(text);
            if (f.size() != 7) throw runtime_error("wrong number of fields in: " + text);
            Customer c(f[0], f[1], f[2], f[3], f[4]);
            c.setActive(f[5] == "1");
            c.setTotalSpent(stod(f[6]));
            temp.push_back(c);
        }
    } catch (exception &e) {
        cout << "Problem in " << customerFile << ": " << e.what() << endl;
        throw;
    }
    customers = temp;
}

void loadRewards() {
    ifstream fin(rewardFile.c_str());
    if (!fin) throw runtime_error("File " + rewardFile + " not found. Starting with no rewards.");
    vector<Reward> temp;
    string text;
    try {
        while (getline(fin, text)) {
            text = trim(text);
            if (text == "") continue;
            vector<string> f = splitLine(text);
            if (f.size() != 5) throw runtime_error("wrong number of fields in: " + text);
            Reward r;
            r.id = f[0];
            r.name = f[1];
            r.cost = stoi(f[2]);
            r.stock = stoi(f[3]);
            r.minTier = f[4];
            temp.push_back(r);
        }
    } catch (exception &e) {
        cout << "Problem in " << rewardFile << ": " << e.what() << endl;
        throw;
    }
    rewards = temp;
}

void loadPurchases() {
    ifstream fin(purchaseFile.c_str());
    if (!fin) throw runtime_error("File " + purchaseFile + " not found. Starting with no purchases.");
    vector<Purchase> temp;
    string text;
    try {
        while (getline(fin, text)) {
            text = trim(text);
            if (text == "") continue;
            vector<string> f = splitLine(text);
            if (f.size() != 9) throw runtime_error("wrong number of fields in: " + text);
            Purchase p;
            p.id = f[0];
            p.custId = f[1];
            p.bill = stod(f[2]);
            p.eligible = stod(f[3]);
            p.date = f[4];
            p.points = stoi(f[5]);
            p.refunded = stod(f[6]);
            p.pointsBack = stoi(f[7]);
            p.status = f[8];
            temp.push_back(p);
        }
    } catch (exception &e) {
        cout << "Problem in " << purchaseFile << ": " << e.what() << endl;
        throw;
    }
    purchases = temp;
}

void loadRedemptions() {
    ifstream fin(redemptionFile.c_str());
    if (!fin) throw runtime_error("File " + redemptionFile + " not found. Starting with no redemptions.");
    vector<Redemption> temp;
    string text;
    try {
        while (getline(fin, text)) {
            text = trim(text);
            if (text == "") continue;
            vector<string> f = splitLine(text);
            if (f.size() != 6) throw runtime_error("wrong number of fields in: " + text);
            Redemption r;
            r.id = f[0];
            r.custId = f[1];
            r.rewardId = f[2];
            r.points = stoi(f[3]);
            r.date = f[4];
            r.status = f[5];
            temp.push_back(r);
        }
    } catch (exception &e) {
        cout << "Problem in " << redemptionFile << ": " << e.what() << endl;
        throw;
    }
    redemptions = temp;
}

void loadLedger() {
    ifstream fin(ledgerFile.c_str(), ios::binary);
    if (!fin) throw runtime_error("File " + ledgerFile + " not found. Starting with an empty ledger.");
    vector<Ledger> temp;
    LedgerBin b;
    while (fin.read((char*)&b, sizeof(b))) {
        Ledger e;
        e.no = b.no;
        e.custId = b.custId;
        e.refId = b.refId;
        e.type = b.type;
        e.points = b.points;
        e.left = b.left;
        e.date = b.date;
        e.expiry = b.expiry;
        e.reason = b.reason;
        temp.push_back(e);
    }
    ledger = temp;
}

void loadAll(bool showMessages) {
    try { loadRules(); } catch (exception &e) { if (showMessages) cout << "Note: " << e.what() << endl; }
    try { loadCustomers(); } catch (exception &e) { if (showMessages) cout << "Note: " << e.what() << endl; }
    try { loadRewards(); } catch (exception &e) { if (showMessages) cout << "Note: " << e.what() << endl; }
    try { loadPurchases(); } catch (exception &e) { if (showMessages) cout << "Note: " << e.what() << endl; }
    try { loadRedemptions(); } catch (exception &e) { if (showMessages) cout << "Note: " << e.what() << endl; }
    try { loadLedger(); } catch (exception &e) { if (showMessages) cout << "Note: " << e.what() << endl; }
    
    waitingList = queue<string>();
    for (int i = 0; i < redemptions.size(); i++) {
        if (redemptions[i].status == "PENDING") {
            waitingList.push(redemptions[i].id);
        }
    }
    refreshAllPoints();
    cout << "Loaded: " << customers.size() << " customers, " << purchases.size()
         << " purchases, " << ledger.size() << " ledger lines." << endl;
             if (showMessages) {
        cout << "Loaded: " << customers.size() << " customers, " << purchases.size()
             << " purchases, " << ledger.size() << " ledger lines." << endl;
    }

}
void binaryTest() {
    LedgerBin sample[3];
    for (int i = 0; i < 3; i++) {
        sample[i] = LedgerBin();
        sample[i].no = i + 1;
        copyText(sample[i].custId, "C00" + to_string(i + 1), 12);
        copyText(sample[i].refId, "P00" + to_string(i + 1), 12);
        copyText(sample[i].type, "EARN", 12);
        sample[i].points = (i + 1) * 10;
        sample[i].left = (i + 1) * 10;
        copyText(sample[i].date, "2026-01-0" + to_string(i + 1), 12);
        copyText(sample[i].expiry, "2027-01-0" + to_string(i + 1), 12);
        copyText(sample[i].reason, "binary test", 60);
    }
    ofstream fout(testFile.c_str(), ios::binary);
    if (!fout) throw runtime_error("Cannot open " + testFile + " for writing.");
    for (int i = 0; i < 3; i++) {
        fout.write((char*)&sample[i], sizeof(LedgerBin));
    }
    fout.close();

    ifstream fin(testFile.c_str(), ios::binary);
    if (!fin) throw runtime_error("Cannot open " + testFile + " for reading.");
    LedgerBin back;
    int number = 0;
    int matched = 0;
    while (fin.read((char*)&back, sizeof(back))) {
        bool same = back.no == sample[number].no &&
                    string(back.custId) == string(sample[number].custId) &&
                    string(back.refId) == string(sample[number].refId) &&
                    back.points == sample[number].points &&
                    string(back.date) == string(sample[number].date);
        cout << "Record " << back.no << " " << back.custId << " " << back.refId
             << " points=" << back.points << " date=" << back.date;
        if (same) {
            cout << "  -> MATCH" << endl;
            matched++;
        } else {
            cout << "  -> MISMATCH" << endl;
        }
        number++;
    }
    cout << matched << " of 3 records match what was saved." << endl;
}

bool allCustomers(Customer c, string value) {
    return true;
}
bool sameTier(Customer c, string value) {
    return c.getTier() == value;
}
bool sameStatus(Customer c, string value) {
    if (value == "ACTIVE") {
        return c.isActive();
    }
    return !c.isActive();
}

bool byId(Customer a, Customer b) { return a.getId() < b.getId(); }
bool byName(Customer a, Customer b) { return a.getName() < b.getName(); }
bool bySpending(Customer a, Customer b) { return a.getTotalSpent() > b.getTotalSpent(); }
bool byPoints(Customer a, Customer b) { return a.getPoints() > b.getPoints(); }

void customerHeader() {
    cout << left << setw(8) << "ID" << setw(16) << "Name" << setw(12) << "Contact"
         << setw(12) << "Joined" << setw(8) << "Tier" << setw(10) << "Status"
         << right << setw(10) << "Spent" << setw(8) << "Points" << endl;
    line();
}

void showCustomers(bool (*filter)(Customer, string), string value) {
    int shown = 0;
    customerHeader();
    for (int i = 0; i < customers.size(); i++) {
        if (filter(customers[i], value)) {
            printCustomer(customers[i]);
            shown++;
        }
    }
    if (shown == 0) {
        cout << "No matching customers found." << endl;
    }
}

void showOneCustomer(Customer c) {
    Tier *t = makeTier(c.getTier());           
    line();
    cout << "ID            : " << c.getId() << endl;
    cout << "Name          : " << c.getName() << endl;
    cout << "Contact       : " << c.getContact() << endl;
    cout << "Joining date  : " << c.getJoinDate() << endl;
    cout << "Tier          : " << t->getName() << " (x" << t->multiplier << ") - " << t->getPerk() << endl;
    cout << "Status        : " << (c.isActive() ? "ACTIVE" : "INACTIVE") << endl;
    cout << "Total spent   : ";
    show(c.getTotalSpent());
    cout << endl;
    cout << "Points balance: " << c.getPoints() << endl;
    line();
    delete t;                                 
}

void registerCustomer() {
    string id = toUpper(getRequired("Customer ID: ", "Customer ID"));
    if (findCustomer(id) != -1) {
        throw runtime_error("Customer ID " + id + " already exists. Duplicate rejected.");
    }
    string name = getRequired("Name: ", "Name");
    string contact = getRequired("Contact (10 digit mobile): ", "Contact");
    if (!allDigits(contact) || contact.size() != 10) {
        throw runtime_error("Contact must be exactly 10 digits.");
    }
    string joinDate = getDate("Joining date (YYYY-MM-DD): ");
    string tier = toUpper(getText("Tier (BRONZE/SILVER/GOLD, press Enter for BRONZE): "));
    if (tier == "") {
        tier = "BRONZE";
    }
    if (!validTier(tier)) {
        throw runtime_error("Tier must be BRONZE, SILVER or GOLD.");
    }
    Customer c(id, name, contact, joinDate, tier);
    customers.push_back(c);
    remember("Registered customer " + id);
    cout << "Customer " << id << " registered." << endl;
}

void searchCustomer() {
    cout << "1. Search by ID" << endl;
    cout << "2. Search by name" << endl;
    int choice = getInt("Choose: ");
    if (choice == 1) {
        string id = toUpper(getRequired("Enter customer ID: ", "Customer ID"));
        int i = findCustomer(id);
        if (i == -1) {
            cout << "Customer " << id << " was not found." << endl;
        } else {
            showOneCustomer(customers[i]);
        }
    } else if (choice == 2) {
        string part = toUpper(getRequired("Enter part of the name: ", "Name"));
        int found = 0;
        for (int i = 0; i < customers.size(); i++) {
            if (toUpper(customers[i].getName()).find(part) != string::npos) {
                showOneCustomer(customers[i]);
                found++;
            }
        }
        if (found == 0) {
            cout << "No customer found with '" << part << "' in the name." << endl;
        }
    } else {
        throw runtime_error("Please choose 1 or 2.");
    }
}

void updateCustomer() {
    string id = toUpper(getRequired("Customer ID to update: ", "Customer ID"));
    int i = findCustomer(id);
    if (i == -1) {
        throw runtime_error("Customer " + id + " not found.");
    }
    string name = getText("New name (press Enter to keep '" + customers[i].getName() + "'): ");
    string contact = getText("New contact (press Enter to keep '" + customers[i].getContact() + "'): ");
    if (name.find('|') != string::npos) {
        throw runtime_error("Name cannot contain the | symbol.");
    }
    if (contact != "" && (!allDigits(contact) || contact.size() != 10)) {
        throw runtime_error("Contact must be exactly 10 digits.");
    }
    if (name != "") customers[i].setName(name);
    if (contact != "") customers[i].setContact(contact);
    remember("Updated customer " + id);
    cout << "Customer " << id << " updated." << endl;
}

void changeStatus(bool makeActive) {
    string id = toUpper(getRequired("Customer ID: ", "Customer ID"));
    int i = findCustomer(id);
    if (i == -1) {
        throw runtime_error("Customer " + id + " not found.");
    }
    if (customers[i].isActive() == makeActive) {
        if (makeActive) throw runtime_error("Not allowed: membership is already ACTIVE.");
        throw runtime_error("Not allowed: membership is already INACTIVE.");
    }
    customers[i].setActive(makeActive);
    if (makeActive) {
        remember("Activated " + id);
        cout << "Membership of " << id << " is now ACTIVE." << endl;
    } else {
        remember("Deactivated " + id);
        cout << "Membership of " << id << " is now INACTIVE." << endl;
    }
}

void changeTier() {
    string id = toUpper(getRequired("Customer ID: ", "Customer ID"));
    int i = findCustomer(id);
    if (i == -1) {
        throw runtime_error("Customer " + id + " not found.");
    }
    string tier = toUpper(getRequired("New tier (BRONZE/SILVER/GOLD): ", "Tier"));
    if (!validTier(tier)) {
        throw runtime_error("Tier must be BRONZE, SILVER or GOLD.");
    }
    customers[i].setTier(tier);
    remember("Tier of " + id + " changed to " + tier);
    cout << "Tier of " << id << " is now " << tier << "." << endl;
}

void sortCustomers() {
    cout << "1. By ID  2. By name  3. By spending  4. By points" << endl;
    int choice = getInt("Sort by: ");
    bool (*compare)(Customer, Customer) = NULL;      
    if (choice == 1) compare = byId;
    else if (choice == 2) compare = byName;
    else if (choice == 3) compare = bySpending;
    else if (choice == 4) compare = byPoints;
    else throw runtime_error("Please choose 1 to 4.");

    if (customers.size() == 0) {
        cout << "There are no customers to sort." << endl;
        return;
    }
    sort(customers.begin(), customers.end(), compare);     
    showCustomers(allCustomers, "");
}

void filterCustomers() {
    cout << "1. Filter by tier  2. Filter by status" << endl;
    int choice = getInt("Choose: ");
    if (choice == 1) {
        string tier = toUpper(getRequired("Tier: ", "Tier"));
        if (!validTier(tier)) throw runtime_error("Tier must be BRONZE, SILVER or GOLD.");
        showCustomers(sameTier, tier);
    } else if (choice == 2) {
        string status = toUpper(getRequired("Status (ACTIVE/INACTIVE): ", "Status"));
        if (status != "ACTIVE" && status != "INACTIVE") throw runtime_error("Status must be ACTIVE or INACTIVE.");
        showCustomers(sameStatus, status);
    } else {
        throw runtime_error("Please choose 1 or 2.");
    }
}

void customerMenu() {
    bool back = false;
    while (!back) {
        try {
            title("CUSTOMER MENU", 50);
            cout << "1. Register customer" << endl;
            cout << "2. Search customer" << endl;
            cout << "3. Update customer" << endl;
            cout << "4. Activate membership" << endl;
            cout << "5. Deactivate membership" << endl;
            cout << "6. Change tier" << endl;
            cout << "7. List / sort customers" << endl;
            cout << "8. Filter customers" << endl;
            cout << "0. Back" << endl;
            int choice = getInt("Enter choice: ");
            if (choice == 1) registerCustomer();
            else if (choice == 2) searchCustomer();
            else if (choice == 3) updateCustomer();
            else if (choice == 4) changeStatus(true);
            else if (choice == 5) changeStatus(false);
            else if (choice == 6) changeTier();
            else if (choice == 7) sortCustomers();
            else if (choice == 8) filterCustomers();
            else if (choice == 0) back = true;
            else cout << "Invalid menu option. Please choose 0 to 8." << endl;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}



void showRules() {
    line();
    cout << "Earn " << rules.pointsPerUnit << " point(s) for every ";
    show(rules.spendUnit);
    cout << " of eligible spending" << endl;
    cout << "Multipliers   : BRONZE x" << rules.bronzeMult << ", SILVER x" << rules.silverMult
         << ", GOLD x" << rules.goldMult << endl;
    cout << "Value of 1 point: ";
    show(rules.pointValue);
    cout << endl;
    cout << "Points expire after " << rules.expiryDays << " days" << endl;
    cout << "SILVER from total spending of ";
    show(rules.silverLimit);
    cout << endl;
    cout << "GOLD from total spending of   ";
    show(rules.goldLimit);
    cout << endl;
    line();
}

void changeRules() {
    Rules r = rules;                          
    r.spendUnit = getDouble("Spend amount to earn points: ");
    r.pointsPerUnit = getInt("Points earned for that amount: ");
    r.bronzeMult = getDouble("BRONZE multiplier: ");
    r.silverMult = getDouble("SILVER multiplier: ");
    r.goldMult = getDouble("GOLD multiplier: ");
    r.pointValue = getDouble("Money value of one point: ");
    r.expiryDays = getInt("Points expiry (days): ");
    r.silverLimit = getDouble("Total spending needed for SILVER: ");
    r.goldLimit = getDouble("Total spending needed for GOLD: ");
    checkRules(r);                           
    rules = r;                               
    for (int i = 0; i < customers.size(); i++) {
        updateTier(customers[i]);
    }
    remember("Reward rules changed");
    cout << "Rules updated." << endl;
}

void rulesMenu() {
    bool back = false;
    while (!back) {
        try {
            title("REWARD RULES", 50);
            cout << "1. Show rules" << endl;
            cout << "2. Change rules" << endl;
            cout << "0. Back" << endl;
            int choice = getInt("Enter choice: ");
            if (choice == 1) showRules();
            else if (choice == 2) changeRules();
            else if (choice == 0) back = true;
            else cout << "Invalid menu option. Please choose 0 to 2." << endl;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

void addReward() {
    string id = toUpper(getRequired("Reward ID: ", "Reward ID"));
    if (findReward(id) != -1) {
        throw runtime_error("Reward ID " + id + " already exists. Duplicate rejected.");
    }
    string name = getRequired("Reward name: ", "Reward name");
    int cost = getInt("Points needed: ");
    if (!between(cost, 1, 1000000)) {
        throw runtime_error("Points needed must be from 1 to 1000000.");
    }
    int stock = getInt("Stock available: ");
    if (!between(stock, 0, 1000000)) {
        throw runtime_error("Stock must be from 0 to 1000000.");
    }
    string tier = toUpper(getText("Minimum tier (press Enter for BRONZE): "));
    if (tier == "") {
        tier = "BRONZE";
    }
    if (!validTier(tier)) {
        throw runtime_error("Tier must be BRONZE, SILVER or GOLD.");
    }
    Reward r;
    r.id = id;
    r.name = name;
    r.cost = cost;
    r.stock = stock;
    r.minTier = tier;
    rewards.push_back(r);
    remember("Added reward " + id);
    cout << "Reward " << id << " added." << endl;
}

void showRewards() {
    if (rewards.size() == 0) {
        cout << "There are no rewards in the catalogue." << endl;
        return;
    }
    cout << left << setw(8) << "ID" << setw(20) << "Name" << right << setw(8) << "Points"
         << setw(8) << "Stock" << "  " << left << "Min tier" << endl;
    line('-', 55);
    for (int i = 0; i < rewards.size(); i++) {
        cout << left << setw(8) << rewards[i].id << setw(20) << rewards[i].name << right
             << setw(8) << rewards[i].cost << setw(8) << rewards[i].stock << "  " << left
             << rewards[i].minTier << endl;
    }
}

void changeStock() {
    string id = toUpper(getRequired("Reward ID: ", "Reward ID"));
    int i = findReward(id);
    if (i == -1) {
        throw runtime_error("Reward " + id + " not found.");
    }
    int stock = getInt("New stock: ");
    if (!between(stock, 0, 1000000)) {
        throw runtime_error("Stock must be from 0 to 1000000.");
    }
    rewards[i].stock = stock;
    remember("Stock of " + id + " changed");
    cout << "Stock of " << id << " is now " << stock << "." << endl;
}

void rewardMenu() {
    bool back = false;
    while (!back) {
        try {
            title("REWARD CATALOGUE", 50);
            cout << "1. Add reward" << endl;
            cout << "2. Show rewards" << endl;
            cout << "3. Change stock" << endl;
            cout << "0. Back" << endl;
            int choice = getInt("Enter choice: ");
            if (choice == 1) addReward();
            else if (choice == 2) showRewards();
            else if (choice == 3) changeStock();
            else if (choice == 0) back = true;
            else cout << "Invalid menu option. Please choose 0 to 3." << endl;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }

        points = requiredPoints[index];
        int balance = getBalance(customerID);

        if(balance < points)
        {
            cout << "Insufficient points!" << endl;
            cout << "Available Points: " << balance << endl;
            return;
        }

        cout << "Enter Redemption Date: ";
        cin.ignore();
        getline(cin, date);

       
        ofstream fout("Redemption.txt", ios::app);
        if(!fout)
        {
            cout << "Redemption file cannot be opened!" << endl;
            return;
        }

        fout << customerID << endl;
        fout << rewardID << endl;
        fout << rewardNames[index] << endl;
        fout << points << endl;
        fout << date << endl;
        fout.close();
        saveLedger(customerID, -points, date);
        cout << "Reward Redeemed Successfully!" << endl;
        cout << "Points Used: " << points << endl;
        cout << "Remaining Points: " << getBalance(customerID) << endl;
    }

    void recordAdjustment(string type, bool correction)
    {
        cout << "Enter Customer ID: ";
        cin >> customerID;

        string tier;
        bool active;

        if(!findCustomer(customerID, tier, active))
        {
            cout << "Customer not found!" << endl;
            return;
        }

        int referencePurchaseID = 0;
        cout << "Enter related Purchase ID (0 if not applicable): ";
        cin >> referencePurchaseID;

        cout << "Enter Points ";
        if(correction)
            cout << "(positive to add, negative to deduct): ";
        else
            cout << "to deduct: ";
        cin >> points;

        if(!correction && points <= 0)
        {
            cout << "Points must be positive!" << endl;
            return;
        }

        if(correction && points == 0)
        {
            cout << "Correction cannot be zero!" << endl;
            return;
        }

        int change = correction ? points : -points;
        int balance = getBalance(customerID);

        if(balance + change < 0)
        {
            cout<<"Insufficient points for this adjustment!"<<endl;
            cout<<"Available Points: "<<balance<<endl;
            return;
        }

        cout << "Enter Date: ";
        cin.ignore();
        getline(cin, date);

        cout << "Enter Reason: ";
        getline(cin, reason);

        saveLedger(customerID, change, date);
        saveAdjustment(type, customerID, referencePurchaseID, change, date, reason);

        cout << type << " recorded successfully!" << endl;
        cout << "New Points Balance: " << getBalance(customerID) << endl;
    }

    void pointsAdjustment()
    {
        int choice;

        cout << "\n1. Points Expiry" << endl;
        cout << "2. Points Correction" << endl;
        cout << "3. Points Reversal" << endl;
        cout << "4. Refund Points" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                recordAdjustment("Expiry", false);
                break;

            case 2:
                recordAdjustment("Correction", true);
                break;

            case 3:
                recordAdjustment("Reversal", false);
                break;

            case 4:
                recordAdjustment("Refund", false);
                break;

            default:
                cout << "Invalid Choice!" << endl;
        }
    }
};



int main()
{
  Customer First;
  LoyaltyRule rule;
  Redemption redeem;
  Purchase Product(rule);
  rule.loadRules();
  int choice;
     cout<<"-------------Customer Management------------------         "<<endl;
      cout<<"1. Register Customer"<<endl<<"2. Display Customers"<<endl<<"3. Search Customer"<<endl<<"4. Update Customer"<<endl;
      cout<<"5. Change Membership Status"<<endl<<"6. Change Membership Tier"<<endl;
      cout<<"---------- Reward Rule Configuration --------"<<endl;
      cout<<"7. Set Points Rule"<<endl;cout<<"8. Set Tier Multipliers"<<endl<<"9. Set Redemption Value"<<endl<<"10. Set Expiry Period"<<endl;
      cout<<"11. Add Reward"<<endl<<"12. Display Loyalty Rules"<<endl<<"13. Display Rewards"<<endl<<"14. Save Rules and Rewards"<<endl;
      cout<<"-------------Product Purchase-----------------"<<endl;
      cout<<"15. Record Purchase"<<endl<<"16. Display Purchases"<<endl<<"17. Display Points Ledger"<<endl;
      cout<<"18. Display Rewards"<<endl<<"19. Display Points Balance"<<endl<<"20. Redeem Reward"<<endl<<"21. Points Adjustment"<<endl;
      cout<<"22. Exit"<<endl;
      do{
      cout<<"Enter choice:";
      cin>>choice;
      switch(choice)
      {
        case 1:
          First.registerCustomer();  
          break;
        case 2:
          First.readCustomer();
          break;
        case 3:
          First.searchCustomer();
          break;
        case 4:
        case 5:
        case 6:
          First.manageCustomer();
          break;
        case 7:
          rule.setPointsRule();
          break;
        case 8:
          rule.tierMultiplier();
          break;
        case 9:
          rule.redemptionValues();
          break;
        case 10:
          rule.expiryPoints();
          break;
        case 11:
          rule.reward();
          break;
        case 12:
          rule.displayRules();
          break;
        case 13:
          rule.displayRewards();
          break;
        case 14:
          rule.saveRules();
          break;
        case 15:
          Product.recordPurchase();
          break;
        case 16:
          Product.displayPurchases();
          break;
        case 17:
          Product.displayPointsLedger();
          break; 
        case 18:
          redeem.displayRewards();
          break;
        case 19:
          redeem.displayBalance();
          break;
        case 20:
          redeem.redeemReward();
          break;
        case 21:
          redeem.pointsAdjustment();
          break;      
        case 22:
          cout<<"Exit";
          break;  
          default:
            cout<<"Invalid Choice"<<endl; 
      }
  }while(choice!=22);
  return 0;
}