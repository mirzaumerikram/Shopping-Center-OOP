#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

class Product {
private:
    int pcode;
    float price;
    float discount;
    string pname;
public:
    // Constructor
    Product(){}
    Product(int code, float p, float d, string name) : pcode(code), price(p), discount(d), pname(name) {}
    // Getters
    int getProductCode() const { return pcode; }
    float getPrice() const { return price; }
    float getDiscount() const { return discount; }
    string getProductName() const { return pname; }
};

class Order {
private:
    Product product;
    int quantity;
public:
    // Constructor
    Order(){}
    Order(Product prod, int qty) : product(prod), quantity(qty) {}

    // Getters
    Product getProduct() const { return product; }
    int getQuantity() const { return quantity; }
    void setQuantity(int qty) { quantity = qty; }
};

class Payment {
public:
    static float calculateTotalAmount(const Order orders[], int numOrders) {
        float totalAmount = 0;
        for (int i = 0; i < numOrders; ++i) {
            Product prod = orders[i].getProduct();
            float amount = prod.getPrice() * orders[i].getQuantity() * (1 - (prod.getDiscount() / 100));
            totalAmount += amount;
        }
        return totalAmount;
    }

    static void generateInvoice(const Order& order, const string& buyerName) {
        ofstream invoiceFile("invoice.txt", ios::app);
        if (invoiceFile.is_open()) {
            Product prod = order.getProduct();
            float amount = prod.getPrice() * order.getQuantity() * (1 - (prod.getDiscount() / 100));
            invoiceFile << "\nBuyer Name: " << buyerName << endl;
            invoiceFile << "Product Code\tProduct Name\tQuantity\tPrice\tAmount\n";
            invoiceFile << prod.getProductCode() << "\t\t" << prod.getProductName() << "\t\t" << order.getQuantity() << "\t\t" << prod.getPrice() << "\t" << amount << endl;
            invoiceFile.close();
            cout << "\nInvoice generated successfully!\n";

            // Open the invoice file for viewing
            displayInvoice();
        } else {
            cout << "Unable to open invoice file!" << endl;
        }
    }

    static void processPayment(float totalAmount) {
        cout << "\nTotal Amount: " << totalAmount << endl;
        cout << "Choose Payment Method:\n";
        cout << "1. Cash\n";
        cout << "2. Credit/Debit Card\n";
        cout << "3. Online Payment Gateway\n";
        cout << "Enter your choice: ";
        int paymentChoice;
        cin >> paymentChoice;
        // Process payment based on choice...
        cout << "Payment processed successfully!\n";
    }

    static void displayInvoice() {
        ifstream invoiceFile("invoice.txt");
        if (invoiceFile.is_open()) {
            cout << "\n\n\t\t\t\t *INVOICE*\n";
            cout << "Product Code\tProduct Name\tQuantity\tPrice\tTotal Amount\n";
            cout << "____________________\n";
            string line;
            while (getline(invoiceFile, line)) {
                cout << line << endl;
            }
            invoiceFile.close();
        } else {
            cout << "Unable to open invoice file!" << endl;
        }
    }
};

class ShoppingCart {
private:
    static const int MAX_CART_SIZE = 100;
    Order shoppingCart[MAX_CART_SIZE];
    int cartSize;
public:
    ShoppingCart() {
        cartSize = 0;
        for (int i = 0; i < MAX_CART_SIZE; ++i) {
            shoppingCart[i] = Order(Product(0, 0, 0, ""), 0); // Initialize each element of the array
        }
    }

    void addToCart(const Product& product, int quantity) {
        if (cartSize < MAX_CART_SIZE) {
            shoppingCart[cartSize++] = Order(product, quantity);
            cout << "Product added to cart successfully!" << endl;
        } else {
            cout << "Cannot add more items to cart. Cart is full!" << endl;
        }
    }

    void removeFromCart(int productCode) {
        for (int i = 0; i < cartSize; ++i) {
            if (shoppingCart[i].getProduct().getProductCode() == productCode) {
                for (int j = i; j < cartSize - 1; ++j) {
                    shoppingCart[j] = shoppingCart[j + 1];
                }
                cartSize--;
                cout << "Product removed from cart successfully!" << endl;
                return;
            }
        }
        cout << "Product not found in cart!" << endl;
    }

