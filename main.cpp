#include <iostream>
#include <fstream>
#include <ctime>
#include <stdexcept>
#include <string>

using namespace std;

// ==================== БАЗОВЫЙ КЛАСС DynamicArray из ПЗ 2 ====================
class DynamicArray {
protected:
    int* data;      // Указатель на данные
    int size;       // Размер массива
    
public:
    DynamicArray(int arraySize) : size(arraySize) {
        if (size <= 0) {
            throw invalid_argument("Размер массива должен быть положительным");
        }
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = 0;
        }
    }
    
    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    
    virtual ~DynamicArray() {
        delete[] data;
    }
    
    virtual void print() const {
        cout << "Массив [" << size << "]: ";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << endl;
    }
    
    void setValue(int index, int value) {
        if (index < 0 || index >= size) {
            throw out_of_range("Индекс выходит за границы массива");
        }
        if (value < -100 || value > 100) {
            throw out_of_range("Значение должно быть в диапазоне [-100, 100]");
        }
        data[index] = value;
    }
    
    int getValue(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }
    
    void append(int value) {
        if (value < -100 || value > 100) {
            throw out_of_range("Значение должно быть в диапазоне [-100, 100]");
        }
        
        int newSize = size + 1;
        int* newData = new int[newSize];
        
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        
        newData[size] = value;
        
        delete[] data;
        data = newData;
        size = newSize;
    }
    
    DynamicArray add(const DynamicArray& other) const {
        int maxSize = (size > other.size) ? size : other.size;
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            int sum = val1 + val2;
            
            if (sum < -100) sum = -100;
            if (sum > 100) sum = 100;
            
            result.setValue(i, sum);
        }
        
        return result;
    }
    
    DynamicArray subtract(const DynamicArray& other) const {
        int maxSize = (size > other.size) ? size : other.size;
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            int diff = val1 - val2;
            
            if (diff < -100) diff = -100;
            if (diff > 100) diff = 100;
            
            result.setValue(i, diff);
        }
        
        return result;
    }
    
    int getSize() const {
        return size;
    }
    
    virtual void exportToFile() const {
        cout << "Базовый метод экспорта (не реализован)" << endl;
    }
    
    // Получение директории, где находится исходный файл
    string getCurrentDirectory() const {
        // Получаем путь к директории исходного файла
        string filePath = __FILE__;
        size_t lastSlash = filePath.find_last_of("/\\");
        if (lastSlash != string::npos) {
            return filePath.substr(0, lastSlash);
        }
        return ".";  // Если не удалось найти, возвращаем текущую директорию
    }
    
protected:
    string getCurrentDateTime() const {
        time_t now = time(0);
        tm* localTime = localtime(&now);
        
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y%m%d_%H%M%S", localTime);
        return string(buffer);
    }
};

// ==================== КЛАСС ДЛЯ ЭКСПОРТА В TXT ФАЙЛ ====================
class ArrTxt : public DynamicArray {
public:
    ArrTxt(int size) : DynamicArray(size) {}
    ArrTxt(const DynamicArray& other) : DynamicArray(other) {}
    
    void exportToFile() const override {
        string filename = getCurrentDateTime() + ".txt";
        string fullPath = getCurrentDirectory() + "/" + filename;
        ofstream file(fullPath);
        
        if (!file.is_open()) {
            cout << "Ошибка: не удалось создать файл по пути: " << fullPath << endl;
            throw runtime_error("Не удалось создать txt файл");
        }
        
        file << "Экспорт массива в TXT формат" << endl;
        file << "Дата и время: " << getCurrentDateTime() << endl;
        file << "Размер массива: " << size << endl;
        file << "Элементы массива:" << endl;
        
        for (int i = 0; i < size; i++) {
            file << "Элемент [" << i << "] = " << data[i] << endl;
        }
        
        file.close();
        cout << "✓ TXT файл создан: " << fullPath << endl;
    }
};

