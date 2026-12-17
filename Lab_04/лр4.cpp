#include <iostream>
#include <string>
#include <stdexcept>

// Базовый класс: Ошибка в программе
class ProgramError {
protected:
    int errorCode;
    std::string moduleName;

public:
    ProgramError(int code, const std::string& module)
        : errorCode(code), moduleName(module) {
    }

    virtual ~ProgramError() {}

    virtual void showInfo() const {
        std::cout << "[ProgramError #" << errorCode << "] Module: " << moduleName;
    }
};

// 1. Ошибка доступа к памяти
class MemoryAccessError : public ProgramError {
private:
    std::string hexAddress;

public:
    MemoryAccessError(int code, const std::string& module, const std::string& addr)
        : ProgramError(code, module), hexAddress(addr) {
    }

    void showInfo() const override {
        ProgramError::showInfo();
        std::cout << " | Type: Memory Access Violation at " << hexAddress << "\n";
    }
};

// 2. Математическая ошибка
class MathError : public ProgramError {
protected:
    std::string operation;

public:
    MathError(int code, const std::string& module, const std::string& op)
        : ProgramError(code, module), operation(op) {
    }

    void showInfo() const override {
        ProgramError::showInfo();
        std::cout << " | Type: Mathematical Error in '" << operation << "'\n";
    }
};

// 3. Деление на ноль (наследуется от математической ошибки)
class DivisionByZeroError : public MathError {
private:
    double dividend;

public:
    DivisionByZeroError(int code, const std::string& module, double dividendVal)
        : MathError(code, module, "division"), dividend(dividendVal) {
    }

    void showInfo() const override {
        ProgramError::showInfo();
        std::cout << " | Type: Division by Zero (dividend = " << dividend << ")\n";
    }
};

// 4. Переполнение (наследуется от математической ошибки)
class OverflowError : public MathError {
private:
    long long limitValue;

public:
    OverflowError(int code, const std::string& module, const std::string& op, long long limit)
        : MathError(code, module, op), limitValue(limit) {
    }

    void showInfo() const override {
        ProgramError::showInfo();
        std::cout << " | Type: Numeric Overflow in '" << operation
            << "' (max limit = " << limitValue << ")\n";
    }
};

// Дополнительный произвольный класс для демонстрации универсальности шаблона
class SensorNode {
private:
    std::string sensorTag;
    double reading;

public:
    SensorNode(const std::string& tag, double val)
        : sensorTag(tag), reading(val) {
    }

    void showInfo() const {
        std::cout << "[SensorNode " << sensorTag << "] Reading: " << reading << " kPa\n";
    }
};

// Шаблонный класс для хранения массива указателей на объекты произвольного класса
template <typename T>
class PointerArray {
private:
    T** items;
    size_t capacity;
    size_t count;

public:
    explicit PointerArray(size_t maxCapacity)
        : capacity(maxCapacity), count(0) {
        if (maxCapacity == 0) {
            throw std::runtime_error("Capacity of PointerArray must be greater than zero");
        }
        items = new T * [capacity];
        for (size_t i = 0; i < capacity; ++i) {
            items[i] = nullptr;
        }
    }

    ~PointerArray() {
        for (size_t i = 0; i < count; ++i) {
            delete items[i];
            items[i] = nullptr;
        }
        delete[] items;
        items = nullptr;
    }

    // Запрет копирования во избежание двойного освобождения памяти
    PointerArray(const PointerArray&) = delete;
    PointerArray& operator=(const PointerArray&) = delete;

    void add(T* element) {
        if (element == nullptr) {
            throw std::runtime_error("Cannot add a null pointer to PointerArray");
        }
        if (count >= capacity) {
            delete element;
            throw std::runtime_error("PointerArray capacity exceeded during add()");
        }
        items[count++] = element;
    }

    // Перегрузка оператора [] с проверкой границ и выбросом исключения
    T*& operator[](size_t index) {
        if (index >= count) {
            throw std::out_of_range("Index " + std::to_string(index) + " is out of range");
        }
        return items[index];
    }

    const T* operator[](size_t index) const {
        if (index >= count) {
            throw std::out_of_range("Index " + std::to_string(index) + " is out of range");
        }
        return items[index];
    }

    size_t size() const {
        return count;
    }
};

// Функция с проверкой вычислений, выбрасывающая std::runtime_error
double safeRatio(double numerator, double denominator) {
    if (denominator == 0.0) {
        throw std::runtime_error("Runtime failure: zero denominator in safeRatio()");
    }
    return numerator / denominator;
}

int main() {
    std::cout << "=== 1. Testing PointerArray<ProgramError> ===\n";
    PointerArray<ProgramError> errorLog(4);

    errorLog.add(new MemoryAccessError(4102, "KernelCache", "0x004F8A1C"));
    errorLog.add(new MathError(4215, "MatrixSolver", "sqrt(-19.4)"));
    errorLog.add(new DivisionByZeroError(4308, "TelemetryUnit", 148.6));
    errorLog.add(new OverflowError(4491, "CounterBus", "int32_accumulate", 2147483647LL));

    for (size_t i = 0; i < errorLog.size(); ++i) {
        std::cout << i + 1 << ". ";
        errorLog[i]->showInfo();
    }

    std::cout << "\n=== 2. Testing out-of-bounds operator[] exception ===\n";
    try {
        std::cout << "Attempting to access errorLog[9]...\n";
        errorLog[9]->showInfo();
    }
    catch (const std::out_of_range& ex) {
        std::cout << "Caught out_of_range: " << ex.what() << "\n";
    }

    std::cout << "\n=== 3. Testing std::runtime_error handling ===\n";
    try {
        std::cout << "Calling safeRatio(73.5, 0.0)...\n";
        double res = safeRatio(73.5, 0.0);
        std::cout << "Result: " << res << "\n";
    }
    catch (const std::runtime_error& ex) {
        std::cout << "Caught runtime_error: " << ex.what() << "\n";
    }

    std::cout << "\n=== 4. Testing PointerArray with another class (SensorNode) ===\n";
    PointerArray<SensorNode> sensors(2);
    sensors.add(new SensorNode("PRS-19B", 312.4));
    sensors.add(new SensorNode("VLV-84D", 108.9));

    for (size_t i = 0; i < sensors.size(); ++i) {
        std::cout << i + 1 << ". ";
        sensors[i]->showInfo();
    }

    std::cout << "\nAll dynamic memory will now be freed automatically in destructors.\n";
    return 0;
}
