#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <sstream>
#include <iomanip>   // Додано для setw, left

using namespace std;

// ========================= КЛАСИ ДЛЯ СУТНОСТЕЙ =========================
class Auditorium {
public:
    string number;
    Auditorium(string n) : number(n) {}
};

class Group {
public:
    string name;
    Group(string n) : name(n) {}
};

class Discipline {
public:
    string name;
    Discipline(string n) : name(n) {}
};

class Teacher {
public:
    string name;
    Teacher(string n) : name(n) {}
};

// ========================= ЗАНЯТТЯ (ЗАПИС РОЗКЛАДУ) =========================
class ScheduleEntry {
public:
    string day;          // "Понеділок", "Вівторок"...
    int lessonNumber;    // 1-6 пара
    string auditorium;
    string group;
    string discipline;
    string teacher;
    
    ScheduleEntry(string d, int ln, string a, string g, string disc, string t)
        : day(d), lessonNumber(ln), auditorium(a), group(g), discipline(disc), teacher(t) {}
    
    // Для збереження в файл
    string toString() const {
        return day + "|" + to_string(lessonNumber) + "|" + auditorium + "|" + group + "|" + discipline + "|" + teacher;
    }
    
    // Завантаження з рядка
    static ScheduleEntry fromString(const string& line) {
        stringstream ss(line);
        string day, aud, gr, disc, teach;
        int ln;
        getline(ss, day, '|');
        string lnStr; getline(ss, lnStr, '|'); ln = stoi(lnStr);
        getline(ss, aud, '|');
        getline(ss, gr, '|');
        getline(ss, disc, '|');
        getline(ss, teach, '|');
        return ScheduleEntry(day, ln, aud, gr, disc, teach);
    }
};

// ========================= КЛАС РОЗКЛАД =========================
class Schedule {
private:
    vector<ScheduleEntry> entries;
    string filename;
    
    // Перевірка на конфлікт (накладку)
    bool hasConflict(const ScheduleEntry& newEntry) const {
        for (const auto& e : entries) {
            // Конфлікт за аудиторією: день + пара + аудиторія
            if (e.day == newEntry.day && e.lessonNumber == newEntry.lessonNumber && e.auditorium == newEntry.auditorium) {
                cout << "❌ Помилка: аудиторія " << newEntry.auditorium << " вже зайнята в " 
                     << newEntry.day << " на " << newEntry.lessonNumber << "-й парі!\n";
                return true;
            }
            // Конфлікт за викладачем: не може вести дві групи одночасно
            if (e.day == newEntry.day && e.lessonNumber == newEntry.lessonNumber && e.teacher == newEntry.teacher) {
                cout << "❌ Помилка: викладач " << newEntry.teacher << " вже веде заняття в "
                     << newEntry.day << " на " << newEntry.lessonNumber << "-й парі!\n";
                return true;
            }
            // Конфлікт за групою: група не може мати два заняття одночасно
            if (e.day == newEntry.day && e.lessonNumber == newEntry.lessonNumber && e.group == newEntry.group) {
                cout << "❌ Помилка: група " << newEntry.group << " вже має заняття в "
                     << newEntry.day << " на " << newEntry.lessonNumber << "-й парі!\n";
                return true;
            }
        }
        return false;
    }
    
public:
    Schedule(const string& fname) : filename(fname) {
        loadFromFile();
    }
    
    // Додати запис (з перевіркою)
    bool addEntry(const ScheduleEntry& entry) {
        if (hasConflict(entry)) return false;
        entries.push_back(entry);
        saveToFile();
        cout << "✅ Заняття додано успішно!\n";
        return true;
    }
    
    // Видалити запис за індексом
    bool removeEntry(int index) {
        if (index < 0 || index >= entries.size()) return false;
        entries.erase(entries.begin() + index);
        saveToFile();
        cout << "✅ Запис видалено.\n";
        return true;
    }
    
