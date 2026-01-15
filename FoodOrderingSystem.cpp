#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <limits>

using namespace std;

/* -------- MENU ITEM NODE -------- */
struct MenuItem {
    int id;
    string name;
    int price;
    MenuItem* next;

    MenuItem(int i, string n, int p) {
        id = i;
        name = n;
        price = p;
        next = NULL;
    }
};

/* -------- LINKED LIST FOR MENU -------- */
class MenuLinkedList {
public:
    MenuItem* head;

    MenuLinkedList() {
        head = NULL;
    }

    void addItem(int id, string name, int price) {
        MenuItem* newItem = new MenuItem(id, name, price);
        if (head == NULL) {
            head = newItem;
        } else {
            MenuItem* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newItem;
        }
        cout << name << " added to menu!" << endl;
    }

    void showMenu() {
        if (head == NULL) {
            cout << "Menu is empty." << endl;
            return;
        }
        MenuItem* temp = head;
        cout << "\n--- MENU ---" << endl;
        while (temp != NULL) {
            cout << temp->id << ": " << temp->name
                 << " - Rs." << temp->price << endl;
            temp = temp->next;
        }
    }

    MenuItem* linearSearchByID(int id) {
        MenuItem* temp = head;
        while (temp != NULL) {
            if (temp->id == id)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }

    bool existsByName(string name) {
        MenuItem* temp = head;
        while (temp != NULL) {
            if (strcasecmp(temp->name.c_str(), name.c_str()) == 0)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void bubbleSortLinkedList() {
        if (head == NULL) return;

        bool swapped;
        do {
            swapped = false;
            MenuItem* temp = head;
            while (temp->next != NULL) {
                if (temp->id > temp->next->id) {
                    swap(temp->id, temp->next->id);
                    swap(temp->name, temp->next->name);
                    swap(temp->price, temp->next->price);
                    swapped = true;
                }
                temp = temp->next;
            }
        } while (swapped);
    }
};

/* -------- STACK FOR ORDERS -------- */
class OrderStack {
public:
    stack<string> st;

    void addOrder(string item) {
        st.push(item);
        cout << item << " added to your orders!" << endl;
    }

    void undoOrder() {
        if (st.empty()) {
            cout << "No order to undo." << endl;
        } else {
            cout << "Removed last order: " << st.top() << endl;
            st.pop();
        }
    }

    void showOrders() {
        if (st.empty()) {
            cout << "No orders yet." << endl;
            return;
        }

        stack<string> temp = st;
        cout << "Your Orders (last on top): ";
        while (!temp.empty()) {
            cout << temp.top() << " ";
            temp.pop();
        }
        cout << endl;
    }

    void generateBill(MenuLinkedList& menu) {
        if (st.empty()) {
            cout << "No orders to generate bill." << endl;
            return;
        }

        int total = 0;
        stack<string> tempStack = st;

        cout << "\n----- BILL -----" << endl;

        while (!tempStack.empty()) {
            string itemName = tempStack.top();
            tempStack.pop();

            MenuItem* temp = menu.head;
            while (temp != NULL) {
                if (strcasecmp(temp->name.c_str(), itemName.c_str()) == 0) {
                    cout << temp->name << " - Rs." << temp->price << endl;
                    total += temp->price;
                    break;
                }
                temp = temp->next;
            }
        }
        cout << "Total Bill: Rs." << total << endl;
    }
};

/* -------- QUEUE FOR PROCESSING -------- */
class OrderQueue {
public:
    queue<string> q;

    void placeOrder(string item) {
        q.push(item);
        cout << item << " is in the processing queue!" << endl;
    }

    void serveOrder() {
        if (q.empty()) {
            cout << "No orders to serve." << endl;
        } else {
            cout << "Served: " << q.front() << endl;
            q.pop();
        }
    }
};

/* -------- MAIN PROGRAM -------- */
int main() {
    MenuLinkedList menu;
    OrderStack orders;
    OrderQueue queue;

    cout << "Welcome to the Online Food Ordering System!" << endl;

    while (true) {
        cout << "\n===== MENU =====" << endl;
        cout << "1 - Add Menu Item" << endl;
        cout << "2 - Show Menu" << endl;
        cout << "3 - Show Menu Sorted by ID" << endl;
        cout << "4 - Search Item by ID" << endl;
        cout << "5 - Place an Order" << endl;
        cout << "6 - Undo Last Order" << endl;
        cout << "7 - Serve Order" << endl;
        cout << "8 - Show Orders" << endl;
        cout << "9 - Generate Bill" << endl;
        cout << "0 - Exit" << endl;
        cout << "Your choice: ";

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            int id, price;
            string name;
            cout << "Enter ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Name: ";
            getline(cin, name);
            cout << "Enter Price: ";
            cin >> price;
            menu.addItem(id, name, price);
        }
        else if (choice == 2)
            menu.showMenu();
        else if (choice == 3) {
            menu.bubbleSortLinkedList();
            menu.showMenu();
        }
        else if (choice == 4) {
            int id;
            cout << "Enter ID to search: ";
            cin >> id;
            MenuItem* item = menu.linearSearchByID(id);
            if (item)
                cout << "Found: " << item->name << " Rs." << item->price << endl;
            else
                cout << "Item not found." << endl;
        }
        else if (choice == 5) {
            string order;
            cout << "Enter item name to order: ";
            getline(cin, order);
            if (menu.existsByName(order)) {
                orders.addOrder(order);
                queue.placeOrder(order);
            } else {
                cout << "Item not in menu!" << endl;
            }
        }
        else if (choice == 6)
            orders.undoOrder();
        else if (choice == 7)
            queue.serveOrder();
        else if (choice == 8)
            orders.showOrders();
        else if (choice == 9)
            orders.generateBill(menu);
        else if (choice == 0) {
            cout << "Thank you! Visit again." << endl;
            break;
        }
        else
            cout << "Invalid choice." << endl;
    }
    return 0;
}
