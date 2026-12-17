#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

class Base {
protected:
    int id;

public:
    Base(int id = 0) : id(id) {}
    Base(const Base& other) : id(other.id) {}
    virtual ~Base() {}

    virtual Base* clone() const {
        return new Base(*this);
    }

    virtual void behave() const {
        std::cout << "Object #" << id << " [Base]: standard base processing\n";
    }
};

class Derived : public Base {
private:
    int priority;

public:
    Derived(int id = 0, int priority = 1) : Base(id), priority(priority) {}
    Derived(const Derived& other) : Base(other), priority(other.priority) {}

    Base* clone() const override {
        return new Derived(*this);
    }

    void behave() const override {
        std::cout << "Object #" << id << " [Derived]: extended processing with priority = "
            << priority << "\n";
    }
};

void add(std::vector<Base*>& storage, const Base& obj) {
    storage.push_back(obj.clone());
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::vector<Base*> storage;
    const int count = 6;

    std::cout << "=== Step 1: Generating random objects and adding copies ===\n";
    for (int i = 0; i < count; ++i) {
        int rnd = std::rand() % 100;
        int objId = 200 + i * 7;

        if (rnd % 2 == 0) {
            Base tempBase(objId);
            std::cout << "Generated even number (" << rnd << ") -> creating Base #" << objId << "\n";
            add(storage, tempBase);
        }
        else {
            int prio = (rnd % 5) + 2;
            Derived tempDerived(objId, prio);
            std::cout << "Generated odd number  (" << rnd << ") -> creating Derived #" << objId << "\n";
            add(storage, tempDerived);
        }
    }

    std::cout << "\n=== Step 2: Demonstrating polymorphic behavior from storage ===\n";
    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << i + 1 << ". ";
        storage[i]->behave();
    }

    for (Base* ptr : storage) {
        delete ptr;
    }
    storage.clear();

    std::cout << "\nAll resources freed. Storage size: " << storage.size() << "\n";
    return 0;
}
