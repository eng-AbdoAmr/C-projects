
#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

//=========================================
// Item Class
//=========================================

class Item
{
private:
    string name;
    int quantity;
    double unitPrice;

public:

    // Constructor
    Item(string name, int quantity, double unitPrice)
    {
        this->name = name;
        this->quantity = quantity;
        this->unitPrice = unitPrice;
    }

    // Getters
    string getName() const
    {
        return name;
    }

    int getQuantity() const
    {
        return quantity;
    }

    double getUnitPrice() const
    {
        return unitPrice;
    }

    // Update item quantity
    void updateQuantity(int change)
    {
        if (quantity + change < 0)
        {
            cout << "Error: Quantity cannot be negative.\n";
            return;
        }

        quantity += change;
        cout << "Updated quantity: " << quantity << endl;
    }

    // Calculate total value
    double getTotalValue() const
    {
        return quantity * unitPrice;
    }

    // Display item information
    void display() const
    {
        cout << "Item: " << name
            << " | Qty: " << quantity
            << " | Price: " << unitPrice << " EGP"
            << " | Total: " << getTotalValue() << " EGP\n";
    }
};

//=========================================
// Find Item Function
//=========================================

int findItemIndex(const vector<Item>& inventory, string name)
{
    for (int i = 0; i < inventory.size(); i++)
    {
        if (inventory[i].getName() == name)
        {
            return i;
        }
    }

    return -1;
}

//=========================================
// Add Item Function
//=========================================

void addItem(vector<Item>& inventory)
{
    string name;
    int quantity;
    double price;

    cout << "Enter item name: ";
    getline(cin, name);

    cout << "Enter quantity: ";
    cin >> quantity;

    cout << "Enter unit price: ";
    cin >> price;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (quantity < 0 || price < 0)
    {
        cout << "Error: Quantity and price cannot be negative.\n";
        return;
    }

    if (findItemIndex(inventory, name) != -1)
    {
        cout << "Item already exists.\n";
        return;
    }

    inventory.push_back(Item(name, quantity, price));

    cout << "Item \"" << name << "\" added.\n";
}

//=========================================
// Remove Item Function
//=========================================

void removeItem(vector<Item>& inventory)
{
    string name;

    cout << "Enter item name: ";
    getline(cin, name);

    int index = findItemIndex(inventory, name);

    if (index == -1)
    {
        cout << "Item not found.\n";
        return;
    }

    inventory.erase(inventory.begin() + index);

    cout << "Item \"" << name << "\" removed.\n";
}

//=========================================
// Update Quantity Function
//=========================================

void updateItemQuantity(vector<Item>& inventory)
{
    string name;
    int change;

    cout << "Enter item name: ";
    getline(cin, name);

    int index = findItemIndex(inventory, name);

    if (index == -1)
    {
        cout << "Item not found.\n";
        return;
    }

    cout << "Enter quantity change: ";
    cin >> change;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    inventory[index].updateQuantity(change);
}

//=========================================
// Search Item Function
//=========================================

void searchItem(const vector<Item>& inventory)
{
    string name;

    cout << "Enter item name: ";
    getline(cin, name);

    int index = findItemIndex(inventory, name);

    if (index == -1)
    {
        cout << "Item not found.\n";
        return;
    }

    inventory[index].display();
}

//=========================================
// Display Inventory Function
//=========================================

void displayInventory(const vector<Item>& inventory)
{
    if (inventory.empty())
    {
        cout << "Inventory is empty.\n";
        return;
    }

    double totalInventoryValue = 0;

    for (int i = 0; i < inventory.size(); i++)
    {
        inventory[i].display();

        totalInventoryValue += inventory[i].getTotalValue();
    }

    cout << "Total Inventory Value: "
        << totalInventoryValue << " EGP\n";
}

//=========================================
// Run Inventory System Function
//=========================================

void runInventorySystem()
{
    vector<Item> inventory;

    int choice;

    do
    {
        cout << "=========================================== \n";
        cout << "\n=== Inventory Management System ===\n";
        cout << "1. Add Item\n";
        cout << "2. Remove Item\n";
        cout << "3. Update Quantity\n";
        cout << "4. Search Item\n";
        cout << "5. Display Inventory\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";


        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            addItem(inventory);
            break;

        case 2:
            removeItem(inventory);
            break;

        case 3:
            updateItemQuantity(inventory);
            break;

        case 4:
            searchItem(inventory);
            break;

        case 5:
            displayInventory(inventory);
            break;

        case 6:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 6);
}

//=========================================
// Main Function
//=========================================

int main()
{
    runInventorySystem();

}
