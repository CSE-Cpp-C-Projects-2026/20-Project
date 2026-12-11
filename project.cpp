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

class Customer {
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
        : id(i), 
        name(n), 
        contact(c), 
        joinDate(d), 
        tier(t), 
        active(true), 
        totalSpent(0), 
        points(0) {
        count++;
    }

   
    Customer(const Customer &other)
        : id(other.id), 
        name(other.name), 
        contact(other.contact), 
        joinDate(other.joinDate),
        tier(other.tier), 
        active(other.active), 
        totalSpent(other.totalSpent), 
        points(other.points) {
    }
    ~Customer() {
    }
    static int getCount() { 
        return count; 
    }
    string getId() { 
        return id; }
    string getName() { 
        return name; }
    string getContact() { 
        return contact; }
    string getJoinDate() { 
        return joinDate; }
    string getTier() { 
        return tier; }
    bool isActive() { 
        return active; }
    double getTotalSpent() { 
        return totalSpent; }
    int getPoints() { 
        return points; }
    void setName(string n) { 
        this->name = n; }
    void setContact(string c) { 
        this->contact = c; }
    void setTier(string t) { 
        this->tier = t; }
    void setActive(bool a) { 
        this->active = a; }
    void setTotalSpent(double s) { 
        this->totalSpent = s; }
    void setPoints(int p) { 
        this->points = p; }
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

bool validCustomerID(string id) {
    if (id == "") {
        return false;
    }

    for (int i = 0; i < id.length(); i++) {
        if (id[i] < '0' || id[i] > '9') {
            return false;
        }
    }

    return true;
}

bool validName(string name) {
    if (name == "") {
        return false;
    }

    for (int i = 0; i < name.length(); i++) {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z') ||
              name[i] == ' ')) {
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

void checkRules(Rules r) {
    if (r.spendUnit <= 0) throw runtime_error("Spend amount must be more than 0.");
    if (r.pointsPerUnit <= 0) throw runtime_error("Points per spend amount must be more than 0.");
    if (r.bronzeMult <= 0 || r.silverMult <= 0 || r.goldMult <= 0) {
        throw runtime_error("Multipliers must be more than 0.");
    }
    if (r.bronzeMult > r.silverMult || r.silverMult > r.goldMult) {
        throw runtime_error("Multipliers are contradictory. Need BRONZE <= SILVER <= GOLD.");
    }
    if (r.pointValue <= 0) throw runtime_error("Point value must be more than 0.");
    if (!between(r.expiryDays, 1, 3650)) throw runtime_error("Expiry days must be from 1 to 3650.");
    if (r.silverLimit <= 0) throw runtime_error("SILVER limit must be more than 0.");
    if (r.goldLimit <= r.silverLimit) throw runtime_error("GOLD limit must be more than SILVER limit.");
}

Tier* makeTier(string name) {
    if (name == "BRONZE") return new BronzeTier(rules.bronzeMult);
    if (name == "SILVER") return new SilverTier(rules.silverMult);
    if (name == "GOLD") return new GoldTier(rules.goldMult);
    throw runtime_error("Unknown tier " + name);
}


int normalPoints(double eligible, double multiplier) 
{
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
    if (showMessages) {
        cout << "Loaded: " << customers.size() << " customers, " << purchases.size()
             << " purchases, " << ledger.size() << " ledger lines." << endl;
    }


    waitingList = queue<string>();
    for (int i = 0; i < redemptions.size(); i++) {
        if (redemptions[i].status == "PENDING") {
            waitingList.push(redemptions[i].id);
        }
    }
    refreshAllPoints();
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
    string id = getRequired("Customer ID: ", "Customer ID");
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
    if (!validCustomerID(id)) {
        throw runtime_error("Customer ID must contain only numbers.");
    }
    string name = getRequired("Name: ", "Name");
    if (!validName(name)) {
        throw runtime_error("Name must contain only alphabets and spaces.");
    }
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
    if (!validCustomerID(id)) {
        throw runtime_error("Customer ID must contain only numbers.");
    }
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
    if (name != "" && !validName(name)) {
        throw runtime_error("Name must contain only alphabets and spaces.");
    }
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
    } 
    else if (choice == 2) {
        string status = toUpper(getRequired("Status (ACTIVE/INACTIVE): ", "Status"));
        if (status != "ACTIVE" && status != "INACTIVE") throw runtime_error("Status must be ACTIVE or INACTIVE.");
        showCustomers(sameStatus, status);
    } 
    else {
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
    }
}


void recordPurchase() {
    string pid = toUpper(getRequired("Purchase ID: ", "Purchase ID"));
    if (findPurchase(pid) != -1) {
        throw runtime_error("Purchase " + pid + " is already recorded. Duplicate blocked.");
    }
    string cid = toUpper(getRequired("Customer ID: ", "Customer ID"));
    int ci = findCustomer(cid);
    if (ci == -1) {
        throw runtime_error("Customer " + cid + " not found. Purchase rejected.");
    }
    if (!customers[ci].isActive()) {
        throw runtime_error("Customer " + cid + " is INACTIVE. Activate the membership first.");
    }
    double bill = getDouble("Bill amount: ");
    if (bill <= 0 || bill > 10000000) {
        throw runtime_error("Bill amount must be more than 0 and at most 10000000.");
    }
    double eligible = getDouble("Eligible amount (part of bill that earns points): ");
    if (eligible < 0 || eligible > bill) {
        throw runtime_error("Eligible amount must be between 0 and the bill amount.");
    }
    string date = getDate("Purchase date (YYYY-MM-DD): ");
    cout << "1. Normal points   2. Double points offer" << endl;
    int mode = getInt("Choose: ");
    int (*calculate)(double, double) = NULL;         
    if (mode == 1) calculate = normalPoints;
    else if (mode == 2) calculate = doublePoints;
    else throw runtime_error("Please choose 1 or 2.");

    Tier *t = makeTier(customers[ci].getTier());     
    int points = calculate(eligible, t->multiplier);
    delete t;

    Purchase p;
    p.id = pid;
    p.custId = cid;
    p.bill = bill;
    p.eligible = eligible;
    p.date = date;
    p.points = points;
    p.refunded = 0;
    p.pointsBack = 0;
    p.status = "COMPLETED";
    purchases.push_back(p);

    if (points > 0) {
        addLedger(cid, pid, "EARN", points, points, date, addDays(date, rules.expiryDays), "Purchase " + pid);
    }
    customers[ci] += bill;                          
    updateTier(customers[ci]);
    refreshPoints(cid);
    remember("Purchase " + pid + " recorded for " + cid);
    cout << "Purchase recorded. Points earned: " << points << ". Tier: " << customers[ci].getTier()
         << ". Balance: " << customers[ci].getPoints() << endl;
}

void showPurchases(string from, string to, string status) {
    int shown = 0;
    cout << left << setw(8) << "ID" << setw(8) << "Cust" << right << setw(11) << "Bill" << setw(11) << "Eligible"
         << "  " << left << setw(12) << "Date" << right << setw(7) << "Points" << setw(11) << "Refunded"
         << "  " << left << "Status" << endl;
    line();
    for (int i = 0; i < purchases.size(); i++) {
        if (purchases[i].date < from || purchases[i].date > to) continue;
        if (status != "" && purchases[i].status != status) continue;
        cout << left << setw(8) << purchases[i].id << setw(8) << purchases[i].custId << right
             << setw(11) << purchases[i].bill << setw(11) << purchases[i].eligible << "  " << left
             << setw(12) << purchases[i].date << right << setw(7) << purchases[i].points
             << setw(11) << purchases[i].refunded << "  " << left << purchases[i].status << endl;
        shown++;
    }
    if (shown == 0) {
        cout << "No purchases match." << endl;
    }
}

void filterPurchases() {
    string from = getDate("From date (YYYY-MM-DD): ");
    string to = getDate("To date (YYYY-MM-DD): ");
    if (from > to) {
        throw runtime_error("'From' date cannot be after 'To' date.");
    }
    string status = toUpper(getText("Status (COMPLETED/PARTIALLY_REFUNDED/REFUNDED, Enter for all): "));
    showPurchases(from, to, status);
}

void purchaseMenu() {
    bool back = false;
    while (!back) {
        try {
            title("PURCHASES", 50);
            cout << "1. Record purchase" << endl;
            cout << "2. List all purchases" << endl;
            cout << "3. Filter purchases" << endl;
            cout << "0. Back" << endl;
            int choice = getInt("Enter choice: ");
            if (choice == 1) recordPurchase();
            else if (choice == 2) showPurchases("0000-00-00", "9999-99-99", "");
            else if (choice == 3) filterPurchases();
            else if (choice == 0) back = true;
            else cout << "Invalid menu option. Please choose 0 to 3." << endl;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}



void requestRedemption() {
    string rid = toUpper(getRequired("Redemption ID: ", "Redemption ID"));
    if (findRedemption(rid) != -1) {
        throw runtime_error("Redemption " + rid + " already exists. Duplicate blocked.");
    }
    string cid = toUpper(getRequired("Customer ID: ", "Customer ID"));
    int ci = findCustomer(cid);
    if (ci == -1) {
        throw runtime_error("Customer " + cid + " not found. Redemption rejected.");
    }
    if (!customers[ci].isActive()) {
        throw runtime_error("Customer " + cid + " is INACTIVE.");
    }
    string wid = toUpper(getRequired("Reward ID: ", "Reward ID"));
    int ri = findReward(wid);
    if (ri == -1) {
        throw runtime_error("Reward " + wid + " not found. Redemption rejected.");
    }
    string date = getDate("Redemption date (YYYY-MM-DD): ");

    // checks: stock, tier, points
    if (rewards[ri].stock <= 0) {
        throw runtime_error("Reward " + wid + " is out of stock.");
    }
    if (tierRank(customers[ci].getTier()) < tierRank(rewards[ri].minTier)) {
        throw runtime_error("Customer tier is too low. This reward needs " + rewards[ri].minTier + ".");
    }
    int available = validPoints(cid, date);
    if (available < rewards[ri].cost) {
        throw runtime_error("Not enough valid points. Needed " + to_string(rewards[ri].cost) +
                            ", available " + to_string(available) + ".");
    }

    usePoints(cid, rewards[ri].cost, date);
    addLedger(cid, rid, "REDEEM", -rewards[ri].cost, 0, date, date, "Redeemed " + rewards[ri].name);
    rewards[ri].stock--;

    Redemption r;
    r.id = rid;
    r.custId = cid;
    r.rewardId = wid;
    r.points = rewards[ri].cost;
    r.date = date;
    r.status = "PENDING";
    redemptions.push_back(r);
    waitingList.push(rid);                           
    refreshPoints(cid);
    remember("Redemption " + rid + " requested by " + cid);
    cout << "Redemption " << rid << " is PENDING. Position in queue: " << waitingList.size()
         << ". Points left: " << customers[ci].getPoints() << endl;
}

void processNext() {
    if (waitingList.empty()) {
        cout << "No pending redemptions in the queue." << endl;
        return;
    }
    string rid = waitingList.front();
    waitingList.pop();
    int i = findRedemption(rid);
    if (i == -1) {
        throw runtime_error("Queue has unknown redemption " + rid);
    }
    if (redemptions[i].status != "PENDING") {
        throw runtime_error("Redemption " + rid + " is already " + redemptions[i].status +
                            ". Duplicate processing blocked.");
    }
    redemptions[i].status = "COMPLETED";
    remember("Redemption " + rid + " completed");
    cout << "Redemption " << rid << " COMPLETED (customer " << redemptions[i].custId
         << ", reward " << redemptions[i].rewardId << ")." << endl;
}

void processAll() {
    if (waitingList.empty()) {
        cout << "No pending redemptions in the queue." << endl;
        return;
    }
    while (!waitingList.empty()) {
        processNext();                             
    }
}

void cancelRedemption() {
    string rid = toUpper(getRequired("Redemption ID to cancel: ", "Redemption ID"));
    int i = findRedemption(rid);
    if (i == -1) {
        throw runtime_error("Redemption " + rid + " not found.");
    }
    if (redemptions[i].status != "PENDING") {
        throw runtime_error("Not allowed: redemption " + rid + " is " + redemptions[i].status +
                            ". Only PENDING can be cancelled.");
    }
    string date = getDate("Cancellation date (YYYY-MM-DD): ");
    string reason = getRequired("Reason: ", "Reason");

    redemptions[i].status = "CANCELLED";
    int ri = findReward(redemptions[i].rewardId);
    if (ri != -1) {
        rewards[ri].stock++;                       
    }
    int pts = redemptions[i].points;
    addLedger(redemptions[i].custId, rid, "REVERSAL", pts, pts, date, addDays(date, rules.expiryDays), reason);

    queue<string> newList;
    while (!waitingList.empty()) {
        string x = waitingList.front();
        waitingList.pop();
        if (x != rid) {
            newList.push(x);
        }
    }
    waitingList = newList;

    refreshPoints(redemptions[i].custId);
    remember("Redemption " + rid + " cancelled");
    cout << "Redemption " << rid << " cancelled. " << pts << " points returned, stock restored." << endl;
}

void showRedemptions(string status) {
    int shown = 0;
    cout << left << setw(8) << "ID" << setw(8) << "Cust" << setw(8) << "Reward" << right << setw(8) << "Points"
         << "  " << left << setw(12) << "Date" << "Status" << endl;
    line('-', 55);
    for (int i = 0; i < redemptions.size(); i++) {
        if (status != "" && redemptions[i].status != status) continue;
        cout << left << setw(8) << redemptions[i].id << setw(8) << redemptions[i].custId
             << setw(8) << redemptions[i].rewardId << right << setw(8) << redemptions[i].points
             << "  " << left << setw(12) << redemptions[i].date << redemptions[i].status << endl;
        shown++;
    }
    if (shown == 0) {
        cout << "No redemptions match." << endl;
    }
}

void showQueue() {
    if (waitingList.empty()) {
        cout << "The waiting queue is empty." << endl;
        return;
    }
    queue<string> copy = waitingList;               
    int position = 1;
    while (!copy.empty()) {
        cout << position << ". " << copy.front() << endl;
        copy.pop();
        position++;
    }
}

void redemptionMenu() {
    bool back = false;
    while (!back) {
        try {
            title("REDEMPTION", 50);
            cout << "1. Request redemption" << endl;
            cout << "2. Process next waiting redemption" << endl;
            cout << "3. Process all waiting redemptions" << endl;
            cout << "4. Cancel pending redemption" << endl;
            cout << "5. List redemptions" << endl;
            cout << "6. Show waiting queue" << endl;
            cout << "0. Back" << endl;
            int choice = getInt("Enter choice: ");
            if (choice == 1) requestRedemption();
            else if (choice == 2) processNext();
            else if (choice == 3) processAll();
            else if (choice == 4) cancelRedemption();
            else if (choice == 5) showRedemptions(toUpper(getText("Status (PENDING/COMPLETED/CANCELLED, Enter for all): ")));
            else if (choice == 6) showQueue();
            else if (choice == 0) back = true;
            else cout << "Invalid menu option. Please choose 0 to 6." << endl;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

void expirePoints() {
    string date = getDate("Expire points as on date (YYYY-MM-DD): ");
    int lines = 0;
    int lost = 0;
    int old = ledger.size();                       
    for (int i = 0; i < old; i++) {
        if (ledger[i].left > 0 && ledger[i].expiry < date) {
            int points = ledger[i].left;
            string cid = ledger[i].custId;
            string ref = ledger[i].refId;
            ledger[i].left = 0;
            addLedger(cid, ref, "EXPIRE", -points, 0, date, date, "Points expired");
            lines++;
            lost = lost + points;
        }
    }
    refreshAllPoints();
    remember("Expiry run: " + to_string(lost) + " points expired");
    if (lines == 0) {
        cout << "No points expire on " << date << "." << endl;
    } else {
        cout << lines << " ledger line(s) expired, " << lost << " points removed." << endl;
    }
}

void correctPoints() {
    string cid = toUpper(getRequired("Customer ID: ", "Customer ID"));
    int ci = findCustomer(cid);
    if (ci == -1) {
        throw runtime_error("Customer " + cid + " not found.");
    }
    int pts = getInt("Points to correct (+ add, - remove): ");
    if (pts == 0 || !between(pts, -100000, 100000)) {
        throw runtime_error("Points must be from -100000 to 100000 and not 0.");
    }
    string date = getDate("Date (YYYY-MM-DD): ");
    string reason = getRequired("Reason: ", "Reason");
    if (pts > 0) {
        addLedger(cid, "MANUAL", "CORRECT", pts, pts, date, addDays(date, rules.expiryDays), reason);
    } else {
        int need = -pts;
        if (validPoints(cid, date) < need) {
            throw runtime_error("Rejected: balance would go below zero (valid points: " +
                                to_string(validPoints(cid, date)) + ").");
        }
        usePoints(cid, need, date);
        addLedger(cid, "MANUAL", "CORRECT", pts, 0, date, date, reason);
    }
    refreshPoints(cid);
    remember("Correction of " + to_string(pts) + " points for " + cid);
    cout << "Correction saved. New balance: " << customers[ci].getPoints() << endl;
}

void refundPurchase() {
    string pid = toUpper(getRequired("Purchase ID to refund: ", "Purchase ID"));
    int pi = findPurchase(pid);
    if (pi == -1) {
        throw runtime_error("Purchase " + pid + " not found.");
    }
    if (purchases[pi].status == "REFUNDED") {
        throw runtime_error("Purchase " + pid + " is already fully REFUNDED. Duplicate refund blocked.");
    }
    double outstanding = purchases[pi].bill - purchases[pi].refunded;
    cout << "Amount still refundable: ";
    show(outstanding);
    cout << endl;
    double amount = getDouble("Refund amount: ");
    if (amount <= 0) {
        throw runtime_error("Refund amount must be more than 0.");
    }
    if (amount > outstanding + 0.001) {
        throw runtime_error("Refund amount is more than the refundable balance.");
    }
    string date = getDate("Refund date (YYYY-MM-DD): ");
    string reason = getRequired("Reason: ", "Reason");
    int pointsLeft = purchases[pi].points - purchases[pi].pointsBack;
    int want = 0;
    if (amount >= outstanding - 0.001) {
        want = pointsLeft;                          
    } 
    else {
        want = (int)(purchases[pi].points * amount / purchases[pi].bill + 0.5);
        if (want > pointsLeft) want = pointsLeft;
    }
    string cid = purchases[pi].custId;
    int available = validPoints(cid, date);
    int taken = want;
    if (available < want) {
        taken = available;                          
    }
    if (taken > 0) {
        usePoints(cid, taken, date);
        string note = reason;
        if (taken < want) {
            note = note + " (short by " + to_string(want - taken) + " points, already used)";
        }
        addLedger(cid, pid, "REFUND", -taken, 0, date, date, note);
    }
    purchases[pi].refunded = purchases[pi].refunded + amount;
    purchases[pi].pointsBack = purchases[pi].pointsBack + want;
    if (purchases[pi].bill - purchases[pi].refunded < 0.001) {
        purchases[pi].status = "REFUNDED";
    } else {
        purchases[pi].status = "PARTIALLY_REFUNDED";
    }
    int ci = findCustomer(cid);
    if (ci != -1) {
        customers[ci] += -amount;                    
        updateTier(customers[ci]);
    }
    refreshPoints(cid);
    remember("Refund on " + pid);
    cout << "Refund recorded. Points taken back: " << taken << ". Status: " << purchases[pi].status
         << ". Refundable balance left: ";
    show(purchases[pi].bill - purchases[pi].refunded);
    cout << endl;
}

void showLedger() {
    string cid = toUpper(getRequired("Customer ID: ", "Customer ID"));
    if (findCustomer(cid) == -1) {
        throw runtime_error("Customer " + cid + " not found.");
    }
    int shown = 0;
    cout << left << setw(5) << "No" << setw(10) << "Type" << setw(8) << "Ref" << right << setw(8) << "Points"
         << setw(8) << "Unused" << "  " << left << setw(12) << "Date" << setw(12) << "Expiry" << "Reason" << endl;
    line();
    for (int i = 0; i < ledger.size(); i++) {
        if (ledger[i].custId != cid) continue;
        cout << left << setw(5) << ledger[i].no << setw(10) << ledger[i].type << setw(8) << ledger[i].refId
             << right << setw(8) << ledger[i].points << setw(8) << ledger[i].left << "  " << left
             << setw(12) << ledger[i].date << setw(12) << ledger[i].expiry << ledger[i].reason << endl;
        shown++;
    }
    if (shown == 0) {
        cout << "No ledger lines for " << cid << "." << endl;
    }
}

void adjustmentMenu() {
    bool back = false;
    while (!back) {
        try {
            title("POINTS ADJUSTMENTS", 50);
            cout << "1. Expire old points" << endl;
            cout << "2. Correct points manually" << endl;
            cout << "3. Refund a purchase (full or partial)" << endl;
            cout << "4. View customer ledger" << endl;
            cout << "0. Back" << endl;
            int choice = getInt("Enter choice: ");
            if (choice == 1) expirePoints();
            else if (choice == 2) correctPoints();
            else if (choice == 3) refundPurchase();
            else if (choice == 4) showLedger();
            else if (choice == 0) back = true;
            else cout << "Invalid menu option. Please choose 0 to 4." << endl;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

void balanceReport() {
    if (customers.size() == 0) {
        cout << "No customers registered. Nothing to report." << endl;
        return;
    }
    string date = getDate("Show valid points as on date (YYYY-MM-DD): ");
    cout << left << setw(8) << "ID" << setw(16) << "Name" << setw(8) << "Tier" << right << setw(14)
         << "Ledger points" << setw(14) << "Valid points" << endl;
    line('-', 60);
    for (int i = 0; i < customers.size(); i++) {
        cout << left << setw(8) << customers[i].getId() << setw(16) << customers[i].getName()
             << setw(8) << customers[i].getTier() << right << setw(14) << customers[i].getPoints()
             << setw(14) << validPoints(customers[i].getId(), date) << endl;
    }
}

void tierReport() {
    if (customers.size() == 0) {
        cout << "No customers registered. Nothing to report." << endl;
        return;
    }
    vector<string> allTiers;
    for (int i = 0; i < customers.size(); i++) {
        allTiers.push_back(customers[i].getTier());
    }
    map<string, int> tierCount;                     
    for (int i = 0; i < 3; i++) {
        tierCount[tierNames[i]] = count(allTiers.begin(), allTiers.end(), tierNames[i]);   
    }
    cout << "Members in each tier:" << endl;
    for (map<string, int>::iterator it = tierCount.begin(); it != tierCount.end(); it++) {
        cout << "  " << it->first << " : " << it->second << endl;
    }
    for (int t = 2; t >= 0; t--) {
        cout << endl << tierNames[t] << " members:" << endl;
        int shown = 0;
        for (int i = 0; i < customers.size(); i++) {
            if (customers[i].getTier() == tierNames[t]) {
                cout << "  " << customers[i].getId() << "  " << customers[i].getName() << endl;
                shown++;
            }
        }
        if (shown == 0) {
            cout << "  (none)" << endl;
        }
    }
}

bool spentHigher(int a, int b) { return customers[a].getTotalSpent() > customers[b].getTotalSpent(); }
bool pointsHigher(int a, int b) { return customers[a].getPoints() > customers[b].getPoints(); }

void topCustomers() {
    if (customers.size() == 0) {
        cout << "No customers registered. Nothing to report." << endl;
        return;
    }
    cout << "1. Top by spending   2. Top by points" << endl;
    int choice = getInt("Choose: ");
    bool (*compare)(int, int) = NULL;               
    if (choice == 1) compare = spentHigher;
    else if (choice == 2) compare = pointsHigher;
    else throw runtime_error("Please choose 1 or 2.");
    int top = getInt("How many top customers: ");
    if (top < 1) {
        throw runtime_error("Number of customers must be at least 1.");
    }
    int n = customers.size();
    if (top > n) {
        top = n;
    }

    int *order = new int[n];                         
    for (int i = 0; i < n; i++) {
        *(order + i) = i;                            
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (compare(*(order + j + 1), *(order + j))) {
                int temp = *(order + j);
                *(order + j) = *(order + j + 1);
                *(order + j + 1) = temp;
            }
        }
    }
    cout << left << setw(6) << "Rank" << setw(8) << "ID" << setw(16) << "Name" << right << setw(12)
         << "Spent" << setw(8) << "Points" << endl;
    line('-', 50);
    for (int i = 0; i < top; i++) {
        int pos = *(order + i);
        cout << left << setw(6) << i + 1 << setw(8) << customers[pos].getId() << setw(16)
             << customers[pos].getName() << right << setw(12) << customers[pos].getTotalSpent()
             << setw(8) << customers[pos].getPoints() << endl;
    }
    delete[] order;                                 

    Customer best = customers[0];
    for (int i = 1; i < customers.size(); i++) {
        best = bigger(best, customers[i]);
    }
    cout << "Biggest spender: " << best.getName() << endl;

    vector<int> allPoints;
    for (int i = 0; i < customers.size(); i++) {
        allPoints.push_back(customers[i].getPoints());
    }
    vector<int>::iterator highest = max_element(allPoints.begin(), allPoints.end());   
    cout << "Highest points balance: " << *highest << endl;
}

void pointsReport() {
    if (ledger.size() == 0) {
        cout << "No ledger records yet. Nothing to report." << endl;
        return;
    }
    Total<int> earned, redeemed, expired, other;    
    int month[12][3];                                
    for (int m = 0; m < 12; m++) {
        for (int k = 0; k < 3; k++) {
            month[m][k] = 0;
        }
    }
    string year = getText("Year for month-wise table (press Enter to skip): ");
    for (int i = 0; i < ledger.size(); i++) {
        int m = stoi(ledger[i].date.substr(5, 2)) - 1;
        bool sameYear = (year != "" && ledger[i].date.substr(0, 4) == year);
        if (ledger[i].type == "EARN") {
            earned.add(ledger[i].points);
            if (sameYear) month[m][0] += ledger[i].points;
        } 
        else if (ledger[i].type == "REDEEM") {
            redeemed.add(-ledger[i].points);
            if (sameYear) month[m][1] += -ledger[i].points;
        } 
        else if (ledger[i].type == "EXPIRE") {
            expired.add(-ledger[i].points);
            if (sameYear) month[m][2] += -ledger[i].points;
        } 
        else {
            other.add(ledger[i].points);             
        }
    }
    int net = earned.getSum() - redeemed.getSum() - expired.getSum() + other.getSum();
    int ledgerSumAll = 0;
    for (int i = 0; i < ledger.size(); i++) {
        ledgerSumAll = ledgerSumAll + ledger[i].points;
    }
    cout << "Points earned        : " << earned.getSum() << " (" << earned.getTimes() << " entries)" << endl;
    cout << "Points redeemed      : " << redeemed.getSum() << " (" << redeemed.getTimes() << " entries)" << endl;
    cout << "Points expired       : " << expired.getSum() << " (" << expired.getTimes() << " entries)" << endl;
    cout << "Other adjustments    : " << other.getSum() << " (corrections, refunds, reversals)" << endl;
    cout << "Points in circulation: " << net << endl;
    if (net == ledgerSumAll) {
        cout << "Check: totals agree with the ledger." << endl;
    } else {
        cout << "Check: WARNING, totals do not agree!" << endl;
    }
    if (year != "") {
        cout << endl << "Month-wise table for " << year << ":" << endl;
        cout << left << setw(8) << "Month" << right << setw(10) << "Earned" << setw(10) << "Redeemed"
             << setw(10) << "Expired" << endl;
        for (int m = 0; m < 12; m++) {
            cout << left << setw(8) << m + 1 << right << setw(10) << month[m][0]
                 << setw(10) << month[m][1] << setw(10) << month[m][2] << endl;
        }
    }
}

void redemptionReport() {
    if (redemptions.size() == 0) {
        cout << "No redemptions recorded. Nothing to report." << endl;
        return;
    }
    map<string, int> perReward;                      
    int pending = 0, completed = 0, cancelled = 0;
    for (int i = 0; i < redemptions.size(); i++) {
        if (redemptions[i].status == "CANCELLED") {
            cancelled++;
        } else {
            if (redemptions[i].status == "PENDING") pending++;
            else completed++;
            perReward[redemptions[i].rewardId]++;
        }
    }
    cout << "Pending: " << pending << "  Completed: " << completed << "  Cancelled: " << cancelled << endl;
    cout << "Times each reward was redeemed (cancelled not counted):" << endl;
    for (map<string, int>::iterator it = perReward.begin(); it != perReward.end(); it++) {
        cout << "  " << it->first << " : " << it->second << endl;
    }
    cout << endl;
    showRedemptions("");
}

void exceptionReport() {
    int found = 0;
    cout << "Pending redemptions (oldest first):" << endl;
    queue<string> copy = waitingList;
    while (!copy.empty()) {
        cout << "  " << copy.front() << endl;
        copy.pop();
        found++;
    }
    cout << "Rewards with low stock (2 or less):" << endl;
    for (int i = 0; i < rewards.size(); i++) {
        if (rewards[i].stock <= 2) {
            cout << "  " << rewards[i].id << " " << rewards[i].name << " - stock " << rewards[i].stock << endl;
            found++;
        }
    }
    cout << "Inactive memberships:" << endl;
    for (int i = 0; i < customers.size(); i++) {
        if (!customers[i].isActive()) {
            cout << "  " << customers[i].getId() << " " << customers[i].getName() << endl;
            found++;
        }
    }
    if (found == 0) {
        cout << "Nothing to report. No pending, low stock or inactive records." << endl;
    }
}

void recentActions() {
    if (history.empty()) {
        cout << "No actions yet in this session." << endl;
        return;
    }
    stack<string> copy = history;                    
    int shown = 0;
    while (!copy.empty() && shown < 5) {
        cout << " - " << copy.top() << endl;         
        copy.pop();
        shown++;
    }
}

void reportMenu() {
    bool back = false;
    while (!back) {
        try {
            title("REPORTS", 50);
            cout << "1. Customer points balance" << endl;
            cout << "2. Tier-wise membership" << endl;
            cout << "3. Top customers" << endl;
            cout << "4. Points earned / redeemed / expired" << endl;
            cout << "5. Reward redemption report" << endl;
            cout << "6. Exception report" << endl;
            cout << "7. Recent actions" << endl;
            cout << "0. Back" << endl;
            int choice = getInt("Enter choice: ");
            if (choice == 1) balanceReport();
            else if (choice == 2) tierReport();
            else if (choice == 3) topCustomers();
            else if (choice == 4) pointsReport();
            else if (choice == 5) redemptionReport();
            else if (choice == 6) exceptionReport();
            else if (choice == 7) recentActions();
            else if (choice == 0) back = true;
            else cout << "Invalid menu option. Please choose 0 to 7." << endl;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

int main(){
    cout << fixed << setprecision(2);              
    setDefaultRules();
    loadAll(false);                                       
    bool running = true;
    while (running) {
        try {
            cout<<"-----LOYALTY & REWARDS SYSTEM-----"<<endl;
            cout << "1. Customers" << endl;
            cout << "2. Reward rules" << endl;
            cout << "3. Reward catalogue" << endl;
            cout << "4. Purchases" << endl;
            cout << "5. Redemption" << endl;
            cout << "6. Points adjustments" << endl;
            cout << "7. Reports" << endl;
            cout << "8. Save data" << endl;
            cout << "9. Load data" << endl;
            cout << "10. Binary file test" << endl;
            cout << "0. Save and exit" << endl;
            int choice = getInt("Enter your choice: ");
            if (choice == 1) customerMenu();
            else if (choice == 2) rulesMenu();
            else if (choice == 3) rewardMenu();
            else if (choice == 4) purchaseMenu();
            else if (choice == 5) redemptionMenu();
            else if (choice == 6) adjustmentMenu();
            else if (choice == 7) reportMenu();
            else if (choice == 8) saveAll();
            else if (choice == 9) loadAll(true);
            else if (choice == 10) binaryTest();
            else if (choice == 0) {
                saveAll();
                running = false;
            } else {
                cout << "Invalid menu option. Please choose 0 to 10." << endl;
            }
        } catch (int) {
            cout << endl << "Input ended. Saving and exiting." << endl;
            saveAll();
            running = false;
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
    cout << "Thank you for using the system." << endl;
    return 0;
}
