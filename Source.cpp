#include <iostream>
#include<fstream>
#include <string>
#include<typeinfo>
using namespace std;
#define MAXEM 50
class manager;
class scientist;
class labour;

enum employee_type { tmanager, tscientist, tlaborer };

    // ===================== BASE CLASS: EMPLOYEE =====================
class employee {
protected:
    int eno;
    string ename, ecnic;
    
   
public:
    static int n;     
    employee(int n1 = 0, string n2 = "", string n3 = "")
        : eno(n1), ename(n2), ecnic(n3) { 
    }
    virtual void setter()=0;
    virtual void getter()=0;
    virtual bool isOutstanding()
    {
        return false;
    }
    virtual int getSalary() {
        return -1;
    }
    virtual employee_type get_type();
   
};
      void employee::setter() {
        cout << "Enter Employee Number: ";
        cin >> eno;
        cin.ignore();

        cout << "Enter Employee Name: ";
        getline(cin, ename);

        cout << "Enter Employee CNIC: ";
        getline(cin, ecnic);
    }

     void employee::getter() {
        cout << "\nEmployee Number : " << eno << endl;
        cout << "Employee Name   : " << ename << endl;
        cout << "Employee CNIC   : " << ecnic << endl;
    }
    
    
     



// ===================== BASE CLASS: STUDENT =====================
class student {
protected:
    string regno;
    float cgpa;
    string degree;

public:
    student() : regno(""), cgpa(0.0), degree("") {}

    virtual void Stsetter() {
        cout << "======Academic Detail====== " << endl;
        cout << "Enter Registration Number: ";
        getline(cin, regno);

        cout << "Enter CGPA: ";
        cin >> cgpa;
        cin.ignore();

        cout << "Enter Degree: ";
        getline(cin, degree);
    }

    virtual void Stgetter() {
        cout << "======Academic Detail====== " << endl;
        cout << "Registration No : " << regno << endl;
        cout << "CGPA            : " << cgpa << endl;
        cout << "Degree          : " << degree << endl;
    }
};
//======================Base Class:Accounts==========================
class accounts {
protected:
    int personno;
    int salary;
public:
    void acsetter();
    void acgetter();
    int getSalary() {
        return salary;
    }
};
void accounts::acsetter(){
    cout << "Enter the personal account No" << endl;
    cin >> personno;
    cout << "Enter the salary of employee" << endl;
    cin >> salary;
}
void accounts::acgetter() {
    cout << "Account No" << "#" << personno;
    cout << "Salary" << "#" << salary;
}


// ===================== DERIVED CLASS: MANAGER =====================
class manager : public employee, public student,public accounts {
private:
    string designation;
    float dues;
    //bool outstanding;

public:
    manager() : employee(), student(),
        designation("Manager"),dues(0)  {
    }
    bool isOutstanding() override {
        return (cgpa >= 3.5);
    }
    int getSalary() override {
        return accounts::getSalary();
    }
    void setter() {
        cout << "\n=== Enter Manager Details ===\n";
       employee:: setter();
        Stsetter();
        acsetter();


        cout << "=====Official Detail======" << endl;
        cin.ignore();
        cout << "Enter Designation: ";
        getline(cin, designation);

        cout << "Enter Dues: ";
        cin >> dues;
        cin.ignore();
      }

    void getter() {
        cout << "\n--- Manager Information ---\n";
       employee:: getter();
        Stgetter();
        acgetter();
        cout << endl;
        cout << "=====Official Detail======" << endl;
        cout << "Designation     : " << designation << endl;
        cout << "Dues            : " << dues << endl;
        cout << "Status          : " << (isOutstanding() ? "Outstanding" : "Not Outstanding") << endl;
    }
   
};

// ===================== DERIVED CLASS: SCIENTIST =====================
class scientist : public employee, public student,public accounts {
private:
    string field;
    int publications;
  

public:
    scientist() : employee(), student(),
        field(""), publications(0) {
    }
    bool isOutstanding() override {
        return (publications >= 5);
    }
    int getSalary() override {
        return accounts::getSalary();
    }
    void setter() {
        cout << "\n=== Enter Scientist Details ===\n";
        employee::setter();
        Stsetter();
        acsetter();
        cout << "Enter Field: ";
        getline(cin, field);

        cout << "Enter Publications: ";
        cin >> publications;

      
    }

   

    void getter() {
        cout << "\n--- Scientist Information ---\n";
       employee:: getter();
        Stgetter();
        acgetter();

        cout << "Field           : " << field << endl;
        cout << "Publications    : " << publications << endl;
        cout << "Status          : " << (isOutstanding() ? "Outstanding" : "Not Outstanding") << endl;
    } 
};

// ===================== DERIVED CLASS: LABOUR =====================
class labour : public employee, public accounts {
private:
    char shift;
    float hrRate, hours;

public:
    labour() : shift('M'), hrRate(0), hours(0) {}

    int getSalary() override {
        return accounts::getSalary();
    }