    void displayCart() {
        cout << "\n\n\t\t\t *SHOPPING CART*\n";
        cout << "Product Code\tProduct Name\tQuantity\tPrice\tTotal Amount\n";
        cout << "____________________\n";
        float totalAmount = 0;
        for (int i = 0; i < cartSize; ++i) {
            Product prod = shoppingCart[i].getProduct();
            float amount = prod.getPrice() * shoppingCart[i].getQuantity() * (1 - (prod.getDiscount() / 100));
            totalAmount += amount;
            cout << prod.getProductCode() << "\t\t" << prod.getProductName() << "\t\t" << shoppingCart[i].getQuantity() << "\t\t" << prod.getPrice() << "\t" << amount << endl;
        }
        cout << "____________________\n";
        cout << "Total Price: " << totalAmount << endl;
    }
};

class shopping {
private:
	string buyerName;
    string category;
    int pcode;     // Declare pcode as a member variable
    string pname;  // Declare pname as a member variable
    float price;   // Declare price as a member variable
    float dis;     // Declare dis as a member variable
    ShoppingCart cart; // Shopping cart object
public:
    void menu();
    void administrator();
    void buyer();
    void add();
    void edit();
    void rem();
    void list();
    void setBuyerName(const string& name) {
        buyerName = name;
    }
    string getBuyerName() const {
        return buyerName;
    }
    void receipt();
    void displayCategories();
    void displayProducts(); // New function declaration
    
    void displayCart() {
        cart.displayCart();
    }
    void addToCart(const Product& product, int quantity) {
        cart.addToCart(product, quantity);
    }
    void removeFromCart(int productCode) {
        cart.removeFromCart(productCode);
    }
};

void shopping::menu() {
m:
    int choice;
    string email;
    string password;

    cout << "\t\t\t\t_______________________________________________\n";
    cout << "\t\t\t\t                                    \n";
    cout << "\t\t\t\t                                    \n";
    cout << "\t\t\t\t       *SHOPPING CENTER*          \n";
    cout << "\t\t\t\t         MAIN MENU                \n";
    cout << "\t\t\t\t                                    \n";
    cout << "\t\t\t\t_______________________________________________\n";
    cout << "\t\t\t\t                                    \n";
    cout << "\t\t\t\t|  1) Administrator    |\n";
    cout << "\t\t\t\t|                      |\n";
    cout << "\t\t\t\t|  2) Buyer            |\n";
    cout << "\t\t\t\t|                      |\n";
    cout << "\t\t\t\t|  3) Exit             |\n";
    cout << "\t\t\t\t|                      |\n";
    cout << "\t\t\t\t   Please Select!";
    cin >> choice;

    switch (choice) {
    case 1: {
        cout << "\t\t\t Please Login \n";
        cout << "\t\t\t Enter Email  \n";
        cin >> email;
        cout << "\t\t\t Enter Password     \n";
        cin >> password;

        if (email == "shopping@gmail.com" && password == "123") {
            administrator();
        }
        else {
            cout << "Invalid Email/Password\n";
        }
        break;
    }
    case 2: {
        buyer();
        break;
    }
    case 3: {
    	cout<<"THANKS FOR SHOPPING!COME BACK AGAIN....";
        exit(0);
    }
    default: {
        cout << "Please Select From Given Options\n";
    }
    }
    goto m;
}

void shopping::administrator() {
m:
    int choice;
    cout << "\n\n\n\t\t\t Administrator Menu";
    cout << "\n\t\t\t|_1) Add the Product_|";
    cout << "\n\t\t\t|                            |";
    cout << "\n\t\t\t|_2) Modify the Product|";
    cout << "\n\t\t\t|                            |";
    cout << "\n\t\t\t|_3) Delete the Product|";
    cout << "\n\t\t\t|                            |";
    cout << "\n\t\t\t|__4) Display Products    |"; // Added option for displaying products
    cout << "\n\t\t\t|                            |";
    cout << "\n\t\t\t|_5) Back to Main Menu_|";

    cout << "\n\n\t Please Enter Your Choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        displayCategories();
        add();
        break;

    case 2:
        displayCategories();
        edit();
        break;

    case 3:
        displayCategories();
        rem();
        break;

    case 4:
        displayCategories();
        displayProducts(); // Call display products function
        break;

    case 5:
        menu();
        break;

    default:
        cout << "Invalid Choice!\n";
    }

    goto m;
}

void shopping::buyer() {
    m:
    int choice;
    cout << "\t\t\t  Buyer  \n";
    cout << "\t\t\t_______  \n";
    cout << "                      \n";
    cout << "\t\t\t1) Buy Product  \n";
    cout << "                      \n";
    cout << "\t\t\t2) Go Back      \n";
    cout << "\t\t\t  Enter Your Choice : ";
    cin >> choice;

    switch (choice) {
    case 1: {
        int numItems;
        cout << "Enter the number of items you want to add to the cart: ";
        cin >> numItems;
        for (int i = 0; i < numItems; ++i) {
        	displayCategories();
            displayProducts();
            receipt();
        }
        break;
    }

    case 2:
        menu();
        break;

    default:
        cout << "Invalid Choice!\n";
    }

    goto m;
}


