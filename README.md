# Payroll Management System - DSA Project

A C++17 console application demonstrating Data Structures and Algorithms through a practical payroll-management workflow.

## Features
- Add and validate employee records
- Display all employees
- Search by employee ID using Binary Search
- Search by employee name using Linear Search
- Rank employees by salary using Merge Sort
- Find highest and lowest paid employees
- Department-wise reporting using an unordered_map
- FIFO payroll processing using a queue
- Generate salary slips
- Save/load employee data using `employees.csv`

## Salary formula used for the academic project
- HRA = 20% of Basic Salary
- DA = 10% of Basic Salary
- Gross Salary = Basic + HRA + DA
- Tax = 5% of Gross Salary
- Net Salary = Gross Salary - Tax

## Build and Run
```bash
g++ -std=c++17 Payroll_Management_System.cpp -o payroll
./payroll
```

Run the executable from the same folder as `employees.csv` so that the sample records are loaded automatically.
