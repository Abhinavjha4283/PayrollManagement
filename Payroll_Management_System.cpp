#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

struct Employee {
    int id;
    string name;
    string department;
    double basicSalary;
    double hra;
    double da;
    double tax;
    double grossSalary;
    double netSalary;
};

// Compare employees by ID for sorting
bool compareById(const Employee &a, const Employee &b) {
    return a.id < b.id;
}

// Compare employees by net salary
bool compareBySalary(const Employee &a, const Employee &b) {
    return a.netSalary > b.netSalary;
}

class PayrollSystem {
private:
    vector<Employee> employees;
    queue<int> payrollQueue;
    unordered_map<string, vector<int>> departments;

    void calculateSalary(Employee &e) {
        e.hra = e.basicSalary * 0.20;
        e.da = e.basicSalary * 0.10;
        e.grossSalary = e.basicSalary + e.hra + e.da;
        e.tax = e.grossSalary * 0.05;
        e.netSalary = e.grossSalary - e.tax;
    }

    int findIndexById(int id) {
        // Binary search requires the vector to be sorted by ID.
        sort(employees.begin(), employees.end(), compareById);

        int low = 0;
        int high = (int)employees.size() - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (employees[mid].id == id)
                return mid;

            if (employees[mid].id < id)
                low = mid + 1;
            else
                high = mid - 1;
        }

        return -1;
    }

    void rebuildDepartmentMap() {
        departments.clear();

        for (const Employee &e : employees) {
            departments[e.department].push_back(e.id);
        }
    }

    void mergeBySalary(vector<Employee> &data, int left, int mid, int right) {
        vector<Employee> temp;
        int i = left, j = mid + 1;

        while (i <= mid && j <= right) {
            if (data[i].netSalary >= data[j].netSalary)
                temp.push_back(data[i++]);
            else
                temp.push_back(data[j++]);
        }

        while (i <= mid) temp.push_back(data[i++]);
        while (j <= right) temp.push_back(data[j++]);

        for (int k = 0; k < (int)temp.size(); k++)
            data[left + k] = temp[k];
    }

    void mergeSortBySalary(vector<Employee> &data, int left, int right) {
        if (left >= right)
            return;

        int mid = left + (right - left) / 2;
        mergeSortBySalary(data, left, mid);
        mergeSortBySalary(data, mid + 1, right);
        mergeBySalary(data, left, mid, right);
    }

