#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <fstream>

using namespace std;

template <typename T>
void systemAlert(T msg) {
    cout << "\n>>> [SYSTEM]: " << msg << " <<<" << endl;
}

class IComplaint {
public:
    virtual void display() const = 0;
    virtual string getDept() const = 0;
    virtual ~IComplaint() {}
};

class Complaint : public IComplaint {
private:
    string id, citizen, issue;
protected:
    string status;
    static int count;
public:
    Complaint(string id, string n, string iss)
        : id(id), citizen(n), issue(iss), status("PENDING") {
        count++;
    }

    static int getCount() {
        return count;
    }

    string getID() const {
        return id;
    }

    void update() {
        status = "IN-PROGRESS";
    }

    void update(string remarks) {
        status = "RESOLVED (" + remarks + ")";
    }

    bool operator==(const string& searchID) const {
        return this->id == searchID;
    }

    void display() const override {
        cout << left
             << setw(10) << id
             << setw(20) << getDept()
             << setw(15) << citizen
             << setw(25) << status
             << "| " << issue << endl;
    }

    string getFileData() const {
        return "ID: " + id +
               " | Dept: " + getDept() +
               " | Citizen: " + citizen +
               " | Issue: " + issue;
    }
};

int Complaint::count = 0;

class WaterDept : public Complaint {
public:
    using Complaint::Complaint;

    string getDept() const override {
        return "Water Supply";
    }
};

class ElectricityDept : public Complaint {
public:
    using Complaint::Complaint;

    string getDept() const override {
        return "Electricity/Grid";
    }
};

class RoadDept : public Complaint {
public:
    using Complaint::Complaint;

    string getDept() const override {
        return "PWD/Roads";
    }
};

class MunicipalityManager {
private:
    vector<Complaint*> db;

public:
    ~MunicipalityManager() {
        for (Complaint* ptr : db)
            delete ptr;
        db.clear();
    }

    void saveToFile(const Complaint* c) {
        ofstream outFile("complaints_log.txt", ios::app);

        if (outFile.is_open()) {
            outFile << c->getFileData() << endl;
            outFile.close();
        } else {
            throw runtime_error("Could not open file for logging!");
        }
    }

    void citizenPortal() {
        try {
            int type;
            string id, name, desc;

            cout << "\n--- LODGE NEW COMPLAINT ---" << endl;
            cout << "1. Water 2. Electricity 3. Roads\nSelect Dept: ";
            cin >> type;

            if (type < 1 || type > 3)
                throw invalid_argument("Invalid Dept Selection!");

            cout << "Ref ID: ";

            while (true) {
                cin >> id;

                bool exists = false;

                for (const auto& ptr : db) {
                    if (ptr->getID() == id) {
                        exists = true;
                        break;
                    }
                }

                if (exists) {
                    cout << "ID already exists! Please enter a unique Ref ID: ";
                } else {
                    break;
                }
            }

            cout << "Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Issue: ";
            getline(cin, desc);

            Complaint* newEntry = nullptr;

            if (type == 1)
                newEntry = new WaterDept(id, name, desc);
            else if (type == 2)
                newEntry = new ElectricityDept(id, name, desc);
            else
                newEntry = new RoadDept(id, name, desc);

            db.push_back(newEntry);
            saveToFile(newEntry);

            systemAlert<string>("Complaint Registered & Saved to complaints_log.txt");
        }
        catch (const exception& e) {
            cout << "\n[!] ERROR: " << e.what() << endl;
        }
    }

    void publicDashboard() const {
        cout << "\n" << string(95, '=') << endl;
        cout << " CITY MUNICIPAL COMPLAINT SYSTEM " << endl;
        cout << " Total Active Records: "
             << Complaint::getCount() << endl;
        cout << string(95, '=') << endl;

        cout << left
             << setw(10) << "ID"
             << setw(20) << "DEPARTMENT"
             << setw(15) << "CITIZEN"
             << setw(25) << "STATUS"
             << "| DESCRIPTION" << endl;

        cout << string(95, '-') << endl;

        for (const auto& ptr : db)
            ptr->display();

        cout << string(95, '=') << endl;
    }

    void adminPortal() {
        string search;

        cout << "\n--- ADMIN CONTROL PANEL ---" << endl;
        cout << "Enter ID: ";
        cin >> search;

        bool found = false;
        int act;

        cout << "1. In-Progress 2. Resolved\nChoice: ";
        cin >> act;

        string rem;

        if (act != 1) {
            cout << "Remarks: ";
            cin.ignore();
            getline(cin, rem);
        }

        for (auto& ptr : db) {
            if (*ptr == search) {
                found = true;

                if (act == 1) {
                    ptr->update();
                } else {
                    ptr->update(rem);
                }
            }
        }

        if (found) {
            systemAlert<string>("Status updated for " + search);
        } else {
            cout << "ID Not Found.\n";
        }
    }
};

int main() {
    MunicipalityManager city;
    int choice;

    while (true) {
        cout << "\n===============================" << endl;
        cout << " MUNICIPAL SERVICES PORTAL " << endl;
        cout << "===============================" << endl;

        cout << "1. Citizen (Lodge)\n"
             << "2. Public (Dashboard)\n"
             << "3. Admin (Update)\n"
             << "4. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1)
            city.citizenPortal();
        else if (choice == 2)
            city.publicDashboard();
        else if (choice == 3)
            city.adminPortal();
        else if (choice == 4)
            break;
    }

    return 0;
}