void shopping::displayCategories() {
    cout << "\n\n\t\t\tAvailable Categories:\n";
    cout << "1. Clothing\n";
    cout << "2. Electronics\n";
    cout << "3. Accessories\n";
    cout << "4. Cosmetics\n";
    cout << "5. Food\n";
    cout << "Select the Category (1-5): ";
    int catChoice;
    cin >> catChoice;

    switch (catChoice) {
    case 1:
        category = "Clothing";
        break;
    case 2:
        category = "Electronics";
        break;
    case 3:
        category = "Accessories";
        break;
    case 4:
        category = "Cosmetics";
        break;
    case 5:
        category = "Food";
        break;
    default:
        cout << "Invalid Category Choice!\n";
        displayCategories();
        break;
    }
}

void shopping::add() {
    fstream data;
    int token = 0;
    int numItems;
    cout << "\n\n\t\t\t Add New Product";
    // Prompt the user to enter the number of items to add
    cout << "\n\n\t Enter the number of items you want to add: ";
    cin >> numItems;
    for (int i = 0; i < numItems; ++i) {
        cout << "\n\n\t Product Code of the Product: ";
        cin >> pcode;
        cout << "\n\n\t Name of the Product: ";
        cin >> pname;
        cout << "\n\n\t Price of the Product: ";
        cin >> price;
        cout << "\n\n\t Discount on Product: ";
        cin >> dis;

        data.open((category + ".txt").c_str(), ios::in | ios::app);
        if (!data) {
            cout << "Error opening file!" << endl;
            return;
        }
        int c;
        string n;
        float p;
        float d;
        data >> c >> n >> p >> d;
        while (!data.eof()) {
            if (c == pcode) {
                token++;
                break; // Break loop if product code already exists
            }
            data >> c >> n >> p >> d;
        }
        data.close();

        if (token == 0) {
            data.open((category + ".txt").c_str(), ios::app);
            data << pcode << " " << pname << " " << price << " " << dis << "\n";
            data.close();
            cout << "\n\n\t\t Record Inserted!\n";
        } else {
            cout << "\n\n\t\t Duplicate Product Code. Please Try Again!\n";
            return; // Return to main menu
        }
    }
}

void shopping::edit() {
    fstream data, data1;
    int pkey;
    int token = 0;
    int c;
    float p;
    float d;
    string n;

    cout << "\n\t\t\t Modify the Record";

    data.open((category + ".txt").c_str(), ios::in);
    if (!data) {
        cout << "\n\nFile Doesn't Exist! ";
    } else {
        data1.open((category + "1.txt").c_str(), ios::app | ios::out);
        displayProducts(); // Display product list after selecting category
        cout << "\n\t\t\t Product Code: ";
        cin >> pkey;

        data >> pcode >> pname >> price >> dis;
        while (!data.eof()) {
            if (pkey == pcode) {
                cout << "\n\t\t New Price: ";
                cin >> p;
                data1 << " " << pcode << " " << pname << " " << p << " " << dis << "\n";
                cout << "\n\n\t\t Record Edited ";
                token++;
            } else {
                data1 << " " << pcode << " " << pname << " " << price << " " << dis << "\n";
            }
            data >> pcode >> pname >> price >> dis;
        }
        data.close();
        data1.close();

        remove((category + ".txt").c_str());
        rename((category + "1.txt").c_str(), (category + ".txt").c_str());

        if (token == 0) {
            cout << "\n\n Record Not Found!";
        }
    }
}

void shopping::rem()
{
    fstream data, data1;
    int pkey;
    int token = 0;
    cout << "\n\n\t Delete Product";
    data.open((category + ".txt").c_str(), ios::in);
    if (!data)
    {
        cout << "File Doesn't Exist";
    }
    else {
        data1.open((category + "1.txt").c_str(), ios::app | ios::out);
        displayProducts(); // Display product list after selecting category
        cout << "\n\n\t Product Code :";
        cin >> pkey;
        data >> pcode >> pname >> price >> dis;
        while (!data.eof())
        {
            if (pcode == pkey)
            {
                cout << "\n\n\t Product Deleted Successfully";
                token++;
            }
            else {
                data1 << " " << pcode << " " << pname << " " << price << " " << dis << "\n";
            }
            data >> pcode >> pname >> price >> dis;
        }
        data.close();
        data1.close();
        remove((category + ".txt").c_str());
        rename((category + "1.txt").c_str(), (category + ".txt").c_str());

        if (token == 0)
        {
            cout << "\n\n Record Not Found";
        }
    }
}