public:
    void addEmployee() {
        Employee e;

        cout << "\nEnter Employee ID: ";
        cin >> e.id;

        if (findIndexById(e.id) != -1) {
            cout << "Employee ID already exists.\n";
            return;
        }

        cin.ignore();

        cout << "Enter Employee Name: ";
        getline(cin, e.name);

        cout << "Enter Department: ";
        getline(cin, e.department);

        cout << "Enter Basic Salary: ";
        cin >> e.basicSalary;

        if (e.basicSalary < 0) {
            cout << "Salary cannot be negative.\n";
            return;
        }

        calculateSalary(e);
        employees.push_back(e);

        departments[e.department].push_back(e.id);

        cout << "Employee added successfully.\n";
    }

    void displayAllEmployees() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        sort(employees.begin(), employees.end(), compareById);

        cout << "\n================ EMPLOYEE RECORDS ================\n";

        cout << left
             << setw(8) << "ID"
             << setw(22) << "Name"
             << setw(18) << "Department"
             << setw(14) << "Basic"
             << setw(14) << "Net Salary" << "\n";

        cout << string(76, '-') << "\n";

        cout << fixed << setprecision(2);

        for (const Employee &e : employees) {
            cout << left
                 << setw(8) << e.id
                 << setw(22) << e.name
                 << setw(18) << e.department
                 << setw(14) << e.basicSalary
                 << setw(14) << e.netSalary << "\n";
        }
    }

    void searchById() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        int id;
        cout << "\nEnter Employee ID: ";
        cin >> id;

        int index = findIndexById(id);

        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }

        Employee &e = employees[index];

        cout << "\n========== EMPLOYEE DETAILS ==========\n";
        cout << "Employee ID    : " << e.id << "\n";
        cout << "Name           : " << e.name << "\n";
        cout << "Department     : " << e.department << "\n";
        cout << fixed << setprecision(2);
        cout << "Basic Salary   : Rs. " << e.basicSalary << "\n";
        cout << "HRA            : Rs. " << e.hra << "\n";
        cout << "DA             : Rs. " << e.da << "\n";
        cout << "Gross Salary   : Rs. " << e.grossSalary << "\n";
        cout << "Tax            : Rs. " << e.tax << "\n";
        cout << "Net Salary     : Rs. " << e.netSalary << "\n";
    }

    void searchByName() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        cin.ignore();

        string name;
        cout << "\nEnter employee name: ";
        getline(cin, name);

        bool found = false;

        cout << "\n========== SEARCH RESULTS ==========\n";

        for (const Employee &e : employees) {
            if (e.name.find(name) != string::npos) {
                cout << "ID: " << e.id
                     << " | Name: " << e.name
                     << " | Department: " << e.department
                     << " | Net Salary: Rs. "
                     << fixed << setprecision(2)
                     << e.netSalary << "\n";

                found = true;
            }
        }

        if (!found)
            cout << "No employee found with that name.\n";
    }

    void sortBySalary() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        vector<Employee> ranked = employees;
        mergeSortBySalary(ranked, 0, (int)ranked.size() - 1);

        cout << "\n======= EMPLOYEES SORTED BY NET SALARY =======\n";

        cout << left
             << setw(8) << "ID"
             << setw(22) << "Name"
             << setw(18) << "Department"
             << setw(15) << "Net Salary" << "\n";

        cout << string(63, '-') << "\n";
        cout << fixed << setprecision(2);

        for (const Employee &e : ranked) {
            cout << left
                 << setw(8) << e.id
                 << setw(22) << e.name
                 << setw(18) << e.department
                 << setw(15) << e.netSalary << "\n";
        }
    }

    void highestPaid() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        auto it = max_element(
            employees.begin(),
            employees.end(),
            [](const Employee &a, const Employee &b) {
                return a.netSalary < b.netSalary;
            }
        );

        cout << "\n========== HIGHEST PAID EMPLOYEE ==========\n";
        cout << "ID         : " << it->id << "\n";
        cout << "Name       : " << it->name << "\n";
        cout << "Department : " << it->department << "\n";
        cout << fixed << setprecision(2);
        cout << "Net Salary : Rs. " << it->netSalary << "\n";
    }

    void lowestPaid() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        auto it = min_element(
            employees.begin(),
            employees.end(),
            [](const Employee &a, const Employee &b) {
                return a.netSalary < b.netSalary;
            }
        );

        cout << "\n========== LOWEST PAID EMPLOYEE ==========\n";
        cout << "ID         : " << it->id << "\n";
        cout << "Name       : " << it->name << "\n";
        cout << "Department : " << it->department << "\n";
        cout << fixed << setprecision(2);
        cout << "Net Salary : Rs. " << it->netSalary << "\n";
    }

    void displayDepartments() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        rebuildDepartmentMap();

        cout << "\n========== DEPARTMENT-WISE EMPLOYEES ==========\n";

        for (auto &entry : departments) {
            cout << "\nDepartment: " << entry.first << "\n";

            for (int id : entry.second) {
                int index = findIndexById(id);

                if (index != -1) {
                    cout << "  " << employees[index].id
                         << " - " << employees[index].name << "\n";
                }
            }
        }
    }

    void addToPayrollQueue() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        sort(employees.begin(), employees.end(), compareById);

        for (const Employee &e : employees)
            payrollQueue.push(e.id);

        cout << "\n"
             << employees.size()
             << " employees added to payroll processing queue.\n";
    }

    void processPayroll() {
        if (payrollQueue.empty()) {
            cout << "\nPayroll queue is empty.\n";
            cout << "Use option 9 to add employees to the queue first.\n";
            return;
        }

        cout << "\n========== PAYROLL PROCESSING ==========\n";

        while (!payrollQueue.empty()) {
            int id = payrollQueue.front();
            payrollQueue.pop();

            int index = findIndexById(id);

            if (index != -1) {
                cout << "Processing salary for "
                     << employees[index].name
                     << " (ID: " << id << ")"
                     << " -> Rs. "
                     << fixed << setprecision(2)
                     << employees[index].netSalary << "\n";
            }
        }

        cout << "\nPayroll processed successfully.\n";
    }

    bool saveToFile(const string &filename) {
        ofstream file(filename);
        if (!file)
            return false;

        for (const Employee &e : employees) {
            file << e.id << "|" << e.name << "|"
                 << e.department << "|" << e.basicSalary << "\n";
        }
        return true;
    }

    int loadFromFile(const string &filename) {
        ifstream file(filename);
        if (!file)
            return 0;

        employees.clear();
        payrollQueue = queue<int>();
        departments.clear();

        string line;
        int loaded = 0;

        while (getline(file, line)) {
            if (line.empty())
                continue;

            try {
                stringstream ss(line);
                string idText, name, department, salaryText;

                getline(ss, idText, '|');
                getline(ss, name, '|');
                getline(ss, department, '|');
                getline(ss, salaryText);

                Employee e;
                e.id = stoi(idText);
                e.name = name;
                e.department = department;
                e.basicSalary = stod(salaryText);
                calculateSalary(e);

                if (e.id > 0 && !e.name.empty() && !e.department.empty() && e.basicSalary >= 0) {
                    bool duplicate = false;
                    for (const Employee &existing : employees) {
                        if (existing.id == e.id) {
                            duplicate = true;
                            break;
                        }
                    }
                    if (!duplicate) {
                        employees.push_back(e);
                        loaded++;
                    }
                }
            }
            catch (...) {
                // Skip malformed records and continue loading valid data.
            }
        }

        sort(employees.begin(), employees.end(), compareById);
        rebuildDepartmentMap();
        return loaded;
    }

    void salarySlip() {
        if (employees.empty()) {
            cout << "\nNo employee records found.\n";
            return;
        }

        int id;
        cout << "\nEnter Employee ID: ";
        cin >> id;

        int index = findIndexById(id);

        if (index == -1) {
            cout << "Employee not found.\n";
            return;
        }

        Employee &e = employees[index];

        cout << "\n";
        cout << "========================================\n";
        cout << "             SALARY SLIP\n";
        cout << "========================================\n";
        cout << "Employee ID    : " << e.id << "\n";
        cout << "Employee Name  : " << e.name << "\n";
        cout << "Department     : " << e.department << "\n";
        cout << "----------------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "Basic Salary   : Rs. " << e.basicSalary << "\n";
        cout << "HRA (20%)      : Rs. " << e.hra << "\n";
        cout << "DA  (10%)      : Rs. " << e.da << "\n";
        cout << "Gross Salary   : Rs. " << e.grossSalary << "\n";
        cout << "Tax (5%)       : Rs. " << e.tax << "\n";
        cout << "----------------------------------------\n";
        cout << "NET SALARY     : Rs. " << e.netSalary << "\n";
        cout << "========================================\n";
    }
};

