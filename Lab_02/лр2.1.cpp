#include <iostream>
#include <string>
#include <limits>

class Publication {
protected:
    std::string title;
    float price;

public:
    Publication() : title(""), price(0.0f) {}

    virtual ~Publication() {}

    virtual void getdata() {
        std::cout << "Enter title: ";
        std::getline(std::cin, title);
        std::cout << "Enter price: ";
        while (!(std::cin >> price) || price < 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error! Enter a valid price: ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    virtual void putdata() const {
        std::cout << "Title: " << title << "\n";
        std::cout << "Price: " << price << "\n";
    }
};

class Sales {
protected:
    float sales[3];

public:
    Sales() {
        sales[0] = sales[1] = sales[2] = 0.0f;
    }

    virtual ~Sales() {}

    virtual void getdata() {
        std::cout << "Enter sales for last 3 months:\n";
        for (int i = 0; i < 3; ++i) {
            std::cout << "  Month " << i + 1 << ": ";
            while (!(std::cin >> sales[i]) || sales[i] < 0) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "  Error! Enter a valid value: ";
            }
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    virtual void putdata() const {
        std::cout << "Sales for last 3 months: ";
        for (int i = 0; i < 3; ++i) {
            std::cout << sales[i];
            if (i < 2) std::cout << ", ";
        }
        std::cout << "\n";
    }
};

class Book : public Publication, public Sales {
private:
    int pages;

public:
    Book() : pages(0) {}

    void getdata() override {
        Publication::getdata();
        std::cout << "Enter number of pages: ";
        while (!(std::cin >> pages) || pages <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error! Enter a valid number of pages: ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        Sales::getdata();
    }

    void putdata() const override {
        Publication::putdata();
        std::cout << "Pages: " << pages << "\n";
        Sales::putdata();
    }
};

class Tape : public Publication, public Sales {
private:
    float minutes;

public:
    Tape() : minutes(0.0f) {}

    void getdata() override {
        Publication::getdata();
        std::cout << "Enter playing time (minutes): ";
        while (!(std::cin >> minutes) || minutes <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error! Enter a valid time: ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        Sales::getdata();
    }

    void putdata() const override {
        Publication::putdata();
        std::cout << "Playing time: " << minutes << " min\n";
        Sales::putdata();
    }
};

int main() {
    Book book;
    Tape tape;

    std::cout << "=== Enter book data ===\n";
    book.getdata();

    std::cout << "\n=== Enter tape data ===\n";
    tape.getdata();

    std::cout << "\n=== Book info ===\n";
    book.putdata();

    std::cout << "\n=== Tape info ===\n";
    tape.putdata();

    return 0;
}