// ==================== КЛАСС ДЛЯ ЭКСПОРТА В CSV ФАЙЛ ====================
class ArrCSV : public DynamicArray {
public:
    ArrCSV(int size) : DynamicArray(size) {}
    ArrCSV(const DynamicArray& other) : DynamicArray(other) {}
    
    void exportToFile() const override {
        string filename = getCurrentDateTime() + ".csv";
        string fullPath = getCurrentDirectory() + "/" + filename;
        
        // Создаем файл в бинарном режиме для добавления BOM
        ofstream file(fullPath, ios::binary);
        
        if (!file.is_open()) {
            cout << "Ошибка: не удалось создать файл по пути: " << fullPath << endl;
            throw runtime_error("Не удалось создать CSV файл");
        }
        
        // Добавляем UTF-8 BOM для правильного распознавания в Excel
        unsigned char bom[] = {0xEF, 0xBB, 0xBF};
        file.write((char*)bom, sizeof(bom));
        
        // Используем ЗАПЯТУЮ как стандартный разделитель CSV
        // Index и Value будут в разных ячейках
        file << "Index,Value" << endl;
        
        // Данные - каждое число в отдельной ячейке
        for (int i = 0; i < size; i++) {
            file << i << "," << data[i] << endl;
        }
        
        file.close();
        cout << "✓ CSV файл создан: " << fullPath << endl;
    }
};

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    // Показываем директорию, где будут сохраняться файлы
    cout << "Директория для сохранения файлов:" << endl;
    DynamicArray temp(1);
    cout << temp.getCurrentDirectory() << endl;
    
    // Демонстрация базового функционала
    cout << "\n1. Создание и тестирование массивов:" << endl;
    
    // Создаем массивы разных типов
    ArrTxt txtArray(3);
    ArrCSV csvArray(4);
    
    // Заполняем массивы
    for (int i = 0; i < 3; i++) {
        txtArray.setValue(i, (i+1)*10);
    }
    
    for (int i = 0; i < 4; i++) {
        csvArray.setValue(i, (i+1)*15);
    }
    
    cout << "TXT массив:" << endl;
    txtArray.print();
    
    cout << "\nCSV массив:" << endl;
    csvArray.print();
    
    // Экспорт в TXT
    cout << "\n2. Экспорт TXT массива:" << endl;
    try {
        txtArray.exportToFile();
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
    // Экспорт в CSV (только один CSV файл с табуляцией)
    cout << "\n3. Экспорт CSV массива:" << endl;
    try {
        csvArray.exportToFile();
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
    // Демонстрация полиморфизма
    cout << "\n\n4. Демонстрация полиморфизма:" << endl;
    DynamicArray* arrays[2];
    arrays[0] = new ArrTxt(2);
    arrays[1] = new ArrCSV(2);
    
    // Заполнение
    for (int i = 0; i < 2; i++) {
        arrays[0]->setValue(i, (i+1)*5);
        arrays[1]->setValue(i, (i+1)*25);
    }
    
    // Полиморфный вызов (только для TXT, CSV уже создан выше)
    for (int i = 0; i < 2; i++) {
        cout << "\nМассив " << (i+1) << ":" << endl;
        arrays[i]->print();
        // Экспортируем только TXT массивы, CSV уже создан
        if (i == 0) {
            try {
                arrays[i]->exportToFile();
            } catch (const exception& e) {
                cout << "Ошибка экспорта: " << e.what() << endl;
            }
        }
    }
    
    // Очистка
    for (int i = 0; i < 2; i++) {
        delete arrays[i];
    }
    
    // Получаем директорию, где находятся файлы
    DynamicArray tempDir(1);
    string fileDir = tempDir.getCurrentDirectory();
    cout << "\n=====================================" << endl;
    cout << "Файлы созданы в папке: " << fileDir << endl;
    cout << "=====================================" << endl;
    
    return 0;
}