int main() {

    PayrollSystem payroll;
    const string filename = "employees.csv";
    int loaded = payroll.loadFromFile(filename);
    if (loaded > 0)
        cout << "Loaded " << loaded << " employee record(s) from " << filename << ".\n";
    int choice;

    while (true) {

        cout << "\n\n";
        cout << "============================================\n";
        cout << "          PAYROLL MANAGEMENT SYSTEM\n";
        cout << "============================================\n";
        cout << "1.  Add Employee\n";
        cout << "2.  Display All Employees\n";
        cout << "3.  Search Employee by ID\n";
        cout << "4.  Search Employee by Name\n";
        cout << "5.  Sort Employees by Salary\n";
        cout << "6.  Find Highest Paid Employee\n";
        cout << "7.  Find Lowest Paid Employee\n";
        cout << "8.  Display Department-wise Employees\n";
        cout << "9.  Add Employees to Payroll Queue\n";
        cout << "10. Process Payroll\n";
        cout << "11. Save Data\n";
        cout << "12. Generate Salary Slip\n";
        cout << "13. Exit\n";
        cout << "============================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            payroll.addEmployee();
            break;

        case 2:
            payroll.displayAllEmployees();
            break;

        case 3:
            payroll.searchById();
            break;

        case 4:
            payroll.searchByName();
            break;

        case 5:
            payroll.sortBySalary();
            break;

        case 6:
            payroll.highestPaid();
            break;

        case 7:
            payroll.lowestPaid();
            break;

        case 8:
            payroll.displayDepartments();
            break;

        case 9:
            payroll.addToPayrollQueue();
            break;

        case 10:
            payroll.processPayroll();
            break;

        case 11:
            if (payroll.saveToFile(filename))
                cout << "\nData saved successfully to " << filename << ".\n";
            else
                cout << "\nCould not save data.\n";
            break;

        case 12:
            payroll.salarySlip();
            break;

        case 13:
            payroll.saveToFile(filename);
            cout << "\nData saved. Thank you for using Payroll Management System!\n";
            return 0;

        default:
            cout << "\nInvalid choice. Please try again.\n";
        }
    }

    return 0;
}