void shopping::list()
{
    fstream data;
     displayCategories(); // Display categories before showing product list
    displayProducts(); // Display product list after selecting category
    data.open((category + ".txt").c_str(), ios::in);
    cout << "\n\n_________\n";
    cout << "ProNo\tName\t\tPrice\n";
    cout << "\n\n_________\n";
    data >> pcode >> pname >> price >> dis;
    while (!data.eof())
    {
        cout << pcode << "\t\t" << pname << "\t\t" << price << "\n";
        data >> pcode >> pname >> price >> dis;
    }
    data.close();
}

void shopping::receipt() {
    fstream data;
    int pkey;
    int qty;
    int token = 0;
    float totalAmount = 0;
    Order order(Product(0, 0, 0, ""), 0); // Declare Order object outside the loop

    cout << "\n\n\t\t\t **PRODUCT DETAILS**";
    cout << "\n\n\t\t\t Product Code: ";
    cin >> pkey;

    data.open((category + ".txt").c_str(), ios::in);
    if (!data) {
        cout << "\n\n File Doesn't Exist";
    }
    else {
        data >> pcode >> pname >> price >> dis;
        while (!data.eof()) {
            if (pkey == pcode) {
                cout << "\n\n\t\t\t Product Name: " << pname;
                cout << "\n\t\t\t Price: " << price;
                cout << "\n\t\t\t Quantity: ";
                cin >> qty;
                order = Order(Product(pcode, price, dis, pname), qty); // Assigning values to the order object
                totalAmount += price * qty * (1 - (dis / 100));
                token++;
                break;
            }
            data >> pcode >> pname >> price >> dis;
        }
        data.close();

        if (token == 0) {
            cout << "\n\n Record Not Found!";
        } else {
            cout << "\n\n\t\t\t **PRODUCT ADDED TO CART**";
            addToCart(order.getProduct(), order.getQuantity());
            
            char choice;
            cout << "\n\n Do you want to remove any item from cart? (Y/N): ";
            cin >> choice;
            if (choice == 'Y' || choice == 'y') {
                displayCart();
                cout << "\n\n Enter the product code you want to remove: ";
                cin >> pkey;
                removeFromCart(pkey);
            }
            
            cout << "\n\n Do you want to proceed to checkout? (Y/N): ";
            cin >> choice;
            if (choice == 'Y' || choice == 'y') {
                cout << "\n\n\t\t\t Enter Your Name: ";
                cin >> buyerName;
                 Payment::generateInvoice(order, buyerName);
                Payment::processPayment(totalAmount);
            }
        }
    }
}

void shopping::displayProducts() {
    fstream data;
    data.open((category + ".txt").c_str(), ios::in);
    cout << "\n\n\t\t\t *PRODUCT LIST*\n";
    cout << "Product Code\tProduct Name\tPrice\tDiscount\n";
    cout << "____________________\n";
    data >> pcode >> pname >> price >> dis;
    while (!data.eof()) {
        cout << pcode << "\t\t" << pname << "\t\t" << price << "\t" << dis << endl;
        data >> pcode >> pname >> price >> dis;
    }
    data.close();
}

int main() {
 
    // Change console color
    system("color F5");
    cout<<"\n\n\n\n";
    cout << "\t\t\t\t------------------------------------------------------------" << endl;
    cout << "\t\t\t\t||          *****SHOPPING CENTRE MANAGEMENT SYSTEM***               ||\n" << endl;
    cout << "\t\t\t\t------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t|Subject  ->> Object oriented Programming <<-- |\n" << endl << endl;
    cout << "\t\t\t\t|Subject Teacher ->> Mam Sheeza <<-- |\n\n" << endl << endl;
    cout << "\t\t\t\t>>>----Project Implemented By-----<<<\n" << endl;
    cout << "\t\t\t\tMUHAMMAD AHMED  (S3F22UBSCS050)\n" << endl;
    cout << "\t\t\t\tNIMRA NASIR (S3F22UBSCS076)\n" << endl;
    system("pause"); // Wait for user input before clearing screen
    system("cls");   // Clear screen
    
    // Change console color
    system("color Fc");
	cout<<"\t\t\t\t                  ___"<<endl;
	cout<<"\t\t\t\t                 /  |"<<endl;
	cout<<"\t\t\t\t _______________/   --"<<endl;
	cout<<" \t\t\t\t|___/__ /___/_|     "<<endl;     
	cout<<" \t\t\t\t|__/___/___/__|     "<<endl;     
	cout<<" \t\t\t\t|_/___/___/___|     "<<endl;     
	cout<<"   \t\t\t\t_______/         "<<endl;
	cout<<"  \t\t\t\t   O   O           "<<endl;
    shopping sp;
    sp.menu();
    return 0;
}
