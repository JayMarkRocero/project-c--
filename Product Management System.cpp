#include <iostream>
#include <string>
#include <conio.h>
#include <ctime>
using namespace std;

const int MAX_PRODUCTS = 100;

struct Product {
    int id;
    string name;
    float price;
    int quantity;
};

Product products[MAX_PRODUCTS];
int productCount = 0;

string inputPassword(){
    string password = "";
    char ch;
    cout << "Password: ";
    while (true){
        ch = _getch();

        if (ch == 13){
            cout << endl;
            break;
        } else if (ch == 8){
            if (!password.empty()){
                password.pop_back();
                cout << "\b\b";
            }
        } else if (ch == 8){
            if (!password.empty()){
                password.pop_back();
                cout << "\b\b";
            }
        } else {
            password += ch;
            cout << '*';
        }
    } return password;
}

bool login(){
    string username, password;
    int attempts = 0;
    const int maxAttempts = 5;

    while (attempts < maxAttempts){
        cout << "\n==== LOGIN ====\n";
        cout << "Username: ";
        cin >> username;
        password = inputPassword();
        
        if (username == "admin" && password == "admin123"){
            cout << "\n Login successful!\n";
            return true;
        } else {
            attempts++;
            cout << "\nIncorrect username or password!";
            if (attempts < maxAttempts){
                cout << "\nPress Enter to try again...";
                cin.ignore();
                cin.get();
            }
        }
    }
    cout << "\nToo many failed attempts. Access Denied.\n";
    return false;
}

void delay(int milliseconds){
    clock_t start_time = clock();
    while (clock() < start_time + milliseconds * CLOCKS_PER_SEC / 1000);
}

void clearScreen(){
    cout << "\033[2J\033[1;1H";
}

void loadingScreen(string message = "Loading"){
    clearScreen();
    cout << message;
    for (int i = 0; i < 3; i++){
        cout << ".";
        cout.flush();
        delay(500);
    }
    clearScreen();
}

string toUpperCase(string str){
    for (char &c : str) {
        c = toupper(c);
    }
    return str;
}

void addProduct(){
    clearScreen();
    if (productCount >= MAX_PRODUCTS){
        cout << "Product limit reached!\n\n";
        return;
    }

    Product newP;
    cout << "Enter Product ID: ";
    cin >> newP.id;
    for (int i =0; i < productCount; i++) {
        if (products[i].id == newP.id){
            cout << "Error: Product ID already exists.\n";
            return;
        }
    }
    cout << "Enter Product Name: ";
    cin.ignore();
    getline(cin, newP.name);
    newP.name = toUpperCase(newP.name);
    for (int i = 0; i < productCount; i++){
        if (products[i].name == newP.name){
            cout << "Error: PRoduct Name already exists.\n";
            return;
        }
    }
    cout << "Enter Product Price: ";
    cin >> newP.price;
    cout << "Enter Quantity: ";
    cin >> newP.quantity;

    products[productCount++] = newP;
    cout << "Product added successfully!\n";

}

void viewProducts(){
    clearScreen();
    if (productCount == 0){
        cout << "No products available!\n";
        return;
    }

    cout << "\n ==== Product List ====\n";
    cout << "ID\tName\tPrice\tQuantity\tTotal\n";
    cout << "---------------------------------------------\n";

    for (int i = 0; i < productCount; i++){
        float total = products[i].price * products[i].quantity;
        cout << products[i].id << "\t"
             << products[i].name << "\t"
             << products[i].price << "\t"
             << products[i].quantity << "\t\t"
             << total << endl;
        
    }
    cout << endl;

}

void updateProducts(){
    clearScreen();
    int id;
    cout << "Enter Product ID to Update: ";
    cin >> id;

    for (int i = 0; i < productCount; i++){
        if (products[i].id == id) {
            cout << "Enter new name: ";
            cin.ignore();
            string newName;
            getline (cin, products[i].name);
            newName = toUpperCase(newName);
            
            for (int j = 0; j < productCount; j++){
                if (j != i && products[j].name == newName){
                    cout << "Error: Product Name already exists.\n";
                    return;
                }
            }
            products[i].name = newName;

            cout << "Enter new price: ";
            cin >> products[i].price;
            cout << "Enter new quantity: ";
            cin >> products[i].quantity;
            cout << "Products updated successfully!\n";
            return;
        }
    }
    cout << "Product not found.\n";
}

void searchProduct(){
    clearScreen();
    int choice;
    cout << "1. Product ID\n";
    cout << "2. Product Name\n";
    cout << "Enter your choice (1-2): ";
    cin >> choice;

    bool found = false;

    if (choice == 1){
        int searchId;
        clearScreen();
        cout << "Enter Product ID: ";
        cin >> searchId;

        for (int i = 0; i < productCount; i++){
            if (products[i].id == searchId) {
                clearScreen();
                cout << "\nProduct Found: \n";
                cout << "ID: " << products[i].id
                << ", Name: " << products[i].name
                << ", Price: " << products[i].price
                << ", Quantity: " << products[i].quantity
                << "Total: " << (products[i].price * products[i].quantity) << endl;

            }
        }
    } else if (choice == 2){
        cin.ignore();
        clearScreen();
        string searchName;
        cout << "Enter Product Name: ";
        getline(cin, searchName);
        searchName = toUpperCase(searchName);

        for (int i = 0; i < productCount; i++){
            clearScreen();
            cout << "\nProduct Found:\n";
            cout << "ID: " << products[i].id
                << ", Name: " << products[i].name
                << ", Price: " << products[i].price
                << ", Quantity: " << products[i].quantity
                << "Total: " << (products[i].price * products[i].quantity) << endl;
                found = true;
                break;
        }
    } else{
        cout << "Invalid Search Choice.\n";
        return;
    }
    if (!found){
        cout << "Product not found.\n";
    }
}

void deleteProduct(){
    clearScreen();
    int id;
    cout << "Enter Product ID to delete: ";
    cin >> id;

    for (int i = 0; i < productCount; i++){
        if (products[i].id == id){
            for (int j = i; j < productCount - 1; j++){
                products[j] = products[j+1];
            }
            productCount--;
            cout << "Product deleted successfully!\n";
            return;
        }
    }
    cout << "Product not found.\n";
}

void showMenu(){
    
    int choice;
    do{
        clearScreen();
        cout << "\n==== Product Management System ====\n";
        cout << "1. Add Product\n";
        cout << "2. View Product\n";
        cout << "3. Edit Product\n";
        cout << "4. Search Product\n";
        cout << "5. Delete Product\n";
        cout << "6. Exit\n";
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        switch (choice){
            case 1:
            addProduct();
            break;
            case 2:
            viewProducts();
            break;
            case 3:
            updateProducts();
            break;
            case 4:
            searchProduct();
            break;
            case 5:
            deleteProduct();
            break;
            case 6:
            cout << "Exiting...\n";
            cout << "This System is brought to you by Jay Mark Rocero :)";
            break;
            default: cout << "Invalid choice.\n"; 
            break;
           
        }
        if (choice !=6){
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
           
        }
    } while (choice != 6);
    
}

int main(){
    if (login()){
        loadingScreen();
        showMenu();
    }
    return 0;
}