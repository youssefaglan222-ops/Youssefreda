#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <fstream>
#include <ctime>
using namespace std;

/* =========================
        Structures
========================= */

struct Car {
    int id;
    string model;
    double price;
    bool reserved;
    time_t reserveTime; // وقت الحجز
};

struct Showroom {
    int id;
    string name;
    vector<Car> cars;
};

struct Service {
    int id;
    string name;
    double price;
};

struct Garage {
    int id;
    string name;
    vector<Service> services;
};

struct Customer {
    int id;
    string name;
    stack<string> history;
};

struct BuyRequest {
    int customerID;
    int showroomID;
    int carID;
};

struct ServiceRequest {
    int customerID;
    Service service;

    // الأرخص له أولوية
    bool operator<(const ServiceRequest& other) const {
        return service.price > other.service.price;
    }
};

/* =========================
        Global Data
========================= */

vector<Showroom> showrooms;
vector<Garage> garages;
vector<Customer> customers;

queue<BuyRequest> buyQueue;
priority_queue<ServiceRequest> serviceQueue;

/* =========================
      Helper Functions
========================= */

Customer* getCustomer(int id) {
    for (auto& c : customers)
        if (c.id == id)
            return &c;
    return nullptr;
}

/* =========================
   Bonus: Release Reservations
========================= */

void releaseExpiredReservations() {
    time_t now = time(0);
    const int LIMIT = 600; // 10 دقائق

    for (auto& s : showrooms)
        for (auto& car : s.cars)
            if (car.reserved && now - car.reserveTime >= LIMIT)
                car.reserved = false;
}

/* =========================
        Admin Functions
========================= */

void addShowroom() {
    Showroom s;
    cout << "ID واسم المعرض: ";
    cin >> s.id >> s.name;
    showrooms.push_back(s);
}

void addCar() {
    int sid;
    cout << "ID المعرض: ";
    cin >> sid;

    for (auto& s : showrooms)
        if (s.id == sid) {
            Car c;
            cout << "ID العربية - الموديل - السعر: ";
            cin >> c.id >> c.model >> c.price;
            c.reserved = false;
            s.cars.push_back(c);
        }
}

void addGarage() {
    Garage g;
    cout << "ID واسم الجراج: ";
    cin >> g.id >> g.name;
    garages.push_back(g);
}

void addService() {
    int gid;
    cout << "ID الجراج: ";
    cin >> gid;

    for (auto& g : garages)
        if (g.id == gid) {
            Service s;
            cout << "ID الخدمة - الاسم - السعر: ";
            cin >> s.id >> s.name >> s.price;
            g.services.push_back(s);
        }
}

void processBuy() {
    if (buyQueue.empty()) {
        cout << "لا يوجد طلبات شراء\n";
        return;
    }

    BuyRequest b = buyQueue.front();
    buyQueue.pop();

    for (auto& s : showrooms)
        if (s.id == b.showroomID)
            for (auto& car : s.cars)
                if (car.id == b.carID && !car.reserved) {
                    car.reserved = true;
                    car.reserveTime = time(0);
                    cout << "تم حجز العربية مؤقتًا\n";
                    return;
                }

    cout << "العربية غير متاحة\n";
}

void processService() {
    if (serviceQueue.empty()) {
        cout << "لا يوجد خدمات\n";
        return;
    }

    ServiceRequest r = serviceQueue.top();
    serviceQueue.pop();

    Customer* c = getCustomer(r.customerID);
    if (c)
        c->history.push(r.service.name);

    cout << "تم تنفيذ الخدمة\n";
}

/* =========================
      Customer Functions
========================= */

void addCustomer() {
    Customer c;
    cout << "ID واسم العميل: ";
    cin >> c.id >> c.name;
    customers.push_back(c);
}

void requestBuy(Customer& c) {
    BuyRequest b;
    cout << "ID المعرض و ID العربية: ";
    cin >> b.showroomID >> b.carID;
    b.customerID = c.id;
    buyQueue.push(b);
}

void bookService(Customer& c) {
    int gid, sid;
    cout << "ID الجراج و ID الخدمة: ";
    cin >> gid >> sid;

    for (auto& g : garages)
        if (g.id == gid)
            for (auto& s : g.services)
                if (s.id == sid) {
                    ServiceRequest r;
                    r.customerID = c.id;
                    r.service = s;
                    serviceQueue.push(r);
                }
}

void showHistory(Customer& c) {
    stack<string> temp = c.history;
    cout << "تاريخ الخدمات:\n";
    while (!temp.empty()) {
        cout << "- " << temp.top() << endl;
        temp.pop();
    }
}

/* =========================
            Main
========================= */

int main() {
    int choice;

    while (true) {
        releaseExpiredReservations();

        cout << "\n1- Admin\n2- Customer\n0- Exit\n";
        cin >> choice;

        if (choice == 1) {
            int a;
            cout << "1- إضافة معرض\n2- إضافة عربية\n3- إضافة جراج\n4- إضافة خدمة\n5- تنفيذ شراء\n6- تنفيذ خدمة\n";
            cin >> a;

            if (a == 1) addShowroom();
            else if (a == 2) addCar();
            else if (a == 3) addGarage();
            else if (a == 4) addService();
            else if (a == 5) processBuy();
            else if (a == 6) processService();
        }
        else if (choice == 2) {
            addCustomer();
            int id;
            cout << "ID العميل: ";
            cin >> id;

            Customer* c = getCustomer(id);
            if (!c) continue;

            int m;
            cout << "1- شراء عربية\n2- حجز خدمة\n3- عرض التاريخ\n";
            cin >> m;

            if (m == 1) requestBuy(*c);
            else if (m == 2) bookService(*c);
            else if (m == 3) showHistory(*c);
        }
        else break;
    }

    return 0;
}
