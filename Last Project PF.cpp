#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ===== STRUCTURE =====
struct Item {
    string name;
    int quantity;
    float price;
    int sold;
    int onlineSold;
    int offlineSold;
};

// ===== GLOBAL VARIABLES =====
const int MAX_ITEMS = 100;
Item inventory[MAX_ITEMS];
int itemCount = 0;
float totalRevenue = 0.0;
string FILE_PATH = "inventory.txt";

// ===== FUNCTION PROTOTYPES =====
void loadItemsFromFile();
void saveItemsToFile();
void addItem();
void viewItems();
void searchItem();
void updateItem();
void deleteItem();
void sellItem();
void showTotalRevenue();

// ===== MAIN =====
int main() {
    loadItemsFromFile();

    int choice;
    while (true) {
        cout << "\n===== INVENTORY SYSTEM =====\n";
        cout << "1. Add Item\n2. View Items\n3. Search Item\n4. Update Item\n5. Delete Item\n6. Sell Item\n7. Total Revenue\n8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if(cin.fail()) { 
            cin.clear();
            cin.ignore(1000,'\n');
            cout << "Invalid input! Try again.\n";
            continue;
        }

        switch(choice) {
            case 1: addItem(); break;
            case 2: viewItems(); break;
            case 3: searchItem(); break;
            case 4: updateItem(); break;
            case 5: deleteItem(); break;
            case 6: sellItem(); break;
            case 7: showTotalRevenue(); break;
            case 8: saveItemsToFile(); cout << "Exiting...\n"; return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}

// ===== LOAD ITEMS =====
void loadItemsFromFile() {
    ifstream file(FILE_PATH.c_str());
    if (!file) return;

    while(file >> inventory[itemCount].name
                >> inventory[itemCount].quantity
                >> inventory[itemCount].price
                >> inventory[itemCount].sold
                >> inventory[itemCount].onlineSold
                >> inventory[itemCount].offlineSold) {
        totalRevenue += inventory[itemCount].sold * inventory[itemCount].price;
        itemCount++;
        if(itemCount >= MAX_ITEMS) break;
    }
    file.close();
}

// ===== SAVE ITEMS =====
void saveItemsToFile() {
    ofstream file(FILE_PATH.c_str());
    for(int i=0;i<itemCount;i++){
        file << inventory[i].name << " "
             << inventory[i].quantity << " "
             << inventory[i].price << " "
             << inventory[i].sold << " "
             << inventory[i].onlineSold << " "
             << inventory[i].offlineSold << endl;
    }
    file.close();
}

// ===== ADD ITEM =====
void addItem() {
    if(itemCount>=MAX_ITEMS){ cout<<"Inventory full!\n"; return; }

    cout<<"Enter item name: "; cin>>inventory[itemCount].name;
    cout<<"Enter quantity: "; cin>>inventory[itemCount].quantity;
    cout<<"Enter price: "; cin>>inventory[itemCount].price;

    inventory[itemCount].sold=0;
    inventory[itemCount].onlineSold=0;
    inventory[itemCount].offlineSold=0;

    itemCount++;
    cout<<"Item added successfully!\n";
}

// ===== VIEW ITEMS =====
void viewItems() {
    if(itemCount==0){ cout<<"Inventory empty!\n"; return; }
    for(int i=0;i<itemCount;i++){
        cout<<"\nItem "<<i+1<<"\nName: "<<inventory[i].name
            <<"\nStock: "<<inventory[i].quantity
            <<"\nSold: "<<inventory[i].sold
            <<"\nOnline Sold: "<<inventory[i].onlineSold
            <<"\nOffline Sold: "<<inventory[i].offlineSold
            <<"\nPrice: "<<inventory[i].price
            <<"\nRemaining Stock: "<<inventory[i].quantity-inventory[i].sold<<"\n";
    }
}

// ===== SEARCH ITEM =====
void searchItem() {
    string name;
    cout<<"Enter item name to search: "; cin>>name;
    for(int i=0;i<itemCount;i++){
        if(inventory[i].name==name){
            cout<<"Item Found!\nStock: "<<inventory[i].quantity
                <<"\nPrice: "<<inventory[i].price
                <<"\nSold: "<<inventory[i].sold<<"\n";
            return;
        }
    }
    cout<<"Item not found!\n";
}

// ===== UPDATE ITEM =====
void updateItem() {
    string name;
    cout<<"Enter item name to update: "; cin>>name;
    for(int i=0;i<itemCount;i++){
        if(inventory[i].name==name){
            cout<<"Enter new quantity: "; cin>>inventory[i].quantity;
            cout<<"Enter new price: "; cin>>inventory[i].price;
            cout<<"Item updated successfully!\n"; return;
        }
    }
    cout<<"Item not found!\n";
}

// ===== DELETE ITEM =====
void deleteItem() {
    string name;
    cout<<"Enter item name to delete: "; cin>>name;
    for(int i=0;i<itemCount;i++){
        if(inventory[i].name==name){
            for(int j=i;j<itemCount-1;j++) inventory[j]=inventory[j+1];
            itemCount--;
            cout<<"Item deleted successfully!\n"; return;
        }
    }
    cout<<"Item not found!\n";
}

// ===== SELL ITEM + RECEIPT + BUYER =====
void sellItem() {
    string name, buyer;
    int qty, type;

    cout<<"Enter item name to sell: "; cin>>name;

    for(int i=0;i<itemCount;i++){
        if(inventory[i].name==name){
            cout<<"Enter buyer name: "; cin.ignore(); getline(cin, buyer);

            cout<<"Enter quantity to sell: "; cin>>qty;

            if(qty>inventory[i].quantity){
                cout<<"Not enough stock!\n"; return;
            }

            cout<<"1. Online\n2. Offline\nChoose sale type: "; cin>>type;

            inventory[i].quantity-=qty;
            inventory[i].sold+=qty;
            if(type==1) inventory[i].onlineSold+=qty;
            else if(type==2) inventory[i].offlineSold+=qty;
            else { cout<<"Invalid type\n"; return; }

            float bill = qty*inventory[i].price;
            totalRevenue += bill;

            // ===== RECEIPT =====
            cout<<"\n----- RECEIPT -----\n";
            cout<<"Buyer: "<<buyer<<"\n";
            cout<<"Item: "<<inventory[i].name<<"\n";
            cout<<"Quantity: "<<qty<<"\n";
            cout<<"Price per item: "<<inventory[i].price<<"\n";
            cout<<"Total Bill: "<<bill<<"\n";
            cout<<"-------------------\n";

            return;
        }
    }
    cout<<"Item not found!\n";
}

// ===== TOTAL REVENUE =====
void showTotalRevenue() {
    cout<<"Total Revenue: "<<totalRevenue<<"\n";
}

