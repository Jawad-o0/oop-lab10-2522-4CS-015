#include <iostream>
#include <string>
using namespace std;

// MODEL
class Item {
private:
    string name;
    int price;
    int qty;

public:
    Item() {
        name = "";
        price = 0;
        qty = 0;
    }

    Item(string itemName, int itemPrice, int quantity) {
        name = itemName;
        price = itemPrice;
        qty = quantity;
    }

    int subtotal() const { return price * qty; }
    int getQty() const { return qty; }
    void addQty(int amount) { qty += amount; }

    bool operator==(const Item& other) const {
        return name == other.name;
    }

    friend ostream& operator<<(ostream& out, const Item& item) {
        out << item.name << " x" << item.qty
            << " = Rs. " << item.subtotal();
        return out;
    }
};

// MODEL
class Catalog {
private:
    string names[4];
    int prices[4];

public:
    Catalog() {
        names[0] = "Milk";  prices[0] = 220;
        names[1] = "Bread"; prices[1] = 150;
        names[2] = "Eggs";  prices[2] = 30;
        names[3] = "Rice";  prices[3] = 300;
    }

    bool isValid(int number) const {
        return number >= 1 && number <= 4;
    }

    bool isValidQuantity(int qty) const {
        return qty > 0;
    }

    Item makeItem(int number, int qty) const {
        return Item(names[number - 1], prices[number - 1], qty);
    }

    const string* getNames() const { return names; }
    int size() const { return 4; }
};

// MODEL
class Bill {
private:
    Item items[20];
    int count;

public:
    Bill() { count = 0; }

    Bill& operator+=(const Item& item) {
        for (int i = 0; i < count; i++) {
            if (items[i] == item) {
                items[i].addQty(item.getQty());
                return *this;
            }
        }
        if (count < 20) {
            items[count] = item;
            count++;
        }
        return *this;
    }

    int total() const {
        int sum = 0;
        for (int i = 0; i < count; i++) sum += items[i].subtotal();
        return sum;
    }

    const Item* getItems() const { return items; }
    int size() const { return count; }
};

// VIEW
class BillView {
public:
    template <class T>
    void showList(string heading, const T list[], int n) {
        cout << heading << endl;
        for (int i = 0; i < n; i++) {
            cout << i + 1 << ". " << list[i] << endl;
        }
    }

    int askProduct() {
        int number;
        cout << "Product number (0 = finish): ";
        cin >> number;
        return number;
    }

    int askQty() {
        int qty;
        cout << "Quantity: ";
        cin >> qty;
        return qty;
    }

    void showTotal(int amount) {
        cout << "TOTAL: Rs. " << amount << endl;
    }

    void showMessage(string message) {
        cout << message << endl;
    }
};

// CONTROLLER
class BillController {
private:
    Catalog& catalog;
    Bill& bill;
    BillView& view;

public:
    BillController(Catalog& productCatalog, Bill& customerBill, BillView& billView)
        : catalog(productCatalog), bill(customerBill), view(billView) {}

    void run() {
        view.showList("Products:", catalog.getNames(), catalog.size());

        int number = view.askProduct();
        while (number != 0) {
            if (!catalog.isValid(number)) {
                view.showMessage("No such product");
            } else {
                int qty = view.askQty();
                if (catalog.isValidQuantity(qty))
                    bill += catalog.makeItem(number, qty);
                else
                    view.showMessage("Invalid quantity");
            }
            number = view.askProduct();
        }

        view.showList("Your bill:", bill.getItems(), bill.size());
        view.showTotal(bill.total());
    }
};

int main() {
    Catalog catalog;
    Bill bill;
    BillView view;
    BillController controller(catalog, bill, view);
    controller.run();
    return 0;
}

/*
Check your understanding
1. showList works for Item because operator<< tells cout how to print one. Without operator<<, showList<Item> will not compile.
2. operator== finds that Milk is already there, and operator+= increases its quantity instead of adding a second row.
3. Catalog is part of the Model because it stores products and prices and checks whether a product number is valid.
*/
