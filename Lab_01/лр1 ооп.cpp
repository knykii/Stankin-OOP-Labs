#include <iostream>
#include <limits>

int readInt(const char* prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return value;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Error! Enter an integer.\n";
    }
}

int main() {
    int n = 0;
    while (n <= 0) {
        n = readInt("Enter array size n (>0): ");
        if (n <= 0) std::cout << "n must be positive!\n";
    }

    int* arr = new int[n];

    std::cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "Element [" << i << "]: ";
        int v;
        while (!(std::cin >> v)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error! Enter an integer: ";
        }
        arr[i] = v;
    }

    std::cout << "\nArray contents:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "arr[" << i << "] = " << arr[i] << "\n";
    }

    std::cout << "\nArray start address (arr): " << static_cast<void*>(arr) << "\n";

    std::cout << "\nOffsets from array start:\n";
    const char* base = reinterpret_cast<const char*>(arr);
    for (int i = 0; i < n; ++i) {
        const char* cur = reinterpret_cast<const char*>(&arr[i]);
        std::ptrdiff_t bytes = cur - base;
        std::ptrdiff_t elems = &arr[i] - arr;
        std::cout << "arr[" << i << "]: address = " << static_cast<const void*>(&arr[i])
            << ", offset = " << bytes << " bytes ("
            << elems << " elems, sizeof(int)=" << sizeof(int) << ")\n";
    }

    delete[] arr;
    arr = nullptr;

    return 0;
}