#include <iostream>
#include <fstream>
using namespace std;

// Global arrays (NO struct as requested)
string productName[100];
int productPrice[100];
int productQty[100];
int productCount = 0;

const string ADMIN_PASS = "admin123";

// Function Prototypes
void loadProducts();
void saveProducts();
void adminPanel();
void customerPanel();
void addProduct();
void viewProducts();
void updateProduct();
void deleteProduct();
void buyProduct();

int main()
{
    loadProducts();
    int choice;

    while (true)
    {
        system("cls");
        cout << "\n===== ONLINE SHOPPING STORE =====" << endl;
        cout << "1. Admin Panel" << endl;
        cout << "2. Customer Panel" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        

        switch (choice)
        {
        case 1:
            adminPanel();
            break;
        case 2:
            customerPanel();
            break;
        case 3:
            saveProducts();
            cout << "Thank you!" << endl;
            return 0;
        default:
            cout << "Invalid choice!" << endl;
        }
    }
}

// ================= FILE HANDLING =================
void loadProducts()
{
    ifstream file("products.txt");
    productCount = 0;

    while (file >> productName[productCount] >> productPrice[productCount] >> productQty[productCount])
    {
        productCount++;
    }
    file.close();
}

void saveProducts()
{
    ofstream file("products.txt");
    for (int i = 0; i < productCount; i++)
    {
        file << productName[i] << " " << productPrice[i] << " " << productQty[i] << endl;
    }
    file.close();
}

// ================= ADMIN PANEL =================
void adminPanel()
{
    string pass;
    system("cls");
    cout << "Enter Admin Password: ";
    cin >> pass;

    if (pass != ADMIN_PASS)
    {
        cout << "Wrong Password!" << endl;
        system("pause");
        return;
    }
    int ch;
    while (true)
    {
        system("cls");
        cout << "\n--- ADMIN PANEL ---" << endl;
        cout << "1. Add Product" << endl;
        cout << "2. View Products" << endl;
        cout << "3. Update Product" << endl;
        cout << "4. Delete Product" << endl;
        cout << "5. Back" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch)
        {
        case 1:
            addProduct();
            break;
        case 2:
            viewProducts();
            break;
        case 3:
            updateProduct();
            break;
        case 4:
            deleteProduct();
            break;
        case 5:
            return;
        default:
            cout << "Invalid choice!" << endl;
        }
    }
}

void addProduct()
{
    system("cls");
    cout << "Enter product name: ";
    cin >> productName[productCount];
    cout << "Enter price: ";
    cin >> productPrice[productCount];
    cout << "Enter quantity: ";
    cin >> productQty[productCount];

    productCount++;
    saveProducts();
    cout << "Product added successfully!" << endl;
}

void viewProducts()
{
    cout << "\nID\tName\tPrice\tQty" << endl;
    for (int i = 0; i < productCount; i++)
    {
        cout << i + 1 << "\t" << productName[i] << "\t" << productPrice[i] << "\t" << productQty[i] << endl;
    }
}
 
void updateProduct()
{
    system("cls");
    int id;
    viewProducts();
    cout << "Enter product ID to update: ";
    cin >> id;
    id--;

    if (id >= 0 && id < productCount)
    {
        cout << "Enter new price: ";
        cin >> productPrice[id];
        cout << "Enter new quantity: ";
        cin >> productQty[id];
        saveProducts();
        cout << "Product updated!" << endl;
    }
    else
    {
        cout << "Invalid ID!" << endl;
    }
}

void deleteProduct()
{
    system("cls");
    int id;
    viewProducts();
    cout << "Enter product ID to delete: ";
    cin >> id;
    id--;

    if (id >= 0 && id < productCount)
    {
        for (int i = id; i < productCount - 1; i++)
        {
            productName[i] = productName[i + 1];
            productPrice[i] = productPrice[i + 1];
            productQty[i] = productQty[i + 1];
        }
        productCount--;
        saveProducts();
        cout << "Product deleted!" << endl;
    }
    else
    {
        cout << "Invalid ID!" << endl;
    }
}

// ================= CUSTOMER PANEL =================
void customerPanel()
{
    buyProduct();
}

void buyProduct()
{
    int id, qty;
    int total = 0;

    while (true)
    {
        system("cls");
        viewProducts();
        cout << "Enter product ID to buy (0 to checkout): ";
        cin >> id;

        if (id == 0)
            break;

        id--;
        if (id >= 0 && id < productCount)
        {
            cout << "Enter quantity: ";
            cin >> qty;

            if (qty <= productQty[id])
            {
                total += qty * productPrice[id];
                productQty[id] -= qty;
                cout << "Added to cart!" << endl;
            }
            else
            {
                cout << "Not enough stock!" << endl;
            }
        }
        else
        {
            cout << "Invalid ID!" << endl;
        }
    }

    saveProducts();
    system("cls");
    cout << "\nTotal Bill: Rs " << total << endl;
    cout << "Thank you for shopping!" << endl;
}
