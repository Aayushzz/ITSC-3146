// Aayush Niroula

#include <iostream>
#include <cstdlib>
#include <cstring>
#include <iomanip>

using namespace std;

// Structure to represent patient information
// Contains age (int), name (char array of length 20), and balance (float)
struct patient {
    int age;
    char name[20];
    float balance;
};

// ---------------------------------------------------------------------------
// Function: comparePatientsByAge
// Purpose: Compares two patient records based on their age.
// Parameters: 
//    pa - pointer to the first patient record
//    pb - pointer to the second patient record
// Returns:
//    -1 if patient a is younger than patient b
//     0 if both patients have the same age
//     1 if patient a is older than patient b
// Used by: qsort()
// ---------------------------------------------------------------------------
int comparePatientsByAge(const void* pa, const void* pb){
    const patient* a = static_cast<const patient*>(pa);
    const patient* b = static_cast<const patient*>(pb);
    if (a->age < b->age) return -1;
    if (a->age > b->age) return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// Function: comparePatientsByBalance
// Purpose: Compares two patient records based on their balance due.
// Parameters: 
//    pa - pointer to the first patient record
//    pb - pointer to the second patient record
// Returns:
//    -1 if patient a owes less than patient b
//     0 if both balances are equal
//     1 if patient a owes more than patient b
// Used by: qsort()
// ---------------------------------------------------------------------------
int comparePatientsByBalance(const void* pa, const void* pb) {
    const patient* a = static_cast<const patient*>(pa);
    const patient* b = static_cast<const patient*>(pb);
    if (a->balance < b->balance) return -1;
    if (a->balance > b->balance) return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// Function: comparePatientsByName
// Purpose: Compares two patient records alphabetically by name.
// Parameters: 
//    pa - pointer to the first patient record
//    pb - pointer to the second patient record
// Returns:
//    -1 if name of patient a comes before patient b
//     0 if both names are equal
//     1 if name of patient a comes after patient b
// Used by: qsort()
// ---------------------------------------------------------------------------
int comparePatientsByName(const void* pa, const void* pb) {
    const patient* a = static_cast<const patient*>(pa);
    const patient* b = static_cast<const patient*>(pb);
    int cmp = strncmp(a->name, b->name, 20);
    if (cmp < 0) return -1;
    if (cmp > 0) return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// Function: displayPatientList
// Purpose: Displays all patient records in a tabular format.
// Parameters:
//    arr - array of patient records
//    n   - number of patients in the array
// Output: Prints a neatly formatted list of patients with their name, age,
//         and balance.
// ---------------------------------------------------------------------------
void displayPatientList(const patient arr[], int n){
    cout << left << setw(20) << "Name" << setw(8) << "Age" << right << setw(12) << "Balance" << '\n';
    cout << string(20+8+2, '-') << '\n';
    cout << fixed << setprecision(2);
    for (int i = 0; i < n; ++i){
        cout << left << setw(20) << arr[i].name << setw(8) << arr[i].age << right << setw(12) << arr[i].balance << '\n'; 
    }
}

// ---------------------------------------------------------------------------
// Function: main
// Purpose: Driver program to demonstrate patient data management.
//    - Stores initial patient data
//    - Prompts user to enter a new patient
//    - Displays patient list
//    - Sorts and displays list by age, balance, and name using qsort()
// ---------------------------------------------------------------------------
int main()
{   
    int total_patients = 5;  // Number of initial patient records
    
    // Initializing patient list with sample data
    struct patient patient_list[6] = {
        {25, "Juan Valdez   ", 1250},
        {15, "James Morris  ", 2100},
        {32, "Tyra Banks    ", 750},
        {62, "Mario O'Donell", 375},
        {53, "Pablo Picasso ", 615}
    };
    
    // Collect user input for a new patient record
    cout << "Enter your last name: ";
    string inputName; 
    cin >> inputName;

    cout << "Enter your age: ";
    int inputAge;
    cin >> inputAge;

    cout << "Enter a balance due: ";
    float inputBalance;
    cin >> inputBalance;

    // Add the new patient data to the array
    patient& np = patient_list[total_patients];
    strncpy(np.name, inputName.c_str(), sizeof(np.name) - 1);
    np.name[sizeof(np.name) - 1] = '\0'; // Ensure null-termination
    np.age = inputAge;
    np.balance = inputBalance;
    total_patients++;

    // Display unsorted patient list
    cout << "Patient List: " << endl;
    displayPatientList(patient_list, total_patients);
    cout << endl;
    
    // ------------------ Sorting by Age ------------------
    cout << "Sorting..." << endl;
    qsort(patient_list, total_patients, sizeof(patient), comparePatientsByAge);
    cout << "Patient List - Sorted by Age: " << endl;
    displayPatientList(patient_list, total_patients);
    cout << endl;
    
    // ------------------ Sorting by Balance ------------------
    cout << "Sorting..." << endl;
    qsort(patient_list, total_patients, sizeof(patient), comparePatientsByBalance);
    cout << "Patient List - Sorted by Balance Due: " << endl;
    displayPatientList(patient_list, total_patients);
    cout << endl;
    
    // ------------------ Sorting by Name ------------------
    cout << "Sorting..." << endl;
    qsort(patient_list, total_patients, sizeof(patient), comparePatientsByName);
    cout << "Patient List - Sorted by Name: " << endl;
    displayPatientList(patient_list, total_patients);
    cout << endl;
    
    return 0;
}