    void setter() override {
        employee::setter();
        acsetter();
        cout << "Enter Shift: ";
        cin >> shift;
        cout << "Hourly Rate: ";
        cin >> hrRate;
        cout << "Hours: ";
        cin >> hours;
        cin.ignore();
    }

    void getter() override {
        employee::getter();
        acgetter();
        cout << "\nShift: " << shift;
    }
};
// ---------- IDENTIFY OBJECT TYPE ----------
employee_type employee::get_type() {
    if (typeid(*this) == typeid(manager))
        return tmanager;
    else if (typeid(*this) == typeid(scientist))
        return tscientist;
    else if (typeid(*this) == typeid(labour))
        return tlaborer;
    else {
        cout << "Unknown type";
        exit(1);
    }
}


// ===================== MAIN =====================
int main() {
    const int MAX = 50;
    employee* eptr[MAX];
    int n = 0;
    int choice;

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Create Manager\n";
        cout << "2. Create Scientist\n";
        cout << "3. Create Labour\n";
        cout << "4. Display All\n";
        cout << "5. Display only Outstandings\n";
        cout << "6. Count Outstanding\n";
        cout << "7.Count and Display Stats\n";
        cout << "8.Count the employee salary >50k\n";
        cout << "9.Save to Disk \n";
        cout << "10.Load from Disk\n";
        cout << "11. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;


        switch (choice) {
        case 1:
            eptr[n] = new manager;
            eptr[n]->setter();
            n++;
            break;

        case 2:

            eptr[n] = new scientist;
            eptr[n]->setter();
            n++;

            break;

        case 3:
            eptr[n] = new labour;
            eptr[n]->setter();
            n++;
            break;

        case 4:
            cout << "\n--- All Employees ---\n";
            for (int i = 0; i < n; i++) {
                eptr[i]->getter();
                cout << endl;
            }
            break;
        case 5: {
            cout << "\n--- Outstanding Employees ---\n";
            bool found = false;

            for (int i = 0; i < n; i++) {
                if (eptr[i]->isOutstanding()) {
                    eptr[i]->getter();   // polymorphic call
                    cout << endl;
                    found = true;
                }
            }

            if (!found) {
                cout << "No outstanding employee found.\n";
            }
            break;
        }

        case 6: {
            int count = 0;
            for (int i = 0; i < n; i++) {
                if (eptr[i]->isOutstanding())
                    count++;
            }
            cout << "Total Outstanding Employees: " << count << endl;
            break;
        }
        case 7: {
            int mgr = 0, sci = 0, lab = 0;

            for (int i = 0; i < n; i++) {
                if (typeid(*eptr[i]) == typeid(manager))
                    mgr++;
                else if (typeid(*eptr[i]) == typeid(scientist))
                    sci++;
                else if (typeid(*eptr[i]) == typeid(labour))
                    lab++;
            }

            cout << "\n--- Employee Statistics ---\n";
            cout << "Total Managers   : " << mgr << endl;
            cout << "Total Scientists : " << sci << endl;
            cout << "Total Labourers  : " << lab << endl;
            break;
        }
        case 8:
        {
            int count = 0;

            cout << "\n--- Employees with Salary > 50,000 ---\n";

            for (int i = 0; i < n; i++) {
                if (eptr[i]->getSalary() > 50000) {
                    eptr[i]->getter();
                    cout << endl;
                    count++;
                }
            }

            cout << "Total Employees with Salary > 50,000: "
                << count << endl;
            break;

        }

       

        case 9://Save Data to Disk
        {

            ofstream outfile("employee.dat.txt", ios::binary | ios::trunc);
            if (!outfile) {
                cout << "File open error\n";
                exit(-1);
            }

            

            for (int i = 0; i < n; i++) {
                employee_type etype = eptr[i]->get_type();
                outfile.write((char*)&etype, sizeof(etype));

                int size;
                if (etype == tmanager) size = sizeof(manager);
                else if (etype == tscientist) size = sizeof(scientist);
                else size = sizeof(labour);

                outfile.write((char*)eptr[i], size);
            }
            outfile.close();
        }
        break;
        
    
        
        case 10://read data from disk
        {
            ifstream infile("employee.dat.txt", ios::binary);
            if (!infile) {
                cout << "File open error\n";
                exit(-1);
            }

            n = 0;
            employee_type etype;

            while (true) {
                infile.read((char*)&etype, sizeof(etype));
                if (infile.eof()) break;

                int size;
                if (etype == tmanager) {
                    eptr[n] = new manager;
                    size = sizeof(manager);
                }
                else if (etype == tscientist) {
                    eptr[n] = new scientist;
                    size = sizeof(scientist);
                }
                else {
                    eptr[n] = new labour;
                    size = sizeof(labour);
                }

                infile.read((char*)eptr[n], size);
                n++;
            }

            cout << "Reading " << n << " employees\n";
            infile.close();
            break;
        }

        case 11:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }
    } while (choice != 11);



    return 0;
}