    // Показати весь розклад
    void printAll() const {
        if (entries.empty()) {
            cout << "Розклад порожній.\n";
            return;
        }
        cout << "\n==================== РОЗКЛАД ЗАНЯТЬ ====================\n";
        cout << "№ | День          | Пара | Аудиторія | Група      | Дисципліна           | Викладач\n";
        cout << "--|---------------|------|-----------|------------|----------------------|----------------\n";
        for (size_t i = 0; i < entries.size(); ++i) {
            const auto& e = entries[i];
            cout << i+1 << " | " << left << setw(13) << e.day
                 << "| " << setw(4) << e.lessonNumber
                 << " | " << setw(9) << e.auditorium
                 << " | " << setw(10) << e.group
                 << " | " << setw(20) << e.discipline
                 << " | " << e.teacher << "\n";
        }
        cout << "========================================================\n";
    }
    
    // Збереження у файл
    void saveToFile() const {
        ofstream f(filename);
        if (!f) return;
        for (const auto& e : entries) {
            f << e.toString() << "\n";
        }
        f.close();
    }
    
    // Завантаження з файлу
    void loadFromFile() {
        entries.clear();
        ifstream f(filename);
        if (!f) return;
        string line;
        while (getline(f, line)) {
            if (!line.empty())
                entries.push_back(ScheduleEntry::fromString(line));
        }
        f.close();
    }
    
    // Отримати всі записи (для інших потреб)
    const vector<ScheduleEntry>& getEntries() const { return entries; }
};

// ========================= ДОПОМІЖНІ ФУНКЦІЇ =========================
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int showMenu() {
    int choice;
    cout << "\n═══════════════════════════════════════════════════════\n";
    cout << "                🗓️  РОЗКЛАД ЗАНЯТЬ (БД)  🗓️\n";
    cout << "═══════════════════════════════════════════════════════\n";
    cout << "1. 📋 Показати весь розклад\n";
    cout << "2. ➕ Додати заняття\n";
    cout << "3. ❌ Видалити заняття (за номером)\n";
    cout << "0. 🚪 Вихід\n";
    cout << "───────────────────────────────────────────────────────\n";
    cout << "Ваш вибір: ";
    cin >> choice;
    return choice;
}

// Отримати день тижня
string getDay() {
    string day;
    cout << "День тижня (Понеділок, Вівторок, Середа, Четвер, П'ятниця): ";
    cin >> day;
    return day;
}

int getLessonNumber() {
    int num;
    cout << "Номер пари (1-6): ";
    cin >> num;
    if (num < 1 || num > 6) {
        cout << "❌ Некоректний номер. Введіть число від 1 до 6.\n";
        return -1;
    }
    return num;
}

int main() {
    Schedule schedule("schedule_db.txt");
    
    int choice;
    do {
        choice = showMenu();
        switch (choice) {
            case 1:
                schedule.printAll();
                break;
            case 2: {
                string day = getDay();
                int lesson = getLessonNumber();
                if (lesson == -1) break;
                string aud, gr, disc, teach;
                cout << "Аудиторія (напр., 101): "; cin >> aud;
                cout << "Група (напр., ІП-01): "; cin >> gr;
                cout << "Дисципліна: "; cin.ignore(); getline(cin, disc);
                cout << "Викладач: "; getline(cin, teach);
                ScheduleEntry entry(day, lesson, aud, gr, disc, teach);
                schedule.addEntry(entry);
                break;
            }
            case 3: {
                schedule.printAll();
                if (schedule.getEntries().empty()) break;
                int idx;
                cout << "Введіть номер запису для видалення: ";
                cin >> idx;
                if (idx < 1 || idx > schedule.getEntries().size()) {
                    cout << "❌ Некоректний номер.\n";
                } else {
                    schedule.removeEntry(idx-1);
                }
                break;
            }
            case 0:
                cout << "Дякуємо за використання! До побачення.\n";
                break;
            default:
                cout << "Некоректний вибір.\n";
                clearInput();
        }
    } while (choice != 0);
    
    return 0;
}  
